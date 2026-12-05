// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "USandboxEngine.generated.h"

class UGamemodesManager;
class ULoadedGameMode;
class UObjectPrefabCollection;
class UObjectPrefabDefinition;
class UPrefabComponent;
class UPrefabFolder;
class UPrefabLODSystem;
class USandboxProjectManager;
class UWorld;

// shipping size 0x368
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxEngine : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UGamemodesManager> GamemodesManager; // 0x00C8
	UPROPERTY()
	TObjectPtr<USandboxProjectManager> SandboxProjectManager; // 0x00D0
	UPROPERTY()
	TObjectPtr<UPrefabLODSystem> LODSystem; // 0x00D8
	UPROPERTY()
	TObjectPtr<UPrefabFolder> RootFolder; // 0x00E0
	UPROPERTY()
	TArray<TObjectPtr<UObjectPrefabCollection>> prefabCollections; // 0x00E8
	UPROPERTY()
	TArray<TObjectPtr<UObjectPrefabDefinition>> RawPrefabs; // 0x00F8
	UPROPERTY()
	TMap<FName, TObjectPtr<UObjectPrefabDefinition>> prefabTypes; // 0x0108
	UPROPERTY(EditAnywhere, Category="A2")
	FString levelDefinitionFileName; // 0x0158
	UPROPERTY()
	TArray<TObjectPtr<ULoadedGameMode>> loadedGamemodes; // 0x0180
	UPROPERTY()
	TMap<FString, TObjectPtr<UPrefabComponent>> objectMap; // 0x02A0
	UPROPERTY()
	TObjectPtr<UWorld> world; // 0x02F8
	UPROPERTY()
	bool isAuthority = false; // 0x0300

	UFUNCTION()
	virtual void BeginPlay(); // thunk 0x143730060 (exec thunk calls vtable slot 95, impl 0x14471a620)

	USandboxEngine();

	// USubsystem / UWorldSubsystem
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void BeginDestroy() override;

	FDelegateHandle NetVarsReadyHandle; // shipping +0x240 (handle returned by the UNetVarsManager delegate registration in OnWorldBeginPlay)
	FTimerHandle RecompileTimerHandle; // shipping +0xC0
	bool bEngineStarted = false; // shipping +0x302
	bool bLocalSpectatorMode = false; // shipping +0x305; name reconstructed. Zeroed by the ctor 0x144717f80, set true by AVRPlayerController::EnableSpectatorMode (0x14550f77c), read at 0x1446cbf28 (with UGamemodesManager), 0x145142abd and 0x145145018.
};
