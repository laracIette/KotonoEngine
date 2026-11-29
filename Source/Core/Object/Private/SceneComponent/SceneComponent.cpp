#include "SceneComponent/SceneComponent.h"

#include "SceneObject/SceneObject.h"
#include "Macros/Log.h"
#include "math_utils/math_utils.h"

#include <glm/gtc/quaternion.hpp>
#include <stdexcept>

KSceneComponent::KSceneComponent()
	: isInit_{ false }
	, canUpdate_{ true }
    , owner_{ nullptr }
    , parent_{ nullptr }
    , visibility_{ EVisibility::Visible }
    , mobility_{ EMobility::Dynamic }
{
}

KSceneComponent::~KSceneComponent()
{
    if (owner_)
    {
        owner_->RemoveComponent(Ptr());
    }
    if (parent_)
    {
        parent_->RemoveChild(Ptr());
    }
}

void KSceneComponent::Init()
{
}

void KSceneComponent::Update(f32 deltaTime)
{
}

auto KSceneComponent::GetScene() const -> UScene*
{
    Check(GetOwner(), Abort, "Owner is null!");
    return GetOwner()->GetScene();
}

auto KSceneComponent::CanSetTransform() const -> b8
{
    return mobility_ == EMobility::Dynamic;
}

void KSceneComponent::SetCanUpdate(b8 canUpdate)
{
    canUpdate_ = canUpdate;
}

void KSceneComponent::SetVisibility(EVisibility visibility, b8 propagateToChildren)
{
    visibility_ = visibility;
    if (propagateToChildren)
    {
        for (auto const& sceneComponent : children_)
        {
            sceneComponent->SetVisibility(visibility, propagateToChildren);
        }
    }
}

void KSceneComponent::SetMobility(EMobility mobility)
{
    mobility_ = mobility;
}

auto KSceneComponent::GetAbsolutePosition() const -> glm::vec3
{
    if (parent_)
    {
        return parent_->GetAbsolutePosition() + parent_->GetAbsoluteRotation() * (parent_->GetAbsoluteScale() * GetRelativePosition());
    }
    return GetRelativePosition();
}

auto KSceneComponent::GetAbsoluteRotation() const -> glm::quat
{
    if (parent_)
    {
        return glm::normalize(parent_->GetAbsoluteRotation() * GetRelativeRotation());
    }
    return GetRelativeRotation();
}

auto KSceneComponent::GetAbsoluteScale() const -> glm::vec3
{
    if (parent_)
    {
        return parent_->GetAbsoluteScale() * GetRelativeScale();
    }
    return GetRelativeScale();
}

auto KSceneComponent::RightVector() const -> glm::vec3
{
    return GetAbsoluteRotation() * WorldRightVector;
}

auto KSceneComponent::UpVector() const -> glm::vec3
{
    return GetAbsoluteRotation() * WorldUpVector;
}

auto KSceneComponent::ForwardVector() const -> glm::vec3
{
    return GetAbsoluteRotation() * WorldForwardVector;
}

auto KSceneComponent::TranslationMatrix() const -> glm::mat4
{
    return glm::translate(glm::identity<glm::mat4>(), GetAbsolutePosition());
}

auto KSceneComponent::RotationMatrix() const -> glm::mat4
{
    return glm::mat4_cast(GetAbsoluteRotation());
}

auto KSceneComponent::ScaleMatrix() const -> glm::mat4
{
    return glm::scale(glm::identity<glm::mat4>(), GetAbsoluteScale());
}

auto KSceneComponent::ModelMatrix() const -> glm::mat4
{
    return TranslationMatrix() * RotationMatrix() * ScaleMatrix();
}

auto KSceneComponent::GetScreenPosition() const -> glm::vec3
{
    throw std::runtime_error{ "not implemented" };
}

