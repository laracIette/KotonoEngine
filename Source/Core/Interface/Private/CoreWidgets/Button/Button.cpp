#include "CoreWidgets/Button/Button.h"

#include "CoreWidgets/Button/ButtonStyle.h"

#include <RenderGraph/InterfaceRenderGraph.h>

WButton::WButton()
	: isEnabled_{ true }
	, isPressed_{ false }
	, isActivated_{ false }
	, isActivatable_{ false }
	, startActivated_{ false }
    , cursorPosition_{ 0.0f, 0.0f }
    , pressedCursorPosition_{ 0.0f, 0.0f }
	, disabledState_{}
	, normalState_{}
	, focusedState_{}
	, pressedState_{}
	, activatedNormalState_{}
	, activatedFocusedState_{}
	, activatedPressedState_{}
	, hasShadow_{ false }
	, shadowOffset_{ 0.0f, 0.0f }
{
	StyleClass = KButtonStyle_Class::Get();
    CursorStyle = ECursorStyle::PointingHand;
}

void WButton::Init()
{
	Base::Init();
	
	isActivated_ = startActivated_;
	
	if (UObjectPtr const buttonStyle{ TryCast<KButtonStyle>(Style) })
	{
		disabledState_ = buttonStyle->GetDisabledState();
		normalState_ = buttonStyle->GetNormalState();
		focusedState_ = buttonStyle->GetFocusedState();
		pressedState_ = buttonStyle->GetPressedState();
		activatedNormalState_ = buttonStyle->GetActivatedNormalState();
		activatedFocusedState_ = buttonStyle->GetActivatedFocusedState();
		activatedPressedState_ = buttonStyle->GetActivatedPressedState();
		hasShadow_ = buttonStyle->GetHasShadow();
		shadowOffset_ = buttonStyle->GetShadowOffset();
		shadowColor_ = buttonStyle->GetShadowColor();
	}
}

auto WButton::GetCanCache() const -> b8
{
    return Base::GetCanCache()
        && isEnabled_.GetIsValue();
}

auto WButton::GetCursorStyle() const -> ECursorStyle
{
    return GetIsEnabled() ? CursorStyle : ECursorStyle::Default;
}

void WButton::PopulateRenderGraph(UInterfaceRenderGraph& interfaceRenderGraph, UColor const& tint) const
{
    auto const& state { [this]() -> KButtonStyle::State const& {
        if (!GetIsEnabled())	return disabledState_;
        if (isPressed_)			return isActivated_ ? activatedPressedState_ : pressedState_;
        if (GetIsFocused())		return isActivated_ ? activatedFocusedState_ : focusedState_;
        return isActivated_ ? activatedNormalState_ : normalState_;
    }() };

    if (hasShadow_)
    {
        PopulateRenderGraphShadow(interfaceRenderGraph, tint, state);
    }
    PopulateRenderGraphImage(interfaceRenderGraph, tint, state);
}

auto WButton::OnMouseButton(EButton button, EInputState inputState, EModifier modifier) -> b8
{
	if (!isEnabled_)
	{
		return INPUT_UNHANDLED;
	}

	if (button != EButton::Left)
	{
		return INPUT_UNHANDLED;
	}

	switch (inputState)
	{
	case EInputState::Pressed:
	{
		isPressed_ = true;
		pressedCursorPosition_ = cursorPosition_;

		if (onPressed_)
		{
			onPressed_(modifier);
		}

		if (isActivatable_)
		{
			isActivated_ = !isActivated_;

			if (isActivated_)
			{
			    if (onActivated_)
			    {
				    onActivated_();
			    }
			}
			else
			{
			    if (onDeactivated_)
			    {
			        onDeactivated_();
			    }
			}
		}

		return INPUT_HANDLED;
	}
	case EInputState::Released:
	{
		if (!isPressed_)
		{
			break;
		}

		isPressed_ = false;

		if (onReleased_)
		{
			onReleased_(modifier);
		}

		if (!GetIsFocused())
		{
			break;
		}
		
		if (onClicked_)
		{
			onClicked_(modifier);
		}

		return INPUT_HANDLED;
	}
	default:
		break;
	}

	return INPUT_UNHANDLED;
}

