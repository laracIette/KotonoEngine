#include "Application/Application.h"

#include "ClassRegistrator/ClassRegistrator.h"
#include "Interface/Interface.h"
#include "Macros/Ensure.h"
#include "SpvCompiler/SpvCompiler.h"
#include "WindowContext/WindowContext.h"

#ifndef NDEBUG
#include "Object/Object.h"
#endif

#include <GLFW/glfw3.h>

UApplication::UApplication()
    : context_{}
    , device_{ context_ }
    , mainWindowContext_{ nullptr }
    , secondaryWindowContexts_{}
    , clock_{}
    , now_{ 0.0f }
    , averageUpdateTime_{}
{
}

void UApplication::Run()
{
    Init();

    while (!mainWindowContext_->GetShouldClose())
    {
        secondaryWindowContexts_ = secondaryWindowContexts_
            | std::views::filter([this](USecondaryWindowContext* windowContext) {
                if (windowContext->GetShouldClose())
                {
                    vkDeviceWaitIdle(device_.GetDevice());
                    windowContext->Cleanup();
                    delete windowContext;
                    return false;
                }
                return true;
            })
            | std::ranges::to<UList>();

        glfwPollEvents();

        Update();
        DrawFrame();
    }

    vkDeviceWaitIdle(device_.GetDevice());

    Cleanup();
}

void UApplication::Init()
{
	UPath{ "{PROJECT_DIRECTORY}/Temp" }.Remove();
	
    SSpvCompiler::CompileUpdated();

    if (Ensure(glfwInit() == GLFW_TRUE, Abort, "failed to initialize GLFW"))
    {
        RegisterObjectClasses();

        mainWindowContext_ = new UMainWindowContext{ context_, device_ };

        context_.Init();
        mainWindowContext_->InitSurface();
        device_.Init(mainWindowContext_->GetSurface());
        mainWindowContext_->InitRenderer();

        mainWindowContext_->InitInput();
        mainWindowContext_->InitInterface();

        logUPSTimer_.SetDuration(1.0f);
        logUPSTimer_.SetIsRepeat(true);
        logUPSTimer_.EventCompleted().AddListener(this, &UApplication::LogUPS);
        logUPSTimer_.Start();

        clock_.Init();
    }
}

void UApplication::Cleanup()
{
    for (auto* windowContext : secondaryWindowContexts_)
    {
        windowContext->Cleanup();
        delete windowContext;
    }
    secondaryWindowContexts_.Clear();

    mainWindowContext_->Cleanup();
    delete mainWindowContext_;

    device_.Cleanup();
    context_.Cleanup();
	
    UnregisterObjectClasses();

    glfwTerminate();

#   ifndef NDEBUG
    KObject::CheckDebugRegistry();
#   endif
}

void UApplication::Update()
{
    clock_.Update();

    auto const now{ clock_.Now<f32>() };
    auto const deltaTime{ now - now_ };
    now_ = now;

    averageUpdateTime_.Add(deltaTime);
    logUPSTimer_.Update(deltaTime);

    UList<UInterface::PendingWindow> pendingWindows{};

    auto const updateAndPopulatePendingWindows{ [&pendingWindows, deltaTime](UWindowContext* windowContext) {
        windowContext->Update(deltaTime);
        pendingWindows.Append(windowContext->GetInterface()->GetPendingWindows());
        windowContext->GetInterface()->ClearPendingWindows();
    } };

    updateAndPopulatePendingWindows(mainWindowContext_);
    std::ranges::for_each(secondaryWindowContexts_, updateAndPopulatePendingWindows);

    for (auto const& [windowExtent, widget, name] : pendingWindows)
    {
        secondaryWindowContexts_.Add(new USecondaryWindowContext{ context_, device_ });
        secondaryWindowContexts_.Last()->Init(windowExtent, widget, name);
    }
}

void UApplication::DrawFrame() const
{
    mainWindowContext_->DrawFrame();

    for (auto* windowContext : secondaryWindowContexts_)
    {
        windowContext->DrawFrame();
    }
}

void UApplication::LogUPS() const
{
    Log(Info, "{0:.2f} ups", 1.0f / averageUpdateTime_.Get());
}
