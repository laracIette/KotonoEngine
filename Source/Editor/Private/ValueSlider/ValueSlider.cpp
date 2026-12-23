#include "ValueSlider.h"

#include "InputTextBox/InputTextBox.h"
#include <core_widgets.h>

WidgetPtr WValueSlider::Build()
{
	return (
		UCreate<WStack>{}()
		| (
			UCreate<WButton>{}()
			| Apply(&WButton::SetCursorStyle, ECursorStyle::ResizeHorizontal)
			| Apply(&WButton::SetOnDrag, [this](WButton::DragEvent const& event) {
			    if (onSlide_)
			    {
			        onSlide_(event.delta.x);
			    }
			})
		)
		| (
			UCreate<WInputTextBox>{}()
			| Apply(&WInputTextBox::SetValueToString, [this]() {
			    return valueToString_ ? valueToString_() : "";
			})
			| Apply(&WInputTextBox::SetOnTextChanged, [this](std::string_view text) {
			    if (onTextChanged_)
			    {
			        onTextChanged_(text);
			    }
			})
		)
	);
}

#include "ValueSlider.generated.inl"