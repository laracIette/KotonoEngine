#pragma once

#include "ChildOwner/ChildOwner.h"

#include "Infinite.generated.h"

class WInfinite final : public WChildOwner
{
    GENERATED()

public:
    WInfinite();

protected:
    auto GetChildDisplaySettings(UWidgetDisplaySettings displaySettings) const -> UWidgetDisplaySettings override;

private:
	StateProperty(EAxis, axis_, Axis);

};
