#include "HorizontalScrollbar.h"

#include "CoreWidgets/Box/Box.h"
#include "CoreWidgets/Offset/Offset.h"

auto WHorizontalScrollbar::GetWrapAxis() const -> EAxis
{
    return EAxis::Vertical;
}

auto WHorizontalScrollbar::GetScrollDeltaAxis(glm::vec2 const& delta) const -> f32
{
    return -delta.x;
}

auto WHorizontalScrollbar::GetBoxThickness() const -> f32
{
    Check(Box, Throw, "Box is null");
    return Box->GetSize().y;
}

auto WHorizontalScrollbar::GetBoxLength() const -> f32
{
    Check(Box, Throw, "Box is null");
    return Box->GetSize().x;
}

auto WHorizontalScrollbar::GetOffset() const -> f32
{
    Check(Offset, Throw, "Offset is null");
    return Offset->GetOffset().x;
}

auto WHorizontalScrollbar::GetScrollbarSize() const -> f32
{
    return GetSize().x;
}

void WHorizontalScrollbar::SetBoxThickness(f32 thickness) const
{
    Check(Box, Throw, "Box is null");
    Box->SetSize({ GetBoxLength(), thickness });
}

void WHorizontalScrollbar::SetBoxLength(f32 length) const
{
    Check(Box, Throw, "Box is null");
    Box->SetSize({ length, GetBoxThickness() });
}

void WHorizontalScrollbar::SetOffset(f32 offset) const
{
    Check(Offset, Throw, "Offset is null");
    Offset->SetOffset({ offset, 0.0f });
}

#include "HorizontalScrollbar.generated.inl"
