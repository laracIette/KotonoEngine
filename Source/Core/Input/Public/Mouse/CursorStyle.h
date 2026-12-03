#pragma once

#include "types.h"

enum class ECursorStyle : u8
{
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
