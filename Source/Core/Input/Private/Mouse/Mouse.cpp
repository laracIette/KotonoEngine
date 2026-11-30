#include "Mouse/Mouse.h"

#include <functional>
#include <GLFW/glfw3.h>
#include <Window/Window.h>
#include <Containers/Map.h>

static UMap<GLFWwindow*, std::function<void(EButton, i32)>> ButtonCallbacks{};
static UMap<GLFWwindow*, std::function<void(glm::vec2)>> CursorPositionCallbacks{};
static UMap<GLFWwindow*, std::function<void(glm::vec2)>> ScrollCallbacks{};

static constexpr auto CursorStyleToGLFWCursorShape(ECursorStyle cursorStyle) noexcept -> i32
{
    switch (cursorStyle)
    {
    case ECursorStyle::Arrow: return GLFW_ARROW_CURSOR;
    case ECursorStyle::IBeam: return GLFW_IBEAM_CURSOR;
    case ECursorStyle::Crosshair: return GLFW_CROSSHAIR_CURSOR;
    case ECursorStyle::PointingHand: return GLFW_POINTING_HAND_CURSOR;
    case ECursorStyle::ResizeHorizontal: return GLFW_RESIZE_EW_CURSOR;
    case ECursorStyle::ResizeVertical: return GLFW_RESIZE_NS_CURSOR;
    case ECursorStyle::ResizeTopLeftBottomRight: return GLFW_RESIZE_NWSE_CURSOR;
    case ECursorStyle::ResizeTopRightBottomLeft: return GLFW_RESIZE_NESW_CURSOR;
    case ECursorStyle::ResizeAll: return GLFW_RESIZE_ALL_CURSOR;
    case ECursorStyle::NotAllowed: return GLFW_NOT_ALLOWED_CURSOR;
    default: return GLFW_ARROW_CURSOR;
    }
}

static void mousebutton_callback_(GLFWwindow* window, i32 button, i32 action, i32 mods)
{   
    auto const it{ ButtonCallbacks.Find(window) };
    if (ButtonCallbacks.IsValidIterator(it) && it->second)
    {
        it->second(static_cast<EButton>(button), action);
    }
}

static void cursorpos_callback_(GLFWwindow* window, f64 xpos, f64 ypos)
{
    auto const it{ CursorPositionCallbacks.Find(window) };
    if (CursorPositionCallbacks.IsValidIterator(it) && it->second)
    {
        it->second(glm::vec2{ xpos, ypos });
    }
}

static void scroll_callback_(GLFWwindow* window, f64 xoffset, f64 yoffset)
{
    auto const it{ ScrollCallbacks.Find(window) };
    if (ScrollCallbacks.IsValidIterator(it) && it->second)
    {
        it->second(glm::vec2{ xoffset, yoffset });
    }
}

UMouse::UMouse(UWindow& window)
    : window_{ window }
    , eventButton_{}
    , buttonStates_{}
{
}

void UMouse::Init()
{
    glfwSetMouseButtonCallback(window_.GetGLFWWindow(), mousebutton_callback_);
    glfwSetCursorPosCallback(window_.GetGLFWWindow(), cursorpos_callback_);
    glfwSetScrollCallback(window_.GetGLFWWindow(), scroll_callback_);
    
    ButtonCallbacks.TryEmplace(window_.GetGLFWWindow(), [this](EButton button, i32 action) { UpdateButton(button, action); });
    CursorPositionCallbacks.TryEmplace(window_.GetGLFWWindow(), [this](glm::vec2 const& position) { UpdateCursorPosition(position); });
    ScrollCallbacks.TryEmplace(window_.GetGLFWWindow(), [this](glm::vec2 const& delta) { UpdateScrollDelta(delta); });

    for (u32 i{ 0 }; i < cursorShapes_.Size(); ++i)
    {
        auto const cursorStyle{ static_cast<ECursorStyle>(i) };
        cursorShapes_[i] = glfwCreateStandardCursor(CursorStyleToGLFWCursorShape(cursorStyle));
    }
}

void UMouse::Cleanup() const
{
    ButtonCallbacks.Remove(window_.GetGLFWWindow());
    CursorPositionCallbacks.Remove(window_.GetGLFWWindow());
    ScrollCallbacks.Remove(window_.GetGLFWWindow());

    for (auto* cursorShape : cursorShapes_)
    {
        glfwDestroyCursor(cursorShape);
    }
}

void UMouse::Update()
{
    for (size button{ 0 }; button < BUTTON_COUNT; ++button)
    {
        for (size inputState{ 0 }; inputState < INPUT_STATE_COUNT; ++inputState)
        {
            if (GetIsButtonState(button, inputState))
            {
                eventButton_.Broadcast(static_cast<EButton>(button), static_cast<EInputState>(inputState));
            }
        }

        if (GetIsButtonState(button, EInputState::Pressed))
        {
            SetIsButtonState(button, EInputState::Pressed, false);
        }
        else if (GetIsButtonState(button, EInputState::Released))
        {
            SetIsButtonState(button, EInputState::Released, false);
        }
    }

    if (cursorPosition_ != previousCursorPosition_)
    {
        eventMove_.Broadcast(GetCursorPositionDelta(), cursorPosition_);
        previousCursorPosition_ = cursorPosition_;
    }

    if (scrollDelta_ != glm::vec2{ 0.0f, 0.0f })
    {
        eventScroll_.Broadcast(scrollDelta_);
        scrollDelta_ = { 0.0f, 0.0f };
    }
}

auto UMouse::GetCursorPositionDelta() const -> glm::vec2
{
    return cursorPosition_ - previousCursorPosition_;
}

void UMouse::HideCursor() const
{
    glfwSetInputMode(window_.GetGLFWWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

void UMouse::ShowCursor() const
{
    glfwSetInputMode(window_.GetGLFWWindow(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

void UMouse::SetCursorStyle(ECursorStyle cursorStyle)
{
    if (cursorStyle == cursorStyle_)
    {
        return;
    }

    cursorStyle_ = cursorStyle;

    auto const index{ static_cast<size>(cursorStyle) };
    glfwSetCursor(window_.GetGLFWWindow(), cursorShapes_[index]);
}

void UMouse::UpdateButton(EButton button, i32 action)
{
    switch (action)
    {
    case GLFW_PRESS:
    {
        SetIsButtonState(button, EInputState::Released, false);

        SetIsButtonState(button, EInputState::Pressed, true);
        SetIsButtonState(button, EInputState::Down, true);
        break;
    }
    case GLFW_RELEASE:
    {
        SetIsButtonState(button, EInputState::Pressed, false);
        SetIsButtonState(button, EInputState::Down, false);

        SetIsButtonState(button, EInputState::Released, true);
        break;
    }
    default:
        break;
    }
}

void UMouse::UpdateCursorPosition(glm::vec2 const& position)
{
    cursorPosition_ = position;
}

void UMouse::UpdateScrollDelta(glm::vec2 const& delta)
{
    scrollDelta_ += delta;
}
