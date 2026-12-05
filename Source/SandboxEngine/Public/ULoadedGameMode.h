// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "ULoadedGameMode.generated.h"

class AActor;
class AModuleSlot;
class ATicketManager;
class UModuleState;
class UModuleStateLuaAPI;
class UPrefabComponent;
class USandboxEngine;
class USandboxModuleFile;
class USandboxProject;
class UWorld;

// shipping size 0x338
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API ULoadedGameMode : public UObject, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UWorld> World; // 0x0060
	UPROPERTY()
	TObjectPtr<ATicketManager> SpawnedTicketManager; // 0x0068
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool IsLoaded = false; // 0x011C
	// Non-reflected (bin0 #2 for UPhysicalComponent, approved by Theo 2026-12-05; SandboxEngine #4 owns this file). Read by
	// UPhysicalComponent::HideLua 0x1453a2c20 / ShowLua 0x1453c1580 (via UPrefabComponent::Gamemode): when set they write the Luau
	// property "isVisible" instead of calling USceneComponent::SetVisibility. TODO(ida): writer and real name unknown.
	bool bUnknown_0x11D = false; // 0x011D (reconstructed layout does not reproduce shipping offsets, so no static_assert)
	UPROPERTY()
	TObjectPtr<USandboxEngine> ObjectPrefabManagerSystem; // 0x0120
	UPROPERTY()
	TObjectPtr<AActor> parentActor; // 0x0128
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TWeakObjectPtr<UModuleState> ModuleState; // 0x028C
	UPROPERTY()
	TObjectPtr<UModuleStateLuaAPI> ModuleStateLuaAPI; // 0x0298
	UPROPERTY()
	TArray<TObjectPtr<AActor>> SpawnedBalls; // 0x02A0
	UPROPERTY()
	TObjectPtr<USandboxModuleFile> ModuleFile; // 0x02B0
	UPROPERTY()
	TObjectPtr<USandboxProject> Project; // 0x02B8
	UPROPERTY()
	TArray<TObjectPtr<UPrefabComponent>> loadedPrefabs; // 0x02C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AModuleSlot> AttachedSlot; // 0x0320

	UFUNCTION(BlueprintCallable, Category="A2")
	void EnterImportanceVolume(); // thunk 0x1446acb90
	UFUNCTION(BlueprintCallable, Category="A2")
	void ExitImportanceVolume(); // thunk 0x1446acbb0
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetSlotID(); // thunk 0x1446acc90
	UFUNCTION()
	void PushNetVars(); // thunk 0x1446ad350
};
