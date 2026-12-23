#pragma once

#include "type_traits.h"
#include "types.h"

struct UNullOpt final {};

inline constexpr UNullOpt NullOpt{};

template <typename T>
class UOptional final
{
public:
    using ValueType = T;

public:
    constexpr UOptional() noexcept(std::is_nothrow_constructible_v<ValueType>)
        : value_{}
        , hasValue_{ false }
    {}

    constexpr UOptional(UOptional&&) noexcept = default;
    constexpr UOptional(UOptional const&) noexcept = default;

    constexpr UOptional(UNullOpt) noexcept(std::is_nothrow_constructible_v<ValueType>)
        : value_{}
        , hasValue_{ false }
    {}

    constexpr UOptional(ValueType&& value) noexcept(std::is_nothrow_move_constructible_v<ValueType>)
        : value_{ Move(value) }
        , hasValue_{ true }
    {}

    constexpr UOptional(ValueType const& value) noexcept(std::is_nothrow_copy_constructible_v<ValueType>)
        : value_{ value }
        , hasValue_{ true }
    {}

    template <typename... Args>
        requires std::constructible_from<ValueType, Args...>
    constexpr UOptional(Args&&... args)
        : value_{ std::forward<Args>(args)... }
        , hasValue_{ true }
    {}

    constexpr auto operator=(UOptional&&) noexcept -> UOptional& = default;
    constexpr auto operator=(UOptional const&) noexcept -> UOptional& = default;

    [[nodiscard]] constexpr decltype(auto) Value(this auto&& self) noexcept
    {
        return self.value_;
    }

    [[nodiscard]] constexpr auto HasValue() const noexcept -> b8
    {
        return hasValue_;
    }

    [[nodiscard]] constexpr auto operator==(UOptional const& other) const noexcept(noexcept(value_ == other.value_)) -> b8
    {
        return !(hasValue_ || other.hasValue_) || (hasValue_ && other.hasValue_ && (value_ == other.value_));
    }

private:
    ValueType value_;
    b8 hasValue_;
};
