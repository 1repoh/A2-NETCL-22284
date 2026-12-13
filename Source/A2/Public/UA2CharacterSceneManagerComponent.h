// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UObject/SoftObjectPtr.h"
#include "UA2CharacterSceneManagerComponent.generated.h"

class AActor;
class UA2AnimationSubsystem;
class UA2InstancedSkinningMeshComponent;
class UObject;
class USkeletalMesh;

// Non-reflected native types (bin1 #6, from TickComponent 0x1453fa2b0 and its helpers).

// shipping size 0x20: per-LOD statistics of a render bucket; TickComponent also keeps one array of these as frame totals.
struct FCharacterSceneLODStats
{
	int32 NumInstances;          // +0x00
	int32 Unknown04;             // +0x04 (cleared together with +0x00 as one qword by the reset 0x1453f4120; no other use seen)
	int32 NumTriangles;          // +0x08 triangles of one instance at this LOD (read only by TickComponent)
	int32 NumVertices;           // +0x0C vertices of one instance at this LOD (read only by TickComponent)
	int32 BudgetedTriangles;     // +0x10 visible triangles; the budget reduction moves these between LODs
	int32 BudgetedVertices;      // +0x14
	int32 DesiredTriangles;      // +0x18 visible triangles before the budget reduction (summed for the budget test)
	int32 DesiredVertices;       // +0x1C
};

// shipping size >= 0x70 (allocation site not identified): one instanced-skinning render bucket. RenderBuckets (+0xB8) holds
// pointers to these and every character entry points at the bucket it renders into (+0x28).
struct FCharacterSceneRenderBucket
{
	UA2InstancedSkinningMeshComponent* Component;       // +0x00 renderer (MID +0x558, material infos +0x560, instance data +0x5B0)
	USkeletalMesh* Mesh;                                // +0x08 (mc helper #46) the mesh the bucket renders; matched by name in RegisterCharacter 0x1453da880
	FBoxSphereBounds Bounds;                            // +0x10..+0x47 Mesh->GetBounds() (vtable +0x3E8) at bucket creation 0x1453e70f0
	float BoundsRadius = 1.0f;                          // +0x48 (float)Bounds.SphereRadius; frustum sphere radius / GetMinDesiredSkeletalMeshLODLevel radius
	TArray<int32> InstanceCountPerLOD;                  // +0x50 per-frame instance write cursor per LOD
	TArray<FCharacterSceneLODStats> LODStats;           // +0x60
};

// shipping size 0x58: one registered character (element of the +0xA8 array; destroyed with the array via 0x1452dc250).
struct FCharacterSceneEntry
{
	TSoftObjectPtr<AActor> Actor;                       // +0x00 (0x28; resolved with TSoftObjectPtr<AActor>::Get 0x1433196a0)
	FCharacterSceneRenderBucket* Bucket;                // +0x28
	float MaxDrawDistanceSquared;                       // +0x30 entries farther than this are not visible
	int32 NumLODs;                                      // +0x34 render data LOD count, refreshed every tick
	int32 DesiredLOD;                                   // +0x38
	int32 VisibleLOD;                                   // +0x3C -1 when not visible this frame
	TArray<float> LODDistanceSquaredThresholds;         // +0x40 LOD i is used from DistSq >= Thresholds[i]
	uint8 bAlwaysVisible : 1;                           // +0x50 bit0 skip the frustum test
	uint8 bVisibleThisFrame : 1;                        // +0x50 bit1
};

// shipping size 0x108
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2CharacterSceneManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<AActor> ActorForRendering; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector ActorForRenderingLocation; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TriangleRenderBudget = 0; // 0x00E8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float CharacterLightingScale = 0.f; // 0x00EC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableCharacterScene = false; // 0x00F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bAllowLODReductionToNonSkinned = false; // 0x00F1
	UPROPERTY()
	TObjectPtr<UA2AnimationSubsystem> AnimSys; // 0x00F8

	UFUNCTION(BlueprintCallable, Category="A2")
	static void EnableCharacterLODsNoManager(const UObject* Context, bool bNewEnable); // thunk 0x1452dea00

	UA2CharacterSceneManagerComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Non-reflected members (shipping offsets)
	TArray<FCharacterSceneEntry> CharacterEntries; // shipping +0xA8
	TArray<FCharacterSceneRenderBucket*> RenderBuckets; // shipping +0xB8, Reserve(3) in the ctor, emptied in EndPlay
	bool bUnknown100 = false; // shipping +0x100

	// (mc helper #46) Native registration API (non-reflected; names INFERRED, siblings of UA2GameObjectSceneManagerComponent's *NoManager).
	// 0x1453f3260 (caller APlayerRenderer chassis apply 0x1454142b0): World -> AAxGameState -> CharacterSceneManagerComponent->RegisterCharacter.
	static void RegisterCharacterNoManager(AActor* Actor, const TArray<float>& LODDistances);
	// 0x145404200 (callers APlayerRenderer::EndPlay 0x145421cb0 and 0x1454142b0): removes Actor's entry (RemoveAtSwap).
	static void UnregisterCharacterNoManager(AActor* Actor);
	// 0x1453f2ee0: adds an entry for an APlayerRenderer with a USkeletalMesh (bucket by mesh name, created when missing).
	void RegisterCharacter(AActor* Actor, const TArray<float>& LODDistances);

private:
	// 0x1453e1450 (only caller: TickComponent; name inferred): pushes each bucket's per-LOD instance counts to its renderer.
	void UpdateBucketInstanceCounts();
	// 0x1453e70f0 (only caller RegisterCharacter; name INFERRED): creates the UA2InstancedSkinningMeshComponent bucket for Renderer's mesh.
	FCharacterSceneRenderBucket* CreateRenderBucket(AActor* Renderer);
	// 0x1453ed3f0 (name inferred; twin of UA2GameObjectSceneManagerComponent::EnsureActorForRendering 0x1453ed770): finds the
	// 'CharacterLightingLocation' tagged actor or spawns one at ActorForRenderingLocation with an "A2 Character Scene Component - Root".
	void EnsureActorForRendering();
};
