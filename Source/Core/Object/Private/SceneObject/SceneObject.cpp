#include "SceneObject/SceneObject.h"

#include "Macros/Log.h"
#include "Scene/Scene.h"
#include "SceneComponent/SceneComponent.h"

KSceneObject::KSceneObject()
	: isInit_{ false }
	, scene_{ nullptr }
	, canUpdate_{ false }
	, dummy_{ 0 }
{
}

KSceneObject::~KSceneObject()
{
	if (GetScene())
	{
		GetScene()->Remove(Ptr());
	}
	
	for (auto const& sceneComponent : sceneComponents_)
	{
	    if (Ensure(sceneComponent, Throw, "sceneComponent is null"))
	    {
			sceneComponent->owner_ = nullptr;
			Delete(sceneComponent);
		}
	}

	SetParent(nullptr, ECoordinateSpace::Relative);
}

void KSceneObject::Init()
{
}

void KSceneObject::Update(f32 deltaTime)
{
}

auto KSceneObject::GetRootComponent() const -> UObjectPtr<KSceneComponent>
{
	return sceneComponents_.IsEmpty() ? nullptr : sceneComponents_.First();
}

void KSceneObject::SetParent(UObjectPtr<KSceneObject> const& parent, ECoordinateSpace keepTransform)
{
	if (parent == parent_)
	{
		return;
	}

	if (Ensure(parent != Ptr(), Warning, "can't set the parent of {0} to itself", GetName()))
	{
	    if (parent_)
	    {
	        parent_->children_.Remove(Ptr());
	    }

	    parent_ = parent;

	    if (parent_)
	    {
	        parent_->children_.Add(Ptr());
	    }

	    if (UObjectPtr const rootComponent{ GetRootComponent() })
	    {
	        rootComponent->SetParent(parent_ ? parent_->GetRootComponent() : nullptr, keepTransform);
	    }
	}
}

void KSceneObject::AddComponent(UObjectPtr<KSceneComponent> const& component)
{
	if (Ensure(component, Warning, "can't add a null scene component"))
	{
	    if (UObjectPtr const rootComponent{ GetRootComponent() })
	    {
	        component->SetParent(rootComponent, ECoordinateSpace::Relative);
	    }
	    else // component becomes root
	    {
	        component->owner_ = Ptr();
	    }
	    sceneComponents_.Add(component);

	    for (auto const& child : component->children_)
	    {
	        if (Ensure(child, Error, "child is null"))
	        {
	            child->owner_ = Ptr();
	        }
	    }
	}
}

void KSceneObject::RemoveComponent(UObjectPtr<KSceneComponent> const& component)
{
	if (Ensure(component, Warning, "can't remove a null scene component"))
	{
	    sceneComponents_.Remove(component);

	    for (auto const& sceneComponent : sceneComponents_)
	    {
	        if (sceneComponent->GetParent() == component)
	        {
	            sceneComponent->SetParent(component->GetParent(), ECoordinateSpace::Relative);
	        }
	    }
	}
}

void KSceneObject::Deserialize()
{
	Base::Deserialize();

	for (auto const& sceneComponent : sceneComponents_)
	{
	    if (Ensure(sceneComponent, Throw, "sceneComponent is null"))
	    {
			sceneComponent->owner_ = Ptr();
		}
	}

	for (auto const& sceneObject : children_)
	{
	    if (Ensure(sceneObject, Throw, "sceneObject is null"))
	    {
			sceneObject->parent_ = Ptr();
		}
	}
}

void KSceneObject::Spawn()
{
	for (auto const& sceneComponent : sceneComponents_)
	{
	    if (Ensure(sceneComponent, Throw, "sceneComponent is null"))
	    {
			sceneComponent->Spawn();
		}
	}
}

void KSceneObject::Despawn()
{
	for (auto const& sceneComponent : sceneComponents_)
	{
	    if (Ensure(sceneComponent, Throw, "sceneComponent is null"))
	    {
			sceneComponent->Despawn();
		}
	}
}

void KSceneObject::PopulateRenderGraph(USceneRenderGraph& sceneRenderGraph, ESceneVisibility visibility) const
{
	for (auto const& sceneComponent : sceneComponents_)
	{
	    if (Ensure(sceneComponent, Throw, "sceneComponent is null"))
	    {
			sceneComponent->PopulateRenderGraph(sceneRenderGraph, visibility);
		}
	}
}

auto KSceneObject::GetRayIntersectSceneComponent(glm::vec3 const& start, glm::vec3 const& direction) const -> UObjectPtr<KSceneComponent>
{
	for (auto const& sceneComponent : sceneComponents_)
	{
		if (Ensure(sceneComponent, Throw, "sceneComponent is null"))
		{
		    if (sceneComponent->GetRayIntersects(start, direction))
		    {
		        return sceneComponent;
		    }
		}
	}
	
	return nullptr;
}

void KSceneObject::InitSceneComponents()
{
	for (auto const& sceneComponent : sceneComponents_)
	{
	    if (Ensure(sceneComponent, Throw, "sceneComponent is null"))
	    {
	        if (!sceneComponent->isInit_)
	        {
	            sceneComponent->Init();
	            sceneComponent->isInit_ = true;
	        }
	    }
	}
}

void KSceneObject::UpdateSceneComponents(f32 deltaTime)
{
	for (auto const& sceneComponent : sceneComponents_)
	{
	    if (Ensure(sceneComponent, Throw, "sceneComponent is null"))
	    {
	        if (sceneComponent->GetCanUpdate())
	        {
	            sceneComponent->Update(deltaTime);
	        }
	    }
	}
}

#include "SceneObject.generated.inl"
