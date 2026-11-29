#include "SceneWidget/SceneWidget.h"

WSceneWidget::WSceneWidget()
	: scene_{ nullptr }
{
}

void WSceneWidget::Init()
{
    Base::Init();

    Check(scene_, Throw, "scene_ is null");
}

#include "SceneWidget.generated.inl"
