#pragma once

#include "types.h"

enum class ECursorStyle : u8
{
    // Don't override the cursor style
    Default,
    Arrow,
    IBeam,
    Crosshair,
    PointingHand,
    ResizeHorizontal,
    ResizeVertical,
    ResizeTopLeftBottomRight,
    ResizeTopRightBottomLeft,
    ResizeAll,
    NotAllowed,
};
