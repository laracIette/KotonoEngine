#include "CoreWidgets/Infinite/Infinite.h"

WInfinite::WInfinite()
    : axis_{ EAxis::All }
{
}

auto WInfinite::GetChildDisplaySettings(UWidgetDisplaySettings displaySettings) const -> UWidgetDisplaySettings
{
    switch (axis_)
    {
    case EAxis::Horizontal:
        displaySettings.bounds.x = INFINITY;
        break;
    case EAxis::Vertical:
        displaySettings.bounds.y = INFINITY;
        break;
    case EAxis::All:
        displaySettings.bounds = { INFINITY, INFINITY };
        break;
    }

    return displaySettings;
}

#include "Infinite.generated.inl"
