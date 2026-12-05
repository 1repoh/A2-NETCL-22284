// @reconstructed
// NOTE: Done: RegisterGameObjectNoManager (0x1453f3780), UnregisterGameObjectNoManager (0x145404900, manager lookup part).
// NOTE: Left: RegisterGameObject (0x1453f33a0) and UnregisterGameObject (0x145404810) bodies, and the matching part of
// NOTE: UnregisterGameObjectNoManager. They all need UA2SceneGameObject's non-reflected fields (another class):
// NOTE:   +0x28 TWeakObjectPtr<AActor> Owner, +0x30 TWeakObjectPtr<UStaticMeshComponent> Mesh, +0x38 TWeakObjectPtr<UObject> Cosmetic,
// NOTE:   +0x40 UA2SceneGameObjectRenderer* Renderer, +0x48 int32 (0x143f1f3e0(Renderer->weak +0x30)), +0x4C int32 = 0, +0x50 bool = true.
// NOTE: No ctor/virtuals in the dump.
#include "UA2GameObjectSceneManagerComponent.h"
#include "AAxGameState.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

// native thunk 0x1452e43a0
// impl 0x1453f33a0
void UA2GameObjectSceneManagerComponent::RegisterGameObject(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics)
{
	if (!bEnableGameObjectScene || !A2StaticMeshComponent || !A2StaticMeshComponent->GetStaticMesh())
	{
		return;
	}
	// TODO(ida 0x1453f33a0): return if GameObjectScene already has an entry for (Owner, Mesh).
	// If bNeedsCosmetics: the cosmetic is the UA2CosmeticInterface on the mesh (if it's a UA2BatchableStaticMeshComponent) or on its owner,
	// via interface vfunc +0x10. Material = StaticMesh->GetMaterial(0), or its Parent if it's a MID.
	// Find a renderer in SceneGameObjectRenderers that matches {Mesh, Material, bHasCosmetic, bIsBatchable} (0x1453d9c80),
	// or create one with 0x1453e7470(this, Mesh, bHasCosmetic, bIsBatchable) and add it.
	// Then NewObject<UA2SceneGameObject>(), fill it (see NOTE), add it to GameObjectScene, and call
	// A2StaticMeshComponent->SetHiddenInGame(true) (0x1437ee370).
}

// native thunk 0x1452e4470
// impl 0x1453f3780
void UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics)
{
	UWorld* World = A2StaticMeshComponent->GetWorld();
	if (!World)
	{
		return;
	}
	AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
	if (GameState && GameState->GameObjectSceneManagerComponent)
	{
		GameState->GameObjectSceneManagerComponent->RegisterGameObject(A2StaticMeshComponent, bNeedsCosmetics);
	}
}

// native thunk 0x1452e4530
// impl 0x145404810
void UA2GameObjectSceneManagerComponent::UnregisterGameObject(UStaticMeshComponent* A2StaticMeshComponent)
{
	if (!A2StaticMeshComponent)
	{
		return;
	}
	// TODO(ida 0x145404810): find the first GameObjectScene entry whose Owner == A2StaticMeshComponent->GetOwner() and
	// Mesh == A2StaticMeshComponent, then GameObjectScene.RemoveAtSwap(Index) (shrinking allowed).
}

// native thunk 0x1452e45c0
// impl 0x145404900
void UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent)
{
	if (!IsValid(A2StaticMeshComponent) || !A2StaticMeshComponent->GetWorld())
	{
		return;
	}
	AAxGameState* GameState = Cast<AAxGameState>(A2StaticMeshComponent->GetWorld()->GetGameState());
	if (GameState && GameState->GameObjectSceneManagerComponent)
	{
		// Shipping inlines UnregisterGameObject here (minus the null check).
		GameState->GameObjectSceneManagerComponent->UnregisterGameObject(A2StaticMeshComponent);
	}
}
