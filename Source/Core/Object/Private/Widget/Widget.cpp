#include "Widget/Widget.h"

#include "enum_utils.h"
#include "Interface/Interface.h"
#include "Macros/Log.h"
#include "math_utils/math_utils.h"
#include "RenderGraph/InterfaceRenderGraph.h"
#include "Widget/WidgetStyle.h"

#include <glm/ext/matrix_transform.hpp>

static constexpr auto getUpdatedFlex(glm::vec2 const& left, glm::vec2 const& right) noexcept -> EFlex
{
	if (left.x != right.x)
	{
		if (left.y != right.y)	return EFlex::All;
		else					return EFlex::Horizontal;
	}
	return EFlex::Vertical;
}

static constexpr auto isVisible(UWidgetDisplaySettings const& displaySettings) noexcept -> b8
{
	return is_overlapping(displaySettings.position, displaySettings.bounds, displaySettings.scissor.offset, displaySettings.scissor.extent);
}

WWidget::WWidget()
	: Tint{ Colors::White }
	, StyleClass{ KWidgetStyle_Class::Get() }
	, Style{ nullptr }
    , CursorStyle{ NullOpt }
	, build_{ nullptr }
    , slotDisplaySettings_{}
	, isDirty_{ false }
	, isVisible_{ true }
	, parent_{ nullptr }
	, propagateVisibility_{ true }
	, isDisplayed_{ false }
	, isFocused_{ false }
	, isActive_{ false }
    , contentSize_{}
    , modelMatrix_{}
	, expandWeight_{ 1.0f, 1.0f }
{
}

WWidget::~WWidget()
{
	if (HasBuild())
	{
		build_->SetParent(nullptr);
		Delete(build_);
	}

	if (GetParent())
	{
		GetParent()->Disown(Ptr());
	}
	
	Delete(Style);
}

void WWidget::Setup()
{
    if (StyleClass)
    {
        Style = StyleClass->Instantiate<KWidgetStyle>();
    }
    else
    {
        Style = nullptr;
    }

    OnStyleChanged();
}

auto WWidget::Build() -> WidgetPtr
{
	return Ptr();
}

void WWidget::Init()
{
}

void WWidget::OnDisplayed()
{
}

void WWidget::OnRemoved()
{
}

void WWidget::OnFocused()
{
}

void WWidget::OnUnfocused()
{
}

void WWidget::OnActive()
{
}

void WWidget::OnInactive()
{
}

void WWidget::OnStyleChanged()
{
}

void WWidget::SetState(StateFunction const& function)
{
    if (function)
    {
        function();
    }

    MarkDirty();
}

auto WWidget::GetCanCache() const -> b8
{
    return isVisible_.GetIsValue();
}

auto WWidget::GetShouldRefresh() const -> b8
{
    return isDirty_ || !GetCanCache();
}

auto WWidget::GetIsContentVisible() const -> b8
{
    return isVisible(slotDisplaySettings_) && (GetIsVisible() || !GetPropagateVisibility());
}

void WWidget::OnWidgetDisowned(WidgetPtr const& widget) const
{
    if (onDisowned_)
    {
        onDisowned_(widget);
    }
}

auto WWidget::GetModelMatrix(glm::vec2 const& position, f32 angle, glm::vec2 const& size) const -> glm::mat4
{
    return ScaleMatrix(RotateMatrix(TranslateMatrix(glm::identity<glm::mat4>(), position), angle), size);
}

void WWidget::Display(UWidgetDisplaySettings displaySettings)
{
	CacheBuild();

	slotDisplaySettings_ = displaySettings;

	contentSize_ = GetContentSize(displaySettings.bounds);

	modelMatrix_ = GetModelMatrix(GetPosition(), 0.0f, GetSize());

	if (HasBuild())
	{
		build_->Display(displaySettings);
	}

	isDisplayed_ = true;
	OnDisplayed();
}

void WWidget::Remove()
{
	if (HasBuild())
	{
		build_->Remove();
	}
	
	isDisplayed_ = false;
	OnRemoved();
}

void WWidget::Disown(WidgetPtr const& widget)
{
    // Debug only check, doesn't change the behavior because build_ can never be equal to Ptr()
    Check(widget != Ptr(), Warning, "widget is Ptr()");

    if (Ensure(widget, Warning, "widget is null"))
    {
        if (Ensure(widget == build_, Warning, "widget is not build_"))
        {
            SetState([this, widget]() {
		        build_ = nullptr;
		        widget->SetParent(nullptr);
	        });

	        OnWidgetDisowned(widget);
        }
    }
}

auto WWidget::GetContentSize(glm::vec2 const& bounds) const -> glm::vec2
{
	return HasBuild() ? build_->GetContentSize(bounds) : bounds;
}

auto WWidget::GetDesiredSize(glm::vec2 const& bounds) const -> glm::vec2
{
    return HasBuild() ? build_->GetDesiredSize(bounds) : glm::vec2{ 0.0f, 0.0f };
}