void KSceneComponent::SetParent(UObjectPtr<KSceneComponent> const& parent, ECoordinateSpace keepTransform)
{
	if (parent == parent_)
	{
		return;
	}
	
	if (Ensure(parent != Ptr(), Warning, "can't set the parent of {0} to itself", GetName()))
	{
	    if (Ensure(CanSetTransform(), Warning, "can't set the parent of {0}, it's not transformable", GetName()))
	    {
	        if (parent_)
	        {
	            parent_->RemoveChild(Ptr());
	        }

	        switch (keepTransform)
	        {
	        case ECoordinateSpace::Relative:
	        {
	            parent_ = parent;
	            break;
	        }
	        case ECoordinateSpace::Absolute:
	        {
	            const auto position{ GetAbsolutePosition() };
	            const auto rotation{ GetAbsoluteRotation() };
	            const auto scale{ GetAbsoluteScale() };

	            parent_ = parent;

	            SetAbsolutePosition(position);
	            SetAbsoluteRotation(rotation);
	            SetAbsoluteScale(scale);

	            break;
	        }
	        }

	        if (parent_)
	        {
	            parent_->AddChild(Ptr());
	        }

	        owner_ = parent_ ? parent_->owner_ : nullptr;
	    }
	}
}

void KSceneComponent::SetRelativePosition(glm::vec3 const& relativePosition)
{
    if (Ensure(CanSetTransform(), Warning, "can't set the parent of {0}, it's not transformable", GetName()))
    {
        transform_.position = relativePosition;
    }
}

void KSceneComponent::SetRelativeRotation(glm::quat const& relativeRotation)
{
    if (Ensure(CanSetTransform(), Warning, "can't set the parent of {0}, it's not transformable", GetName()))
    {
        transform_.rotation = glm::normalize(relativeRotation);
    }
}

void KSceneComponent::SetRelativeScale(glm::vec3 const& relativeScale)
{
    if (Ensure(CanSetTransform(), Warning, "can't set the parent of {0}, it's not transformable", GetName()))
    {
        transform_.scale = relativeScale;
    }
}

void KSceneComponent::SetAbsolutePosition(glm::vec3 const& absolutePosition)
{
    if (parent_)
    {
        SetRelativePosition(absolutePosition - parent_->GetAbsolutePosition());
        return;
    }
    SetRelativePosition(absolutePosition);
}

void KSceneComponent::SetAbsoluteRotation(glm::quat const& absoluteRotation)
{
    if (parent_)
    {
        SetRelativeRotation(glm::inverse(parent_->GetAbsoluteRotation()) * absoluteRotation);
        return;
    }
    SetRelativeRotation(absoluteRotation);
}

void KSceneComponent::SetAbsoluteScale(glm::vec3 const& absoluteScale)
{
    if (parent_)
    {
        SetRelativeScale(absoluteScale / parent_->GetAbsoluteScale());
        return;
    }
    SetRelativeScale(absoluteScale);
}

void KSceneComponent::Translate(glm::vec3 const& offset)
{
    SetRelativePosition(GetRelativePosition() + offset);
}

void KSceneComponent::Rotate(glm::quat const& rotation)
{
    SetRelativeRotation(rotation * GetRelativeRotation());
}

void KSceneComponent::Scale(glm::vec3 const& scale)
{
    SetRelativeScale(GetRelativeScale() * scale);
}

auto KSceneComponent::GetDirection(UObjectPtr<KSceneComponent const> const& target) const -> glm::vec3
{
    return target->GetAbsolutePosition() - GetAbsolutePosition();
}

auto KSceneComponent::GetDistance(UObjectPtr<KSceneComponent const> const& other) const -> f32
{
    return glm::distance(GetAbsolutePosition(), other->GetAbsolutePosition());
}

void KSceneComponent::Deserialize()
{
	Base::Deserialize();

    for (auto const& sceneComponent : children_)
    {
        if (sceneComponent)
        {
            sceneComponent->parent_ = Ptr();
        }
    }
}

void KSceneComponent::Spawn()
{
}

void KSceneComponent::Despawn()
{
}

void KSceneComponent::PopulateRenderGraph(USceneRenderGraph& sceneRenderGraph, ESceneVisibility visibility) const
{
}

auto KSceneComponent::GetRayIntersects(glm::vec3 const& start, glm::vec3 const& direction) const -> b8
{
	return false;
}

void KSceneComponent::AddChild(UObjectPtr<KSceneComponent> const& component)
{
    if (Ensure(component, Warning, "can't add a null scene component"))
    {
        children_.Add(component);
    }
}

void KSceneComponent::RemoveChild(UObjectPtr<KSceneComponent> const& component)
{
    if (Ensure(component, Warning, "can't remove a null scene component"))
    {
        children_.Remove(component);
    }
}

#include "SceneComponent.generated.inl"