auto WButton::OnMouseMove(glm::vec2 const& delta, glm::vec2 const& position) -> b8
{
	if (!isEnabled_)
	{
		return INPUT_UNHANDLED;
	}
	
	cursorPosition_ = position;

	if (!isPressed_)
	{
		return INPUT_UNHANDLED;
	}
	
	if (onDrag_)
	{
		onDrag_(delta, position - pressedCursorPosition_);
	}

	return INPUT_HANDLED;
}

void WButton::Activate()
{
	Check(isActivatable_, Warning, "button is not activatable");
	Check(isActivated_, Warning, "button is already activated");
	Check(onActivated_, Warning, "onActivated_ is null");
	
	if (!isActivatable_ || isActivated_)
	{
		return;
	}
	
	isActivated_ = true;
	
	if (onActivated_)
	{
		onActivated_();
	}
}

void WButton::Deactivate()
{
	Check(isActivatable_, Warning, "button is not activatable");
	Check(!isActivated_, Warning, "button is already deactivated");
	Check(onDeactivated_, Warning, "onDeactivated_ is null");
	
	if (!isActivatable_ || !isActivated_)
	{
		return;
	}
	
	isActivated_ = false;
	
	if (onDeactivated_)
	{
		onDeactivated_();
	}
}

void WButton::PopulateRenderGraphShadow(UInterfaceRenderGraph& interfaceRenderGraph, UColor const& tint, KButtonStyle::State const& state) const
{
	switch (state.imageType)
	{
	case KButtonStyle::EImageType::None:
	{
		break;
	}
	case KButtonStyle::EImageType::Normal:
	{
		interfaceRenderGraph.drawDatas.Add(
			UInterfaceDrawData::MakeImage(
				GetScissor(),
				GetModelMatrix(),
				shadowColor_ * tint * Tint,
				UPath{ "${ENGINE_DIRECTORY}/Assets/textures/white_texture.jpg" },
				GetIsVisible()
			)
		);
		break;
	}
	case KButtonStyle::EImageType::Rounded:
	{
		interfaceRenderGraph.drawDatas.Add(
			UInterfaceDrawData::MakeRoundedImage(
				GetScissor(),
				GetModelMatrix(),
				shadowColor_ * tint * Tint,
				UPath{ "${ENGINE_DIRECTORY}/Assets/textures/white_texture.jpg" },
				state.corners,
				GetPosition(),
				GetSize(),
				GetIsVisible()
			)
		);
		break;
	}
	}
}

void WButton::PopulateRenderGraphImage(UInterfaceRenderGraph& interfaceRenderGraph, UColor const& tint, KButtonStyle::State const& state) const
{
	glm::mat4 modelMatrix;
	glm::vec2 position;
	
	if (hasShadow_ && !isPressed_)
	{
		modelMatrix = GetModelMatrix(GetPosition() + shadowOffset_, 0.0f, GetSize());
		position = GetPosition() + shadowOffset_;
	}
	else
	{
		modelMatrix = GetModelMatrix();
		position = GetPosition();
	}
	
	switch (state.imageType)
	{
	case KButtonStyle::EImageType::None:
	{
		break;
	}
	case KButtonStyle::EImageType::Normal:
	{
		interfaceRenderGraph.drawDatas.Add(
			UInterfaceDrawData::MakeImage(
				GetScissor(),
				modelMatrix,
				state.color * tint * Tint,
				state.texture,
				GetIsVisible()
			)
		);
		break;
	}
	case KButtonStyle::EImageType::Rounded:
	{
		interfaceRenderGraph.drawDatas.Add(
			UInterfaceDrawData::MakeRoundedImage(
				GetScissor(),
				modelMatrix,
				state.color * tint * Tint,
				state.texture,
				state.corners,
				position,
				GetSize(),
				GetIsVisible()
			)
		);
		break;
	}
	}
}

#include "Button.generated.inl"