auto WWidget::GetExpand() const -> EExpand
{
    return HasBuild() ? build_->GetExpand() : EExpand::All;
}

auto WWidget::GetFlex() const -> EFlex
{
    return HasBuild() ? build_->GetFlex() : EFlex::All;
}

auto WWidget::GetCursorStyle() const -> UOptional<ECursorStyle>
{
    return HasBuild() ? build_->GetCursorStyle() : CursorStyle;
}

auto WWidget::GetInterface() const -> UInterface*
{
	Check(parent_, Abort, "parent_ is null!");
	return parent_->GetInterface();
}

void WWidget::PopulateRenderGraph(UInterfaceRenderGraph& interfaceRenderGraph, UColor const& tint) const
{
	if (HasBuild() && build_->GetIsDisplayed() && GetIsContentVisible() && (Tint != Colors::Transparent))
	{
		build_->PopulateRenderGraph(interfaceRenderGraph, tint * Tint);
	}
}

void WWidget::PopulateFocusTree(WidgetSet& widgets, glm::vec2 const& cursorPosition) const
{
	if (GetIsPointHovering(cursorPosition))
	{
		widgets.Add(Ptr());
	}

	if (HasBuild() && GetIsContentVisible())
	{
		build_->PopulateFocusTree(widgets, cursorPosition);
	}
}

auto WWidget::OnMouseButton(EButton button, EInputState inputState, EModifier modifier) -> b8
{
	return INPUT_UNHANDLED;
}

auto WWidget::OnMouseMove(glm::vec2 const& delta, glm::vec2 const& position) -> b8
{
	return INPUT_UNHANDLED;
}

auto WWidget::OnMouseScroll(glm::vec2 const& delta) -> b8
{
	return INPUT_UNHANDLED;
}

auto WWidget::OnKeyboardKey(EKey key, EInputState inputState, EModifier modifier) -> b8
{
	return INPUT_UNHANDLED;
}

void WWidget::Refresh()
{
	if (GetShouldRefresh())
	{
	    if (isDisplayed_)
	    {
	        Remove();
	    }

		isDirty_ = false;

		if (isVisible_)
		{
			Display(slotDisplaySettings_);
		}
	}
	else if (HasBuild())
	{
		build_->Refresh();
	}
}

void WWidget::CacheBuild()
{
	if (!build_)
	{
	    Setup();
		build_ = Build();
		if (HasBuild())
		{
			build_->SetParent(Ptr());
		}
		MarkDirty();
		Init();
	}

	if (HasBuild())
	{
		build_->CacheBuild();
	}
}

void WWidget::SetFocused()
{
	isFocused_ = true;
	OnFocused();
}

void WWidget::SetUnfocused()
{
	isFocused_ = false;
	OnUnfocused();
}

void WWidget::SetActive()
{
	isActive_ = true;
	OnActive();
}

void WWidget::SetInactive()
{
	isActive_ = false;
	OnInactive();
}

auto WWidget::GetClassPath() const -> std::string
{
	if (parent_)
	{
		return std::format("{0} {1}", parent_->GetClassPath(), GetTypeName());
	}
	return GetTypeName();
}

auto WWidget::GetHasFlex(EFlex flex) const -> b8
{
	return UEnum{ GetFlex() }.HasFlag(flex);
}

auto WWidget::GetHasExpand(EExpand expand) const -> b8
{	
	return UEnum{ GetExpand() }.HasFlag(expand);
}

auto WWidget::GetIsPointHovering(glm::vec2 const& position) const -> b8
{
	return is_point_in_rect(position, GetScissor().offset, GetScissor().extent)
		&& is_point_in_rect(position, GetPosition(), GetContentSize());
}

bool WWidget::HasBuild() const
{
	return build_ && build_ != Ptr();
}

void WWidget::MarkDirty()
{
	isDirty_ = true;

	if (GetFlex() == EFlex::None)
	{
		return;
	}

	if (parent_)
	{
		parent_->MarkDirty();
	}
}

auto WWidget::TranslateMatrix(glm::mat4 const& matrix, glm::vec2 const& position) const -> glm::mat4
{
	glm::vec2 const bounds{ GetInterface()->GetBounds() };
	return glm::translate(matrix, { px_to_ndc_pos(position + GetSize() / 2.0f, bounds), 0.0f });
}

auto WWidget::RotateMatrix(glm::mat4 const& matrix, f32 angle) const -> glm::mat4
{
	return glm::rotate(matrix, angle, -WorldForwardVector);
}

auto WWidget::ScaleMatrix(glm::mat4 const& matrix, glm::vec2 const& size) const -> glm::mat4
{
	glm::vec2 const bounds{ GetInterface()->GetBounds() };
	return glm::scale(matrix, { px_to_ndc_size(size, bounds), 1.0f });
}

#include "Widget.generated.inl"
