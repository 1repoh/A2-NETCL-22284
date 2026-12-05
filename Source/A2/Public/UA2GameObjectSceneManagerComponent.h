// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2GameObjectSceneManagerComponent.generated.h"

class AActor;
class UA2SceneGameObject;
class UA2SceneGameObjectRenderer;
class UStaticMeshComponent;

// shipping size 0xF0
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2GameObjectSceneManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UA2SceneGameObject>> GameObjectScene; // 0x00A8
	UPROPERTY()
	TArray<TObjectPtr<UA2SceneGameObjectRenderer>> SceneGameObjectRenderers; // 0x00B8
	UPROPERTY()
	TObjectPtr<AActor> ActorForRendering; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector ActorForRenderingLocation; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableGameObjectScene = false; // 0x00E8

	UFUNCTION(BlueprintCallable, Category="A2")
	void RegisterGameObject(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics); // thunk 0x1452e43a0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void RegisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics); // thunk 0x1452e4470
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnregisterGameObject(UStaticMeshComponent* A2StaticMeshComponent); // thunk 0x1452e4530
	UFUNCTION(BlueprintCallable, Category="A2")
	static void UnregisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent); // thunk 0x1452e45c0

	UA2GameObjectSceneManagerComponent(); // 0x1453d7880 (ictor 0x1452e1c10)

	// vtable 0x14847c7f0 (149 slots, same length as UActorComponent): only these three slots and the destructor (0x1452e25e0, members only) differ.
	virtual void BeginPlay() override;                                                                                        // slot 118: 0x1446cc040 (ICF'd Super-only thunk)
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;                                                  // slot 119: 0x1453e8320
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121: 0x1453fbad0

protected:
	// Non-virtual helpers (names inferred).
	/** 0x1453ed770: finds the 'CharacterLightingLocation' tagged actor or spawns one at ActorForRenderingLocation. */
	void EnsureActorForRendering();
	/** 0x1453e7470: new ISM component on ActorForRendering + its renderer object; nullptr if the mesh has no LODs. */
	UA2SceneGameObjectRenderer* CreateRenderer(UStaticMeshComponent* A2StaticMeshComponent, bool bHasCosmetic, bool bIsBatchable);
	/** 0x1453e15e0: pushes each renderer's visible counts per LOD to its ISM component and resets the write cursors. */
	void UpdateRendererInstanceCounts();
};
