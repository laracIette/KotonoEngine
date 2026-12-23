#pragma once

#include "Scrollbar.h"

#include "HorizontalScrollbar.generated.h"

class WHorizontalScrollbar final : public WScrollbar
{
    GENERATED()

protected:
    auto GetWrapAxis() const -> EAxis override;
    auto GetScrollDeltaAxis(glm::vec2 const& delta) const -> f32 override;
    auto GetBoxThickness() const -> f32 override;
    auto GetBoxLength() const -> f32 override;
    auto GetOffset() const -> f32 override;
    auto GetScrollbarSize() const -> f32 override;

    void SetBoxThickness(f32 thickness) const override;
    void SetBoxLength(f32 length) const override;
    void SetOffset(f32 offset) const override;
};
