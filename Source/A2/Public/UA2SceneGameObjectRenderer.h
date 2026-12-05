// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UA2CharacterSceneManagerComponent.h"
#include "UA2SceneGameObjectRenderer.generated.h"

class UA2InstancedStaticMeshComponent;
class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

// shipping size 0xA8
// NOTE: (mc #60) One instanced renderer of UA2GameObjectSceneManagerComponent: created by CreateRenderer 0x1453e7470 for each
// NOTE: distinct {static mesh name, material, bHasCosmetic, bIsBatchable} (matched by the RegisterGameObject predicate 0x1453d9c80).
// NOTE: Ctor 0x1453d7da0 (ictor 0x1452e1ce0); the vtable 0x14847c538 overrides only the destructor (0x1452e27b0, members only).
// NOTE: LODStats uses the same 0x20-byte element as UA2CharacterSceneManagerComponent (same TArray::AddZeroed instantiation 0x1453dbfd0).
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2SceneGameObjectRenderer : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UA2InstancedStaticMeshComponent> ISMComponent; // 0x0028

	UA2SceneGameObjectRenderer(); // 0x1453d7da0

	// Non-reflected members (shipping offsets asserted in the .cpp).
	TWeakObjectPtr<UStaticMesh> StaticMesh;                  // +0x30 the source component's mesh
	TWeakObjectPtr<UMaterialInterface> Material;             // +0x38 StaticMesh->GetMaterial(0), or its Parent when that is a MID
	TWeakObjectPtr<UStaticMeshComponent> SourceComponent;    // +0x40 the component that created this renderer
	FBoxSphereBounds Bounds;                                 // +0x48 StaticMesh->GetBounds() (not set by the ctor)
	float BoundsRadius = 1.0f;                               // +0x80 Bounds.SphereRadius; frustum sphere radius (times the max axis scale)
	bool bHasCosmetic = false;                               // +0x84 instances get the cosmetic loadout's material params as custom data
	bool bIsBatchable = false;                               // +0x85 source is a UA2BatchableStaticMeshComponent; selects the character lighting scale
	TArray<int32> InstanceCountPerLOD;                       // +0x88 per-frame instance write cursor per LOD
	TArray<FCharacterSceneLODStats> LODStats;                // +0x98 per-LOD stats (NumTriangles/NumVertices filled at creation)
};
