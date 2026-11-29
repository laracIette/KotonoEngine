#pragma once
#include <Widget/Widget.h>

#include "Switcher.generated.h"

class WStack;

class WSwitcher final : public WWidget
{
	GENERATED()
	
public:
	WSwitcher();
	~WSwitcher() override;

protected:
	auto Build() -> WidgetPtr override;
	
public:	
	auto GetChildren() const -> WidgetSet const&;
	void SetChildren(WidgetSet const& children) const;
	void AddChild(WidgetPtr const& child) const;
	
	void SetActiveWidget(u32 activeWidget);
	
private:
	void UpdateChildrenVisibility() const;
	
private:
	UObjectPtr<WStack> stack_;
	ReadonlyProperty(u32, activeWidget_, ActiveWidget);
};