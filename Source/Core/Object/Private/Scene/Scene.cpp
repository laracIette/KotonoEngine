#include "Scene/Scene.h"

#include "SceneObject/SceneObject.h"
#include <Serializer/Serializer.h>
#include <nlohmann/json.hpp>

UScene::UScene(UPath const& path)
	: path_{ path }
	, sceneObjects_{}
	, areSceneObjectsSpawned_{ false }
	, gameState_{ EGameState::Stopped }
	, timeScale_{ 1.0f }
	, deltaTime_{ 0.0f }
	, now_{ 0.0f }
{
	audioContext_.Init();

	Deserialize();

	SpawnSceneObjects();
}

UScene::~UScene()
{
	DeleteSceneObjects();

	audioContext_.Cleanup();
}

void UScene::Update(f32 deltaTime)
{
	if (gameState_ == EGameState::Playing)
	{
		deltaTime *= timeScale_;

		deltaTime_ = deltaTime;
		now_ += deltaTime;

		InitSceneObjects();
		UpdateSceneObjects(deltaTime);

		audioContext_.Update();
	}
}

void UScene::Add(SceneObjectPtr const& sceneObject)
{
    if (Ensure(sceneObject, Warning, "sceneObject is null"))
    {
        sceneObjects_.Add(sceneObject);
        sceneObject->scene_ = this;

        if (areSceneObjectsSpawned_)
        {
            sceneObject->Spawn();
        }

        eventSceneObjectsUpdated_.Broadcast(sceneObjects_);
    }
}

void UScene::Remove(SceneObjectPtr const& sceneObject)
{
    if (Ensure(sceneObject, Warning, "sceneObject is null"))
    {
        if (areSceneObjectsSpawned_)
        {
            sceneObject->Despawn();
        }

        sceneObjects_.Remove(sceneObject);
        sceneObject->scene_ = nullptr;

        eventSceneObjectsUpdated_.Broadcast(sceneObjects_);
    }
}

void UScene::SpawnSceneObjects()
{
	if (areSceneObjectsSpawned_)
	{
		return;
	}

	areSceneObjectsSpawned_ = true;

	for (auto const& sceneObject : sceneObjects_)
	{
	    if (Ensure(sceneObject, Warning, "sceneObject is null"))
	    {
			sceneObject->Spawn();
		}
	}
}

void UScene::DespawnSceneObjects()
{
	if (!areSceneObjectsSpawned_)
	{
		return;
	}

	areSceneObjectsSpawned_ = false;

	for (auto const& sceneObject : sceneObjects_)
	{
	    if (Ensure(sceneObject, Warning, "sceneObject is null"))
	    {
			sceneObject->Despawn();
		}
	}
}

void UScene::Serialize() const
{
	for (auto const& sceneObject : sceneObjects_)
	{
	    if (Ensure(sceneObject, Warning, "sceneObject is null"))
	    {
			sceneObject->Serialize();
		}
	}
	
	nlohmann::json json{};
	USerialize<decltype(sceneObjects_)>{}(json["sceneObjects"], sceneObjects_);

	SSerializer::Serialize(json, path_);
}

void UScene::Deserialize()
{
	nlohmann::json json{};
	SSerializer::Deserialize(json, path_);
	UDeserialize<decltype(sceneObjects_)>{}(json["sceneObjects"], sceneObjects_);
	
	for (auto const& sceneObject : sceneObjects_)
	{
	    if (Ensure(sceneObject, Warning, "sceneObject is null"))
	    {
			sceneObject->scene_ = this;
		}
	}
	
	eventSceneObjectsUpdated_.Broadcast(sceneObjects_);
}

void UScene::PopulateRenderGraph(USceneRenderGraph& sceneRenderGraph, ESceneVisibility visibility) const
{
	for (auto const& sceneObject : sceneObjects_)
	{
		if (sceneObject)
		{
			sceneObject->PopulateRenderGraph(sceneRenderGraph, visibility);
		}
	}
}

void UScene::PlayGame()
{
	TrySetState(EGameState::Playing);
}

void UScene::PauseGame()
{
    if (gameState_ == EGameState::Playing)
    {
	    TrySetState(EGameState::Paused);
    }
}

void UScene::StopGame()
{
	if (TrySetState(EGameState::Stopped))
	{
		now_ = 0.0f;
		
		DeselectAllObjects();
		DespawnSceneObjects();
		DeleteSceneObjects();
		
		Deserialize();
		SpawnSceneObjects();
	}
}

void UScene::SelectObject(SceneObjectPtr const& sceneObject)
{
    if (Ensure(sceneObject, Warning, "sceneObject is null"))
    {
        if (selectedObjects_.Contains(sceneObject))
        {
            return;
        }

        selectedObjects_.Add(sceneObject);
        eventSelectedObjectsUpdated_.Broadcast(selectedObjects_);
    }
}

void UScene::DeselectObject(SceneObjectPtr const& sceneObject)
{
    if (Ensure(sceneObject, Warning, "sceneObject is null"))
    {
        auto const it{ selectedObjects_.Find(sceneObject) };
        if (!selectedObjects_.IsValidIterator(it))
        {
            return;
        }

        selectedObjects_.Remove(it);
        eventSelectedObjectsUpdated_.Broadcast(selectedObjects_);
    }
}

void UScene::DeselectAllObjects()
{
    if (selectedObjects_.IsEmpty())
    {
        return;
    }

    selectedObjects_.Clear();
    eventSelectedObjectsUpdated_.Broadcast(selectedObjects_);
}

auto UScene::IsObjectSelected(SceneObjectPtr const& sceneObject) const -> b8
{
    return selectedObjects_.Contains(sceneObject);
}

auto UScene::GetRayIntersectSceneComponent(glm::vec3 const& start, glm::vec3 const& direction) const -> UObjectPtr<KSceneComponent>
{
	for (auto const& sceneObject : sceneObjects_)
	{
	    if (Ensure(sceneObject, Warning, "sceneObject is null"))
	    {
	        if (UObjectPtr const sceneComponent{ sceneObject->GetRayIntersectSceneComponent(start, direction) })
	        {
	            return sceneComponent;
	        }
	    }
	}
	
	return nullptr;
}

void UScene::InitSceneObjects() const
{
	for (auto const& sceneObject : sceneObjects_)
	{
	    if (Ensure(sceneObject, Warning, "sceneObject is null"))
	    {
	        if (!sceneObject->isInit_)
	        {
	            sceneObject->Init();
	            sceneObject->isInit_ = true;
	        }

	        sceneObject->InitSceneComponents();
	    }
	}
}

void UScene::UpdateSceneObjects(f32 deltaTime) const
{
	for (auto const& sceneObject : sceneObjects_)
	{	
	    if (Ensure(sceneObject, Warning, "sceneObject is null"))
	    {
	        if (sceneObject->GetCanUpdate())
	        {
	            sceneObject->Update(deltaTime);
	        }

	        sceneObject->UpdateSceneComponents(deltaTime);
	    }
	}
}

void UScene::DeleteSceneObjects()
{
	for (auto const& sceneObject : sceneObjects_)
	{
	    if (Ensure(sceneObject, Warning, "sceneObject is null"))
	    {
			sceneObject->scene_ = nullptr;
			Delete(sceneObject);
		}
	}
	sceneObjects_.Clear();
}

auto UScene::TrySetState(EGameState gameState) -> b8
{
	if (gameState_ == gameState)
	{
		return false;
	}

	gameState_ = gameState;
	return true;
}
