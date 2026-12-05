// NOTE: hand-edited (mc #60); see UA2SceneGameObject.cpp for what is left.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UA2SceneGameObject.generated.h"

class AActor;
class UA2CosmeticLoadout;
class UA2BatchableStaticMeshComponent;
class UA2SceneGameObjectRenderer;
class UStaticMeshComponent;

// 0x1453db840: UA2BatchableStaticMeshComponent member (undeclared there) returning its batch matrix; defined in UA2SceneGameObject.cpp.
FMatrix A2GetBatchableStaticMeshMatrix(UA2BatchableStaticMeshComponent* Component);

// shipping size 0x58
// NOTE: (mc #60) One registered static mesh of UA2GameObjectSceneManagerComponent (filled by RegisterGameObject 0x1453f33a0).
// NOTE: Ctor 0x1453d7d40 (ictor 0x1452e1cd0); the vtable is shared (no own virtuals, destructor 0x141771400 is the ICF'd default).
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2SceneGameObject : public UObject
{
	GENERATED_BODY()

public:
	UA2SceneGameObject(); // 0x1453d7d40

	// 0x1453eacd0: the instance's world matrix (batchable mesh: its batch matrix 0x1453db840; else ComponentToWorld with scale).
	FMatrix44f GetInstanceTransform() const;

	// Non-reflected members (shipping offsets asserted in the .cpp).
	TWeakObjectPtr<AActor> Owner;                          // +0x28 Mesh->GetOwner() at registration
	TWeakObjectPtr<UStaticMeshComponent> Mesh;            // +0x30 the registered (hidden) component
	TWeakObjectPtr<UA2CosmeticLoadout> CosmeticLoadout;   // +0x38 IA2CosmeticInterface::GetCosmeticLoadout() (bNeedsCosmetics only)
	UA2SceneGameObjectRenderer* Renderer = nullptr;       // +0x40
	int32 NumLODs = 0;                                    // +0x48 Renderer->StaticMesh->GetNumLODs() at registration (no reader seen)
	int32 Unknown4C = 0;                                  // +0x4C set to 0 at registration (no reader seen)
	bool bVisibleThisFrame = false;                       // +0x50 true at registration; recomputed every TickComponent
};
