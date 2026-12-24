#include "CoreWidgets/List/List.h"

#include "CoreWidgets/Scrollable/VerticalScrollableStyle.h"
#include "core_widgets.h"
#include "ListBody/ListBody.h"

WList::WList()
{
	scrollable_ = UCreate<WScrollable>{ "List Scrollable" }();
	body_ = UCreate<WListBody>{ "List Body" }();
}

WList::~WList()
{
    Delete(scrollable_);
    Delete(body_);
}

auto WList::Build() -> WidgetPtr
{
	return (
		UCreate<WCrop>{}()
		| (
			scrollable_
			| Apply(&WScrollable::SetStyleClass, KVerticalScrollableStyle_Class::Get())
			| Apply(&WScrollable::SetAxis, EAxis::Vertical)
			| (
				body_
			)
		)
	);
}

auto WList::GetChildren() const -> WidgetSet const&
{
	return body_->GetChildren();
}

void WList::SetChildren(WidgetSet const& children)
{
    body_->SetChildren(children);
    scrollable_->SetOffset({ 0.0f, 0.0f });
}

void WList::AddChild(WidgetPtr const& child)
{
    body_->AddChild(child);
}

auto WList::GetSpacing() const -> f32
{
    return body_->GetSpacing();
}

void WList::SetSpacing(f32 spacing) const
{
	body_->SetSpacing(spacing);
}

void WList::ReplaceChild(WidgetPtr const& oldWidget, WidgetPtr const& newWidget) const
{
	body_->ReplaceChild(oldWidget, newWidget);
}

#include "List.generated.inl"
