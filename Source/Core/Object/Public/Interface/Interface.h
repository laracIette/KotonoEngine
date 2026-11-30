#pragma once

#include "Ptr/ObjectPtr.h"
#include "Containers/List.h"
#include "Containers/Set.h"
#include "Containers/Span.h"
#include "Macros/Properties.h"

#include <glm/ext/vector_uint2.hpp>
#include <glm/fwd.hpp>
#include <string>

enum class EButton : u8;
enum class ECursorStyle : u8;
enum class EKey : u8;
enum class EInputState : u8;
enum class EModifier : u8;
struct UInterfaceRenderGraph;
struct USceneRenderGraph;
class WInterfaceRoot;
class WWidget;

class UInterface final
{
public:
	struct PendingWindow
	{
		glm::uvec2 windowExtent;
		UObjectPtr<WWidget> widget;
		std::string name;
	};

public:
	UInterface();
	
	void Cleanup() const;

	void PopulateInterfaceRenderGraph(UInterfaceRenderGraph& interfaceRenderGraph) const;

	void Update(f32 deltaTime, glm::vec2 const& cursorPosition);

	void BeginDraw(glm::uvec2 const& bounds);
	void EndDraw() const;

	void OnMouseButton(EButton button, EInputState inputState, EModifier modifier);
	void OnMouseMove(glm::vec2 const& delta, glm::vec2 const& position) const;
	void OnMouseScroll(glm::vec2 const& delta);

	void OnKeyboardKey(EKey key, EInputState inputState, EModifier modifier) const;
	
	void OpenWidgetInWindow(glm::uvec2 const& windowExtent, UObjectPtr<WWidget> const& widget, std::string_view name);
	void ClearPendingWindows();

    auto GetCursorStyle() const -> ECursorStyle;

	Getter(USpan<PendingWindow const>, pendingWindows_, PendingWindows);

private:
	void UpdateFocusedWidgets(glm::vec2 const& cursorPosition);
	void UpdateActiveWidgets();

private:
	WritableProperty(UObjectPtr<WInterfaceRoot>, widget_, Widget);
	ReadonlyProperty(glm::uvec2, bounds_, Bounds);

	ReadonlyProperty(f32, deltaTime_, DeltaTime);
	ReadonlyProperty(f32, now_, Now);

	/// Widgets currently hovered by the mouse cursor
	USet<UObjectPtr<WWidget>> focusedWidgets_;
	USet<UObjectPtr<WWidget>> activeWidgets_;

	UList<PendingWindow> pendingWindows_;
};