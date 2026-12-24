#pragma once
#include "Widget/Widget.h"

#include "ButtonStyle.h"
#include "Mouse/CursorStyle.h"

#include "Button.generated.h"

/// Set the widget's bounds as interactable
class WButton final : public WWidget
{
    GENERATED()

public:
    struct DragEvent
    {
        glm::vec2 position;
        glm::vec2 delta;
        glm::vec2 total;
    };

    struct InputEvent
    {
        glm::vec2 position;
        EModifier modifier;
    };

public:
    using InputCallback = Callback<InputEvent>;
	using DragCallback = Callback<DragEvent>;
	
public:
	WButton();
	
protected:
	void Init() override;

	void OnStyleChanged() override;

	auto GetCanCache() const -> b8 override;
	
public:
    auto GetCursorStyle() const -> UOptional<ECursorStyle> override;

	void PopulateRenderGraph(UInterfaceRenderGraph& interfaceRenderGraph, UColor const& tint) const override;

	auto OnMouseButton(EButton button, EInputState inputState, EModifier modifier) -> b8 override;
	auto OnMouseMove(glm::vec2 const& delta, glm::vec2 const& position) -> b8 override;
	
	/// Activate if the button is deactivated and triggers the OnActivated event
	void Activate();
	
	/// Deactivate if the button is activated and triggers the OnDeactivated event
	void Deactivate();

	Setter(UPtr<KButtonStyle_Class const>, StyleClass, StyleClass);

	GetterAndSetter(b8, UBindable<b8>, isEnabled_, IsEnabled);

private:
	void PopulateRenderGraphShadow(UInterfaceRenderGraph& interfaceRenderGraph, UColor const& tint, KButtonStyle::State const& state) const;
	void PopulateRenderGraphImage(UInterfaceRenderGraph& interfaceRenderGraph, UColor const& tint, KButtonStyle::State const& state) const;

private:
	UBindable<b8> isEnabled_;

	ReadonlyProperty(b8, isPressed_, IsPressed);
	ReadonlyProperty(b8, isActivated_, IsActivated);

	WritableProperty(b8, isActivatable_, IsActivatable);
	WritableProperty(b8, startActivated_, StartActivated);

	WritableProperty(InputCallback, onClicked_, OnClicked);
	WritableProperty(InputCallback, onPressed_, OnPressed);
	WritableProperty(InputCallback, onReleased_, OnReleased);
	WritableProperty(VoidCallback, onActivated_, OnActivated);
	WritableProperty(VoidCallback, onDeactivated_, OnDeactivated);

	WritableProperty(DragCallback, onDrag_, OnDrag);
	
	glm::vec2 cursorPosition_;
	glm::vec2 pressedCursorPosition_;
	
	KButtonStyle::State disabledState_;
	KButtonStyle::State normalState_;
	KButtonStyle::State focusedState_;
	KButtonStyle::State pressedState_;
	KButtonStyle::State activatedNormalState_;
	KButtonStyle::State activatedFocusedState_;
	KButtonStyle::State activatedPressedState_;
	b8 hasShadow_;
	glm::vec2 shadowOffset_;
	UColor shadowColor_;
};

