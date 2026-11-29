#include "CoreWidgets/Switcher/Switcher.h"

#include "core_widgets.h"

WSwitcher::WSwitcher()
	: activeWidget_{ 0 }
{
	stack_ = UCreate<WStack>{}();
}

WSwitcher::~WSwitcher()
{
	Delete(stack_);
}

auto WSwitcher::Build() -> WidgetPtr
{
	return stack_;
}

auto WSwitcher::GetChildren() const -> WidgetSet const&
{
	Check(stack_, Throw, "stack_ is null");
	return stack_->GetChildren();
}

void WSwitcher::SetChildren(WidgetSet const& children) const
{
	if (Ensure(stack_, Throw, "stack_ is null"))
	{
	    stack_->SetChildren(children);
	    UpdateChildrenVisibility();
	}
}

void WSwitcher::AddChild(WidgetPtr const& child) const
{
    if (Ensure(stack_, Throw, "stack_ is null"))
    {
        if (Ensure(child, Throw, "child is null"))
        {
            stack_->AddChild(child);
            child->SetIsVisible(GetChildren().LastIndex() == activeWidget_);
        }
    }
}

void WSwitcher::SetActiveWidget(u32 activeWidget)
{
	if (Ensure(activeWidget < GetChildren().Size(), Warning, "activeWidget should be lower than the children count"))
	{
	    activeWidget_ = activeWidget;
	    UpdateChildrenVisibility();
	}
}

void WSwitcher::UpdateChildrenVisibility() const
{	
	for (auto const& [index, child] : GetChildren() | std::views::enumerate)
	{
		if (Ensure(child, Throw, "child is null"))
		{
		    child->SetIsVisible(activeWidget_ == index);
		}
	}
}

#include "Switcher.generated.inl"
