#pragma once
#include <types.h>
struct UPadding final
{
	f32 l, t, r, b;

	static constexpr auto Left(f32 left)     noexcept -> UPadding { return { left, 0.0f, 0.0f, 0.0f }; }
	static constexpr auto Top(f32 top)       noexcept -> UPadding { return { 0.0f, top, 0.0f, 0.0f }; }
	static constexpr auto Right(f32 right)   noexcept -> UPadding { return { 0.0f, 0.0f, right, 0.0f }; }
	static constexpr auto Bottom(f32 bottom) noexcept -> UPadding { return { 0.0f, 0.0f, 0.0f, bottom }; }

	static constexpr auto All(f32 v) noexcept -> UPadding { return { v, v, v, v }; }

	static consteval auto Zero() noexcept -> UPadding { return { 0.0f, 0.0f, 0.0f, 0.0f }; }

	constexpr auto WithLeft(f32 left)     const noexcept -> UPadding { return { left, t, r, b }; }
	constexpr auto WithTop(f32 top)       const noexcept -> UPadding { return { l, top, r, b }; }
	constexpr auto WithRight(f32 right)   const noexcept -> UPadding { return { l, t, right, b }; }
	constexpr auto WithBottom(f32 bottom) const noexcept -> UPadding { return { l, t, r, bottom }; }

    constexpr auto operator==(UPadding const&) const noexcept -> b8 = default;
};