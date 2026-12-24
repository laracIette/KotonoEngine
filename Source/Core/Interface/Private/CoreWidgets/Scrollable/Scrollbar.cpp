#include "Scrollbar.h"

#include "core_widgets.h"

WScrollbar::WScrollbar()
    : minLength_{ 32.0f }
{
    Box = UCreate<WBox>{}();
    Offset = UCreate<WOffset>{}();
}

WScrollbar::~WScrollbar()
{
    Delete(Box);
    Delete(Offset);
}

auto WScrollbar::Build() -> WidgetPtr
{
    return (
        UCreate<WWrap>{}()
        | Apply(&WWrap::SetAxis, GetWrapAxis())
        | (
            UCreate<WStack>{}()
            | (
                UCreate<WButton>{}()
                | Apply(&WButton::SetTint, Colors::White.WithAlpha(0.02f))
                | Apply(&WButton::SetCursorStyle, ECursorStyle::Arrow)
                | Apply(&WButton::SetOnPressed, [this](WButton::InputEvent const& event) {
                    Check(Box, Throw, "Box is null");
                    Check(Offset, Throw, "Offset is null");

                    auto const offset{ event.position - Offset->GetPosition() - Offset->GetOffset() - Box->GetSize() / 2.0f };

                    if (onScroll_)
                    {
                        onScroll_(GetScrollDelta(offset));
                    }
                })
            )
            | (
                Offset
                | (
                    Box
                    | (
                        UCreate<WButton>{}()
                        | Apply(&WButton::SetOnDrag, [this](WButton::DragEvent const& event) {
                            if (onScroll_)
                            {
                                onScroll_(GetScrollDelta(event.delta));
                            }
                        })
                    )
                )
            )
        )
    );
}

void WScrollbar::SetThickness(f32 thickness) const
{
    Check(Box, Throw, "Box is null");

    if (GetBoxThickness() == thickness) return; // temp fix to avoid infinite refresh

    SetBoxThickness(thickness);
}

void WScrollbar::SetScrollableSize(f32 scrollableSize) const
{
    Check(Box, Throw, "Box is null");

    auto const size{ GetScrollbarSize() };
    auto length{ size };

    if (scrollableSize > size && scrollableSize > 0.0f)
    {
        auto const ratio{ size / scrollableSize };
        length = std::clamp(size * ratio, std::min(minLength_, size), size);
    }

    if (GetBoxLength() == length) return; // temp fix to avoid infinite refresh

    SetBoxLength(length);
}

void WScrollbar::SetScrollRatio(f32 scrollRatio) const
{
    Check(Offset, Throw, "Offset is null");

    auto const maxOffset{ GetScrollbarSize() - GetBoxLength() };
    auto const offset{ maxOffset * scrollRatio };

    if (GetOffset() == offset) return; // temp fix to avoid infinite refresh

    SetOffset(offset);
}

#include "Scrollbar.generated.inl"
