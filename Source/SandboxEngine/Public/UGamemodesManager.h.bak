// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "UGamemodesManager.generated.h"

class AModuleSlot;
class ULoadedGameMode;
class UModuleStateExternalLuaAPI;
class UNetVarSystem;
class UObject;
class USandboxEngine;
class UWorld;

// shipping size 0x478
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UGamemodesManager : public UTickableWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0060
	UPROPERTY()
	TMap<FString, TObjectPtr<AModuleSlot>> knownSlots; // 0x0068
	UPROPERTY()
	TMap<FString, TObjectPtr<ULoadedGameMode>> gamemodesWaitingForSlots; // 0x02B0
	UPROPERTY()
	TArray<TObjectPtr<AModuleSlot>> GamemodeSlotsToInitializeImmediately; // 0x0300
	UPROPERTY()
	TMap<FString, TObjectPtr<AModuleSlot>> loadedSlots; // 0x0310
	UPROPERTY()
	TArray<TObjectPtr<ULoadedGameMode>> loadedGamemodes; // 0x0368
	UPROPERTY()
	TMap<FString, TObjectPtr<ULoadedGameMode>> loadedGamemodesMap; // 0x0378
	UPROPERTY()
	TObjectPtr<UNetVarSystem> NetVarSystem; // 0x03C8

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddSlot(AModuleSlot* gamemodeSlot); // thunk 0x14469e530
	UFUNCTION()
	static UModuleStateExternalLuaAPI* GetGamemode(UWorld* World, const FString& SlotID); // thunk 0x14469e880
	UFUNCTION(BlueprintCallable, Category="A2")
	AModuleSlot* GetModuleSlotFromID(const UObject* WorldContextObject, const FString& ID); // thunk 0x14469ec80

	virtual void BeginDestroy() override;

	bool bGamemodesInitialized = false;                          // shipping +0xB9 (until set, AddSlot only queues into GamemodeSlotsToInitializeImmediately)
	TMap<FVector, TArray<TObjectPtr<AModuleSlot>>> SlotsByLocation; // shipping +0xD0 (keyed by the slot's root location)
};
