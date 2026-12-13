// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "Engine/TimerHandle.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "USandboxStatsStore.generated.h"


// shipping size 0x120
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API USandboxStatsStore : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FStatEventDelegate, int32, Value);

	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetStatTotal(const FString& EventName); // thunk 0x1446956f0
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetStatTotalTimespan(const FString& EventName, const FTimespan& Timespan); // thunk 0x144695870
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnEvent(int32 PlayerID, const FString& String, int32 I); // thunk 0x144695a60
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeStatInstant(const FString& EventName, FStatEventDelegate Event); // thunk 0x144696cb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeStatTotal(const FString& EventName, FStatEventDelegate Event); // thunk 0x144696e50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeStatTotalTimespan(const FString& EventName, FStatEventDelegate Event, const FTimespan& Timespan); // thunk 0x144696ff0

	virtual void OnWorldBeginPlay(UWorld& InWorld) override; // slot 91 0x14468d1b0
	virtual void Deinitialize() override;                    // slot 89 0x144689870

	// Non-reflected natives (helper #4, 2026-12-05).
	struct FStatSubscriptions // 0x30-byte map value (FindOrAdd 0x1446848d0)
	{
		TArray<FStatEventDelegate> Instant;                           // +0x00
		TArray<FStatEventDelegate> Total;                             // +0x10
		TArray<TPair<FTimespan, FStatEventDelegate>> Timespan;        // +0x20
	};
	struct FStatTotal // 0x18 (RebuildSortedTotals 0x144688970: stride 0x18; EventID +0x00, Total +0x10)
	{
		FString EventID;
		int32 Total = 0;
	};

	void RecordEvent(const FString& EventID, int32 Count);   // 0x14468b500
	/** 0x14468b470 (caller AVRPawn::SetQuestCompletedFromLocalClient 0x1454e3740): parses QuestID as an FGuid and, on success, sends
	 *  Server_SetProgress(Guid, 0xFF) through the world's UClientProgression PlayerQuestComponent (+0x3F0). */
	void SetQuestCompleted(const FString& QuestID);
	void NotifySubscribers(FString EventID, int32 Count);    // 0x14468b6a0
	void RebuildSortedTotals();                              // 0x144688970
	FSandboxStatsStorage LoadStats() const;                  // 0x14468b2c0
	void SaveStats();                                        // 0x14468fdd0 (also the 10 s looping timer callback)
	FSandboxStatsStorage BuildStorage() const;               // 0x14468a5b0

	// Layout (nfix #1): UWorldSubsystem 0x30 + IImGuiDebuggable base +0x30..+0x4F (its +0x08 FImGuiDebuggableRegistration and +0x18
	// path conversion are built by the inlined interface ctor in ctor 0x144685160; see UImGuiDebuggable.h).
	FTimerHandle SaveTimerHandle;                            // shipping +0x50
	TMap<FString, FStatSubscriptions> Subscriptions;         // shipping +0x58
	TArray<FStatEvent> Events;                               // shipping +0xA8
	TMap<FString, int32> Totals;                             // shipping +0xB8
	bool bKeepSortedTotals = false;                          // shipping +0x108 (writer not identified)
	TArray<FStatTotal> SortedTotals;                         // shipping +0x110
};
