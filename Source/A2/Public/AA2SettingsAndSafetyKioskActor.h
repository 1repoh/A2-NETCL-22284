// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2KioskActor.h"
#include "AA2SettingsAndSafetyKioskActor.generated.h"

class UStaticMeshComponent;
class UWidgetComponent;

// shipping size 0x340
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2SettingsAndSafetyKioskActor : public AA2KioskActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> KeyboardWidgetComponent; // 0x02C8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x02D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TMap<FName, EA2SettingsAndSafetyPlayerSortType> NameToPlayerSortTypes; // 0x02E8

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnSettingsAndSafetyUpdated(const FA2SettingsAndSafety& NewSettingsAndSafety);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerSortingType(const EA2SettingsAndSafetyPlayerSortType Type); // thunk 0x1453002c0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdateCredits(const FString& Names);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdatePlayerEntries(const TArray<FA2SettingsAndSafetyPlayerEntry>& Entries);

	AA2SettingsAndSafetyKioskActor();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void OnPlayerStartedInteracting() override;

private:
	/** 0x145404cb0: rebuilds the player entries (body TODO). */
	void RefreshPlayerEntries();

	FDelegateHandle SettingsDelegateHandleA; // shipping +0x2D8
	FDelegateHandle SettingsDelegateHandleB; // shipping +0x2E0
	EA2SettingsAndSafetyPlayerSortType PlayerSortType = EA2SettingsAndSafetyPlayerSortType::Alphabetic; // shipping +0x338
};
