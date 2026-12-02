#pragma once

#include "Optional.h"
#include "types.h"

struct UQueueFamilyIndices final
{
	UOptional<u32> graphicsFamily;
	UOptional<u32> presentFamily;

	[[nodiscard]] constexpr auto IsComplete() const noexcept -> b8
	{
		return graphicsFamily.HasValue() && presentFamily.HasValue();
	}
};