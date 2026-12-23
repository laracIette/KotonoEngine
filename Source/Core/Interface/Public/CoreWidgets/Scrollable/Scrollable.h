#pragma once
#include "Widget/Widget.h"

#include "ScrollableStyle.h"

#include "Scrollable.generated.h"

class WScrollbar;
class WInfinite;
class WOffset;
class WSocket;

/// Makes the child of this widget scrollable while cropping the overflowing content
class WScrollable final : public WWidget
{
	GENERATED()

public:
	WScrollable();
    ~WScrollable() override;

protected:
    auto Build() -> WidgetPtr override;

    void OnDisplayed() override;

    void OnStyleChanged() override;

public:
	auto OnMouseScroll(glm::vec2 const& delta) -> b8 override;

    auto GetChild() const -> WidgetPtr;
    void SetChild(WidgetPtr const& widget) const;

    void SetAxis(EAxis axis) const;
    void SetOffset(glm::vec2 const& offset) const;

    Setter(UPtr<KScrollableStyle_Class const>, StyleClass, StyleClass);

private:
    auto GetMaxScroll() const -> glm::vec2;

    void Scroll(glm::vec2 const& delta) const;

private:
    UObjectPtr<WInfinite> bounds_;
    UObjectPtr<WOffset> offset_;
    UObjectPtr<WSocket> socket_;

    UObjectPtr<WScrollbar> horizontalScrollbar_;
    UObjectPtr<WScrollbar> verticalScrollbar_;

    UOptional<KScrollableStyle::Scrollbar> horizontalScrollbarStyle_;
    UOptional<KScrollableStyle::Scrollbar> verticalScrollbarStyle_;
};