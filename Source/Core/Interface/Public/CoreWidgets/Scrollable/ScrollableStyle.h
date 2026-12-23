#pragma once
#include "Widget/WidgetStyle.h"

#include "Color.h"

#include "ScrollableStyle.generated.h"

class KScrollableStyle final : public KWidgetStyle
{
    GENERATED()

public:
    struct Scrollbar
    {
        f32 thickness;
        UColor color;
    };

public:
    KScrollableStyle();

private:
    ProtectedProperty(UOptional<Scrollbar>, HorizontalScrollbar);
    ProtectedProperty(UOptional<Scrollbar>, VerticalScrollbar);
};
