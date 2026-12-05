// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Misc/Optional.h"
#include "A2Types.h"
#include "AA2KioskActor.h"
#include "Engine/HitResult.h"
#include "Engine/TimerHandle.h"
#include "AA2StationBrowser.generated.h"

class AActor;
class UPrimitiveComponent;

// shipping size 0x348
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2StationBrowser : public AA2KioskActor
{
	GENERATED_BODY()

public:
	// shipping ctor 0x14540ae10 (ictor 0x1452fbe90); default ctor, calls AA2KioskActor() 0x1453d42f0
	AA2StationBrowser();

	UPROPERTY()
	FTimerHandle SearchTimerHandle; // 0x02D0
	UPROPERTY(EditAnywhere, Category="A2")
	float RefreshTiming = 0.f; // 0x0344

	UFUNCTION()
	void GetSearchResults(); // thunk 0x1452ff7c0
	UFUNCTION(BlueprintCallable, Category="A2")
	TArray<FName> GetSortedStationNames(const TMap<FName, FA2SessionSearchResult>& ButtonNameToSessionMap, EA2StationSortingMode SortingMode); // thunk 0x1452ff7e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void HandleButtonPressed(const FString& ButtonVal); // thunk 0x1452ffa10
	UFUNCTION(BlueprintCallable, Category="A2")
	FString MakeCleanStationName(const FString& StationName); // thunk 0x1452ffab0
	UFUNCTION()
	void OnApproachBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1452ffba0
	UFUNCTION()
	void OnApproachBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1452ffe00
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnClientNetCLUpdated(int32 NetworkCL, int32 LocalNetworkVersion);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void RemoveAllStationButtons();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetSearchText(const FString& Message);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdateStationButtons(const TArray<FA2SessionSearchResult>& SearchResults);

	virtual void BeginPlay() override;                                       // 0x1454168e0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x145421bd0
	virtual void OnPlayerStoppedInteracting() override;                      // slot 227, 0x1453ed360
	virtual void OnPlayerStartedInteracting() override;                      // slot 228, 0x1453f7cb0

	// Non-reflected state (shipping offsets; names from usage)
	TOptional<int32> ChangelistFilter;                     // shipping +0x2C8 (set -> FindSessionsInCL(value), else FindSessions())
	TMap<FString, FA2SessionSearchResult> SessionsMap;     // shipping +0x2F0 (button value -> session; pair stride 0x78)
	bool bSearchEnabled = false;                           // shipping +0x340
	bool bSearchInProgress = false;                        // shipping +0x341
};
