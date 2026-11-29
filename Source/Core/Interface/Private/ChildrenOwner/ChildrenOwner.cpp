#include "ChildrenOwner/ChildrenOwner.h"

#include <algorithm>
#include <math_utils/math_utils.h>

WChildrenOwner::~WChildrenOwner()
{
	for (auto const& child : children_)
	{		
		if (Ensure(child, Warning, "child is null!"))
		{
			child->SetParent(nullptr);
			Delete(child);
		}
	}
}

void WChildrenOwner::Remove()
{
	Base::Remove();

	for (auto const& child : children_)
	{
		if (Ensure(child, Warning, "child is null!"))
		{
			child->Remove();
		}
	}
}

void WChildrenOwner::Disown(WidgetPtr const& widget)
{
    // Debug only check, doesn't change the behavior because children_ can never contain Ptr()
    Check(widget != Ptr(), Warning, "widget is Ptr()");

	if (Ensure(widget, Warning, "widget is null"))
	{
	    auto const it{ children_.Find(widget) };

	    if (Ensure(children_.IsValidIterator(it), Warning, "widget not found in children_"))
	    {
	        SetState([this, widget, it]() {
                children_.Remove(it);
                widget->SetParent(nullptr);
            });

	        OnWidgetDisowned(widget);
	    }
	}
}

void WChildrenOwner::PopulateRenderGraph(UInterfaceRenderGraph& interfaceRenderGraph, UColor const& tint) const
{
	for (auto const& child : children_)
	{
		if (Ensure(child, Throw, "child is null"))
		{
		    if (child->GetIsDisplayed() && GetIsContentVisible() && (Tint != Colors::Transparent))
		    {
			    child->PopulateRenderGraph(interfaceRenderGraph, tint * Tint);
		    }
		}
	}
}

void WChildrenOwner::PopulateFocusTree(WidgetSet& widgets, glm::vec2 const& cursorPosition) const
{
	Base::PopulateFocusTree(widgets, cursorPosition);

	for (auto const& child : children_)
	{		
	    if (Ensure(child, Throw, "child is null"))
	    {
	        if (child->GetIsDisplayed())
	        {
	            child->PopulateFocusTree(widgets, cursorPosition);
	        }
	    }
	}
}

void WChildrenOwner::Refresh()
{
	if (GetShouldRefresh())
	{
		return Base::Refresh();
	}

	for (auto const& child : children_)
	{
	    if (Ensure(child, Throw, "child is null"))
	    {
	        child->Refresh();
	    }
	}
}

void WChildrenOwner::CacheBuild()
{
	for (auto const& child : children_)
	{
	    if (Ensure(child, Throw, "child is null"))
	    {
	        child->CacheBuild();
	    }
	}
}

void WChildrenOwner::SetChildren(WidgetSet const& widgets)
{
	SetState([this, widgets]() {
		for (auto const& child : children_)
		{
		    if (Ensure(child, Throw, "child is null"))
		    {
                child->SetParent(nullptr);
		    }
		}

		for (auto const& child : widgets)
		{
		    if (Ensure(child, Throw, "child is null"))
		    {
                child->SetParent(Ptr());
		    }
		}
		
		children_ = widgets;
	});
}

void WChildrenOwner::AddChild(WidgetPtr const& widget)
{
	if (Ensure(widget, Warning, "widget is null"))
	{
	    SetState([this, widget]() {
            widget->SetParent(Ptr());
            children_.Add(widget);
        });
	}
}

void WChildrenOwner::RemoveChild(WidgetPtr const& widget)
{
    if (Ensure(widget, Warning, "widget is null"))
    {
        SetState([this, widget]() {
            widget->SetParent(nullptr);
            children_.Remove(widget);
        });
    }
}

void WChildrenOwner::ReplaceChild(WidgetPtr const& oldWidget, WidgetPtr const& newWidget)
{
	SetState([this, oldWidget, newWidget]() {
		if (oldWidget)
		{
			oldWidget->SetParent(nullptr);
		}

		children_.Replace(oldWidget, newWidget);

		if (newWidget)
		{
			newWidget->SetParent(Ptr());
		}
	});
}

size WChildrenOwner::GetValidChildrenCount() const
{
	return std::ranges::count_if(children_,
		[](WidgetPtr const& child) { return child != nullptr; }
	);
}

#include "ChildrenOwner.generated.inl"
