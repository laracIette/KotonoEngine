#include "CoreWidgets/Scrollable/Scrollable.h"

#include "core_widgets.h"
#include "enum_utils.h"
#include "HorizontalScrollbar.h"
#include "VerticalScrollbar.h"

#include <glm/common.hpp>

WScrollable::WScrollable()
{
    StyleClass = KScrollableStyle_Class::Get();

    bounds_ = UCreate<WInfinite>{}();
    offset_ = UCreate<WOffset>{}();
    socket_ = UCreate<WSocket>{}();
    horizontalScrollbar_ = UCreate<WHorizontalScrollbar>{}();
    verticalScrollbar_ = UCreate<WVerticalScrollbar>{}();
}

WScrollable::~WScrollable()
{
    Delete(bounds_);
    Delete(offset_);
    Delete(socket_);
    Delete(horizontalScrollbar_);
    Delete(verticalScrollbar_);
}

auto WScrollable::Build() -> WidgetPtr
{
    auto const hasHorizontalScrollbar{ horizontalScrollbarStyle_.HasValue() };
    auto const hasVerticalScrollbar{ verticalScrollbarStyle_.HasValue() };

    auto const& [horizontalThickness, horizontalColor] { horizontalScrollbarStyle_.Value() };
    auto const& [verticalThickness, verticalColor] { verticalScrollbarStyle_.Value() };

    return (
        UCreate<WColumn>{}()
        | (
            UCreate<WRow>{}()
            | (
                UCreate<WExpanded>{}()
                | (
                    bounds_
                    | (
                        offset_
                        | (
                            socket_
                        )
                    )
                )
            )
            | (
                hasVerticalScrollbar ? (
                    verticalScrollbar_
                    | Apply(&WScrollbar::SetThickness, verticalThickness)
                    | Apply(&WScrollbar::SetTint, verticalColor)
                    | Apply(&WScrollbar::SetOnScroll, [this](f32 delta) {
                        Check(bounds_, Throw, "bounds_ is null");
                        Check(verticalScrollbar_, Throw, "verticalScrollbar_ is null");
                        delta *= bounds_->GetContentSize().y / verticalScrollbar_->GetSize().y;
                        Scroll({ 0.0f, delta });
                    })
                ) : (
                    nullptr
                )
            )
        )
        | (
            hasHorizontalScrollbar ? (
                horizontalScrollbar_
                | Apply(&WScrollbar::SetThickness, horizontalThickness)
                | Apply(&WScrollbar::SetTint, horizontalColor)
                | Apply(&WScrollbar::SetOnScroll, [this](f32 delta) {
                    Check(bounds_, Throw, "bounds_ is null");
                    Check(horizontalScrollbar_, Throw, "horizontalScrollbar_ is null");
                    delta *= bounds_->GetContentSize().x / horizontalScrollbar_->GetSize().x;
                    Scroll({ delta, 0.0f });
                })
            ) : (
                nullptr
            )
        )
    );
}

void WScrollable::OnDisplayed()
{
    Base::OnDisplayed();

    Check(bounds_, Throw, "bounds_ is null");
    Check(offset_, Throw, "offset_ is null");

    Check(horizontalScrollbar_, Throw, "horizontalScrollbar_ is null");
    Check(verticalScrollbar_, Throw, "verticalScrollbar_ is null");

    // We cache maxScroll a first time to avoid calling GetDesiredSize() twice
    auto maxScroll{ GetMaxScroll() };

    horizontalScrollbar_->SetScrollableSize(bounds_->GetContentSize().x);
    horizontalScrollbar_->SetScrollRatio(Clamp(offset_->GetOffset().x / maxScroll.x));

    verticalScrollbar_->SetScrollableSize(bounds_->GetContentSize().y);
    verticalScrollbar_->SetScrollRatio(Clamp(offset_->GetOffset().y / maxScroll.y));

    // We cache maxScroll a second time because the calls above have changed the result of GetDesiredSize()
    maxScroll = GetMaxScroll();

    horizontalScrollbar_->SetIsVisible(maxScroll.x < 0.0f);
    verticalScrollbar_->SetIsVisible(maxScroll.y < 0.0f);
}

void WScrollable::OnStyleChanged()
{
    Base::OnStyleChanged();

    if (UObjectPtr const style{ TryCast<KScrollableStyle const>(Style) })
    {
        horizontalScrollbarStyle_ = style->GetHorizontalScrollbar();
        verticalScrollbarStyle_ = style->GetVerticalScrollbar();
    }
}

auto WScrollable::OnMouseScroll(glm::vec2 const& delta) -> b8
{
	Scroll(delta * 10.0f);
	return INPUT_HANDLED;
}

auto WScrollable::GetChild() const -> WidgetPtr
{
    Check(socket_, Throw, "socket_ is null");
    return socket_->GetChild();
}

void WScrollable::SetChild(WidgetPtr const& widget) const
{
    Check(socket_, Throw, "socket_ is null");
    Delete(socket_->GetChild());
    socket_->SetChild(widget);
}

void WScrollable::SetAxis(EAxis axis) const
{
    Check(bounds_, Throw, "bounds_ is null");
    bounds_->SetAxis(axis);
}

void WScrollable::SetOffset(glm::vec2 const& offset) const
{
    Check(offset_, Throw, "offset_ is null");
    offset_->SetOffset(offset);
}

auto WScrollable::GetMaxScroll() const -> glm::vec2
{
    auto const bounds{ GetSize() };
    auto const desiredSize{ GetDesiredSize(bounds) };
    return glm::min(bounds - desiredSize, 0.0f);
}

void WScrollable::Scroll(glm::vec2 const& delta) const
{
    Check(bounds_, Throw, "bounds_ is null");
    Check(offset_, Throw, "offset_ is null");

    auto const maxOffset{ GetMaxScroll() };

    auto axis{ bounds_->GetAxis() };
    auto offset{ offset_->GetOffset() };

    offset += delta;
    offset = glm::clamp(offset, maxOffset, { 0.0f, 0.0f });
    offset.x = UEnum{ axis }.HasFlag(EAxis::Horizontal) ? offset.x : 0.0f;
    offset.y = UEnum{ axis }.HasFlag(EAxis::Vertical) ? offset.y : 0.0f;

    offset_->SetOffset(offset);
}

#include "Scrollable.generated.inl"
