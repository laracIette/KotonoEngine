#include "Splitter.h"

#include <ChildrenOwner/ChildrenOwner.h>

WidgetPtr WSplitter::Build()
{
	return (
		ChildrenOwner
		| Apply(&WChildrenOwner::SetOnDisowned, [this](WidgetPtr const& widget) { RemoveChild(widget); })
	);
}

void WSplitter::SetChildren(WidgetSet const& children)
{
	for (auto const& child : children)
	{
		AddChild(child);
	}
}

void WSplitter::AddChild(WidgetPtr const& child)
{
	if (Ensure(child, Warning, "child is null"))
	{
	    if (!ChildrenOwner->GetChildren().IsEmpty())
	    {
	        UObjectPtr const separator{ MakeSeparator() };
	        ChildrenOwner->AddChild(separator);
	        childSeparators_.TryEmplace(child, separator);
	    }
	    ChildrenOwner->AddChild(child);
	}
}

void WSplitter::RemoveChild(WidgetPtr const& child)
{
    if (Ensure(child, Warning, "child is null"))
    {
        auto const it{ childSeparators_.Find(child) };
        if (childSeparators_.IsValidIterator(it))
        {
            UObjectPtr const separator{ it->second };
            Check(separator, Throw, "separator is null");

            Delete(separator);

            childSeparators_.Remove(it);
        }
    }
}

#include "Splitter.generated.inl"
