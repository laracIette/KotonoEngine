#pragma once

#include "Widget/Widget.h"

#include "Scrollbar.generated.h"

class WBox;
class WOffset;

ABSTRACT class WScrollbar : public WWidget
{
    GENERATED()

public:
    using ScrollCallback = Callback<f32>;

public:
    WScrollbar();
    ~WScrollbar() override;

protected:
    auto Build() -> WidgetPtr override;

public:
    void SetThickness(f32 thickness) const;
    void SetScrollableSize(f32 scrollableSize) const;
    void SetScrollRatio(f32 scrollRatio) const;

protected:
    virtual auto GetWrapAxis() const -> EAxis = 0;
    virtual auto GetScrollDeltaAxis(glm::vec2 const& delta) const -> f32 = 0;
    virtual auto GetBoxThickness() const -> f32 = 0;
    virtual auto GetBoxLength() const -> f32 = 0;
    virtual auto GetOffset() const -> f32 = 0;
    virtual auto GetScrollbarSize() const -> f32 = 0;

    virtual void SetBoxThickness(f32 thickness) const = 0;
    virtual void SetBoxLength(f32 length) const = 0;
    virtual void SetOffset(f32 offset) const = 0;

protected:
    UObjectPtr<WBox> Box;
    UObjectPtr<WOffset> Offset;

private:
    WritableProperty(ScrollCallback, onScroll_, OnScroll);
    WritableProperty(f32, minLength_, MinLength);
};
