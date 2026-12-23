#include "CoreWidgets/Spacer/Spacer.h"

#include <enum_utils.h>

WSpacer::WSpacer(EAxis axis)
	: axis_{ axis }
{
}

glm::vec2 WSpacer::GetContentSize(glm::vec2 const& bounds) const
{
	glm::vec2 size{ bounds };

	if (UEnum{ axis_ }.HasFlag(EAxis::Horizontal))
	{
		size.y = 0.0f;
	}
	if (UEnum{ axis_ }.HasFlag(EAxis::Vertical))
	{
		size.x = 0.0f;
	}
	
	size = glm::min(size, bounds);
	return size;
}

EExpand WSpacer::GetExpand() const
{
	switch (axis_)
	{
	case EAxis::All:		return EExpand::All;
	case EAxis::Horizontal: return EExpand::Horizontal;
	case EAxis::Vertical:	return EExpand::Vertical;
	default:				return EExpand::None;
	}
}

EFlex WSpacer::GetFlex() const
{
	switch (axis_)
	{
	case EAxis::All:		return EFlex::All;
	case EAxis::Horizontal: return EFlex::Horizontal;
	case EAxis::Vertical:	return EFlex::Vertical;
	default:				return EFlex::None;
	}
}

#include "Spacer.generated.inl"
