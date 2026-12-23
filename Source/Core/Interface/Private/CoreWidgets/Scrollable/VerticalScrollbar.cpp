#include "VerticalScrollbar.h"

#include "CoreWidgets/Box/Box.h"
#include "CoreWidgets/Offset/Offset.h"

auto WVerticalScrollbar::GetWrapAxis() const -> EAxis
{
    return EAxis::Horizontal;
}

auto WVerticalScrollbar::GetScrollDeltaAxis(glm::vec2 const& delta) const -> f32
{
    return -delta.y;
}

auto WVerticalScrollbar::GetBoxThickness() const -> f32
{
    Check(Box, Throw, "Box is null");
    return Box->GetSize().x;
}

auto WVerticalScrollbar::GetBoxLength() const -> f32
{
    Check(Box, Throw, "Box is null");
    return Box->GetSize().y;
}

auto WVerticalScrollbar::GetOffset() const -> f32
{
    Check(Offset, Throw, "Offset is null");
    return Offset->GetOffset().y;
}

auto WVerticalScrollbar::GetScrollbarSize() const -> f32
{
    return GetSize().y;
}

void WVerticalScrollbar::SetBoxThickness(f32 thickness) const
{
    Check(Box, Throw, "Box is null");
    Box->SetSize({ thickness, GetBoxLength() });
}

void WVerticalScrollbar::SetBoxLength(f32 length) const
{
    Check(Box, Throw, "Box is null");
    Box->SetSize({ GetBoxThickness(), length });
}

void WVerticalScrollbar::SetOffset(f32 offset) const
{
    Check(Offset, Throw, "Offset is null");
    Offset->SetOffset({ 0.0f, offset });
}

#include "VerticalScrollbar.generated.inl"
