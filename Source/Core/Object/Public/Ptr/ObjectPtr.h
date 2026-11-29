#pragma once
#include "Ptr.h"

#include "type_traits.h"
#include "Object/ObjectBase.h"

template <class Base, class Derived>
concept StrictBaseOf = VIsStrictBaseOf<Base, Derived>;

template <class TPtr>
class UObjectPtr final : public UPtr<TPtr, KObjectBase>
{
private:
	friend std::hash<UObjectPtr>;
	
	template <class T>
	friend void Delete(UObjectPtr<T> const& ptr);
	
	template <class Derived, StrictBaseOf<Derived> Base>
	friend auto Cast(UObjectPtr<Base>&& ptr) noexcept -> UObjectPtr<Derived>;
	
	template <class Derived, StrictBaseOf<Derived> Base>
	friend auto Cast(UObjectPtr<Base> const& ptr) noexcept -> UObjectPtr<Derived>;
	
	template <class Derived, StrictBaseOf<Derived> Base>
	friend auto TryCast(UObjectPtr<Base>&& ptr) noexcept -> UObjectPtr<Derived>;
	
	template <class Derived, StrictBaseOf<Derived> Base>
	friend auto TryCast(UObjectPtr<Base> const& ptr) noexcept -> UObjectPtr<Derived>;
	
public:
	using UPtr<TPtr, KObjectBase>::UPtr;
	using UPtr<TPtr, KObjectBase>::operator=;
};

template <class TPtr>
inline void Delete(UObjectPtr<TPtr> const& ptr)
{
	if (ptr.Data && ptr.Data->pointer)
	{
		delete ptr.Data->pointer;
		ptr.Data->pointer = nullptr;
	}
}

template <class T>
struct is_object_ptr : std::false_type {};

template <class T>
struct is_object_ptr<UObjectPtr<T>> : std::true_type {};

template <class T>
inline constexpr bool is_object_ptr_v{ is_object_ptr<T>::value };

template <class T>
concept ObjectPtr = is_object_ptr_v<T>;

template <std::ranges::input_range R>
    requires is_object_ptr_v<std::ranges::range_value_t<R>>
inline void Delete(R&& range)
{
    for (auto const& ptr : range)
    {
        Delete(ptr);
    }
}

/// Unsafe, equivalent of reinterpret_cast
template <class Derived, StrictBaseOf<Derived> Base>
inline auto Cast(UObjectPtr<Base>&& ptr) noexcept -> UObjectPtr<Derived>
{
	return UObjectPtr<Derived>{ std::move(ptr) };
}

/// Unsafe, equivalent of reinterpret_cast
template <class Derived, StrictBaseOf<Derived> Base>
inline auto Cast(UObjectPtr<Base> const& ptr) noexcept -> UObjectPtr<Derived>
{
	return UObjectPtr<Derived>{ ptr };
}

/// Safe, equivalent of dynamic_cast
template <class Derived, StrictBaseOf<Derived> Base>
inline auto TryCast(UObjectPtr<Base>&& ptr) noexcept -> UObjectPtr<Derived>
{
	if (ptr && dynamic_cast<Derived*>(ptr.Get()))
	{
		return UObjectPtr<Derived>{ std::move(ptr) };
	}
	return nullptr;
}

/// Safe, equivalent of dynamic_cast
template <class Derived, StrictBaseOf<Derived> Base>
inline auto TryCast(UObjectPtr<Base> const& ptr) noexcept -> UObjectPtr<Derived>
{
	if (ptr && dynamic_cast<Derived*>(ptr.Get()))
	{
		return UObjectPtr<Derived>{ ptr };
	}
	return nullptr;
}

template <class TPtr>
struct std::hash<UObjectPtr<TPtr>>
{
	auto operator()(UObjectPtr<TPtr> const& ptr) const noexcept -> ::size
	{
		return std::hash<void*>{}(ptr.Data);
	}
};

template <class T>
struct IsCopyable<UObjectPtr<T>> final : std::true_type {};
