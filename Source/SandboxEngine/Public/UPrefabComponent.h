// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USelectableTransform.h"
#include "NetVarRef.h"
#include "UPrefabComponent.generated.h"

struct FNetworkedObjectPrefabData;
class USandboxEngine;

class AActor;
class UA2Object;
class ULE_ComponentGenerator;
class ULoadedGameMode;
class ULuauBehavior;
class ULuauScriptComponent;
class UObjectPrefabDefinition;
class UObjectPrefabDefinitionSettings;
class UStaticMeshComponent;

// shipping size 0x460
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API UPrefabComponent : public USceneComponent, public ISelectableTransform
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE(FGenericVoidDelegate);
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	bool bShouldTickWhenVisible = false; // 0x0238
	UPROPERTY(Instanced)
	TObjectPtr<UA2Object> A2Object; // 0x0240
	UPROPERTY(EditAnywhere, Replicated, Category="A2")
	FString NetworkGUId; // 0x0248
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UObjectPrefabDefinitionSettings> Settings; // 0x0258
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> StaticMeshes; // 0x0260
	UPROPERTY(EditAnywhere, Replicated, Category="A2")
	bool isLocked = false; // 0x0271
	UPROPERTY()
	TObjectPtr<UObjectPrefabDefinition> prefabDefinition; // 0x0278
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> scriptComponent; // 0x0280
	UPROPERTY()
	TMap<FString, TObjectPtr<ULuauBehavior>> CComponentsIDTable; // 0x02F0
	UPROPERTY()
	TMap<FString, TObjectPtr<ULuauBehavior>> CComponentsNameTable; // 0x0340
	UPROPERTY()
	TObjectPtr<AActor> actor; // 0x03E8
	UPROPERTY()
	TArray<TObjectPtr<AActor>> subActors; // 0x0400
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<ULoadedGameMode> Gamemode; // 0x0440

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	int32 LODIndex = INDEX_NONE; // shipping +0x394, index into UPrefabLODSystem::LODEntries
	TArray<ULE_ComponentGenerator*> ComponentGenerators; // shipping +0x448 (non-reflected, filled by BeginComponent)
	bool bEditorScaleOverridden = false; // shipping +0x430 (set by BP_SetEditorAbsoluteScale)
	// Shipping +0x290 / +0x2A8 / +0x2C0 / +0x2D8 (non-reflected): native multicast delegates every ULuauBehavior of the prefab binds in its
	// slot 193 (0x1446dff80, AddUObject 0x141fc0530) to slots 198 / 199 / 200 / 197. Broadcast by the prefab state machine below. Names INFERRED.
	FSimpleMulticastDelegate OnPrefabEvent;      // +0x290 -> LuauSlot198_OnPrefabEvent
	FSimpleMulticastDelegate OnBindGameData;     // +0x2A8 -> LuauSlot199_BindGameData
	FSimpleMulticastDelegate OnUnbindNetVars;    // +0x2C0 -> LuauSlot200_UnbindNetVars
	FSimpleMulticastDelegate OnBindServerData;   // +0x2D8 -> LuauSlot197_BindServerData

	// ---- spawn runtime (USandboxEngine::SpawnPrefab 0x14472a980; shipping offsets in the comments) ----
	bool bComponentsSetUp = false;   // +0x270 (SetupBehaviors 0x1446e05d0 runs once)
	bool bIgnoreDataTransform = false; // +0x273 (when set, data changes do not move the actor)
	int32 PrefabState = 0;           // +0x28C 0 spawned, 1 components set up, 2 active (gamemode loaded), 3 playing
	bool bSpawned = false;           // +0x390
	FNetVarRef RootRef;              // +0x3A0 the prefab's node under the gamemode's "objects"
	FString PrefabName;              // +0x3F0 data "name"

	// 0x1446e05d0: the behaviors' Luau type binding (bridge type by component name), then the components are marked set up (state 1).
	void SetupBehaviors(USandboxEngine* Engine);
	// 0x1446e3340: the data's transform (relative to the slot) and name applied to the actor.
	void ApplyData(const FNetworkedObjectPrefabData& Data);
	// 0x1446eb6d0: the prefab node changed: re-applies the data.
	void OnPrefabDataChanged();
	// state 1 -> 2 (0x1446ef420 when the gamemode is loaded): the LOD entry is enabled (+0xCA) and the behaviors bind their net vars.
	void ActivatePrefab();
	// state 2 -> 3 (0x1446ef420 when the gamemode plays): external references bound into the scripts, then their "BeginPlay".
	void BeginPrefabPlay();
	void StartPrefabData();
	void RunPrefabScripts();
	void StopPrefabPlay();
	void ForEachBehavior(TFunctionRef<void(class ULuauBehavior*)> Function);
	// Teardown for USandboxEngine::DespawnPrefab (0x1446efa50): subscriptions dropped, sub actors and the actor destroyed.
	void DespawnPrefab();
	// 0x1446FCED0 (callers: EndPlay 0x1446d29c0, AModuleSlot::EndPlay 0x1446d28c0): the prefab stops for good (state 4). Name INFERRED.
	void ShutdownPrefab();
	// Editor transform setters (names INFERRED). The absolute ones (0x1446F8660 / 0x1446F8970) work in the attached slot's space; the relative
	// ones are this component's ISelectableTransform I-vtable slots 17 / 19 / 18 (0x1446f8bd0 / 0x1446f8cf0 / 0x1446f8e10; I-vtable
	// 0x148040bd8 at +0x230). Each sets bEditorScaleOverridden (+0x430), writes the value into the prefab data and moves the actor.
	void SetEditorAbsolutePosition(FVector Position);
	void SetEditorAbsoluteRotation(const FQuat& Rotation);
	void SetEditorRelativePosition(const FVector& Position);
	void SetEditorRelativeRotation(const FQuat& Rotation);
	void SetEditorRelativeScale(const FVector& Scale);
	// The data write-back the setters share (0x1446B5780 on RootRef): see UPrefabComponent.cpp.
	void WritePrefabTransformLeaf(const TCHAR* ChildName, FNetVarNodePtr NewLeaf);

	UPrefabComponent(const FObjectInitializer& ObjectInitializer);
	virtual void BeginDestroy() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category="A2")
	ULE_ComponentGenerator* BeginComponent(FName ComponentName); // thunk 0x1446a5700
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorAbsolutePosition(const FVector& position); // thunk 0x1446a53a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorAbsoluteRotation(const FQuat& rotator); // thunk 0x1446a5430
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorAbsoluteScale(const FVector& scale); // thunk 0x1446a54c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorRelativePosition(const FVector& position); // thunk 0x1446a5550
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorRelativeRotation(const FQuat& rotator); // thunk 0x1446a55e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorRelativeScale(const FVector& scale); // thunk 0x1446a5670
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetupComponents();
};
