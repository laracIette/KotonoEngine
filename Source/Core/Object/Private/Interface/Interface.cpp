#include "Interface/Interface.h"

#include "InterfaceRoot/InterfaceRoot.h"
#include "Macros/Log.h"

#include <glm/gtx/string_cast.hpp>

UInterface::UInterface() 
	: deltaTime_{ 0.0f }
	, now_{ 0.0f }
{
}

void UInterface::Cleanup() const
{
	Delete(widget_);
}

void UInterface::PopulateInterfaceRenderGraph(UInterfaceRenderGraph& interfaceRenderGraph) const
{
	if (widget_)
	{
		widget_->PopulateRenderGraph(interfaceRenderGraph, Colors::White);
	}
}

void UInterface::Update(f32 deltaTime, glm::vec2 const& cursorPosition)
{
	deltaTime_ = deltaTime;
	now_ += deltaTime;

	if (widget_)
	{
		widget_->UpdateSceneContexts(deltaTime);
		widget_->Refresh();
	}

	UpdateFocusedWidgets(cursorPosition);
}

void UInterface::BeginDraw(glm::uvec2 const& bounds)
{
	bounds_ = bounds;
	if (widget_)
	{
		widget_->Display({
			.position = { 0.0f, 0.0f },
			.bounds = glm::vec2{ bounds },
			.scissor{
				.offset = { 0, 0 },
				.extent = bounds
			},
		});

		Log(Info, "{0} displayed with a size of: {1}", widget_->GetName(), glm::to_string(bounds));
	}
}

void UInterface::EndDraw() const
{
	if (widget_)
	{
		widget_->Remove();

		Log(Info, "{0} removed", widget_->GetName());
	}
}

void UInterface::OnMouseButton(EButton button, EInputState inputState, EModifier modifier)
{
	if (inputState == EInputState::Pressed)
	{
		UpdateActiveWidgets();
	}

	for (auto const& widget : activeWidgets_ | std::views::reverse)
	{
		if (widget && widget->OnMouseButton(button, inputState, modifier) == INPUT_HANDLED)
		{
			break;
		}
	}
}

void UInterface::OnMouseMove(glm::vec2 const& delta, glm::vec2 const& position) const
{
	for (auto const& widget : activeWidgets_ | std::views::reverse)
	{
	    if (Ensure(widget, Warning, "widget is null"))
	    {
	        if (widget->OnMouseMove(delta, position) == INPUT_HANDLED)
	        {
	            return;
	        }
	    }
	}
	
	for (auto const& widget : focusedWidgets_ | std::views::reverse)
	{
	    if (Ensure(widget, Warning, "widget is null"))
	    {
	        if (widget->OnMouseMove(delta, position) == INPUT_HANDLED)
	        {
	            return;
	        }
	    }
	}
}

void UInterface::OnMouseScroll(glm::vec2 const& delta)
{
	UpdateActiveWidgets();
	
	for (auto const& widget : activeWidgets_ | std::views::reverse)
 	{
 		if (widget && widget->OnMouseScroll(delta) == INPUT_HANDLED)
 		{
 			break;
 		}
 	}
}

void UInterface::OnKeyboardKey(EKey key, EInputState inputState, EModifier modifier) const
{
	for (auto const& widget : activeWidgets_ | std::views::reverse)
	{
		if (widget && widget->OnKeyboardKey(key, inputState, modifier) == INPUT_HANDLED)
		{
			break;
		}
	}
}

void UInterface::OpenWidgetInWindow(glm::uvec2 const& windowExtent, UObjectPtr<WWidget> const& widget, std::string_view name)
{
	if (!widget)
	{
		return;
	}

	pendingWindows_.Add(PendingWindow{ windowExtent, widget, std::string{ name } });
}

void UInterface::ClearPendingWindows()
{
	pendingWindows_.Clear();
}

auto UInterface::GetCursorStyle() const -> ECursorStyle
{
    for (auto const& widget : focusedWidgets_ | std::views::reverse)
    {
        if (Ensure(widget, Throw, "widget is null"))
        {
            auto const cursorStyle{ widget->GetCursorStyle() };
            if (cursorStyle != ECursorStyle::Default)
            {
                return cursorStyle;
            }
        }
    }

    return ECursorStyle::Arrow;
}

void UInterface::UpdateFocusedWidgets(glm::vec2 const& cursorPosition)
{
	WidgetSet newFocusedWidgets{};

	if (widget_)
	{
		widget_->PopulateFocusTree(newFocusedWidgets, cursorPosition);
	}

	for (auto const& widget : focusedWidgets_)
	{
	    if (Ensure(widget, Warning, "widget is null"))
	    {
	        if (!newFocusedWidgets.Contains(widget))
	        {
	            widget->SetUnfocused();
	        }
	    }
	}

	for (auto const& widget : newFocusedWidgets)
	{
	    if (Ensure(widget, Warning, "widget is null"))
	    {
		    if (!focusedWidgets_.Contains(widget))
		    {
			    widget->SetFocused();
		    }
		}
	}

	focusedWidgets_ = newFocusedWidgets;
}

void UInterface::UpdateActiveWidgets()
{
	for (auto const& widget : activeWidgets_)
	{
	    if (Ensure(widget, Warning, "widget is null"))
	    {
	        if (!focusedWidgets_.Contains(widget))
	        {
	            widget->SetInactive();
	        }
	    }
	}

	for (auto const& widget : focusedWidgets_)
	{
	    if (Ensure(widget, Warning, "widget is null"))
	    {
	        if (!activeWidgets_.Contains(widget))
	        {
	            widget->SetActive();
	        }
	    }
	}
	
	activeWidgets_ = focusedWidgets_;
}
