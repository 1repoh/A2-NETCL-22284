// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USelectableTransform.h"
#include "UPrefabComponent.generated.h"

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
