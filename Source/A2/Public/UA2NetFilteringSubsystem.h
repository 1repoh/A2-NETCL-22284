// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2NetFilteringSubsystem.generated.h"


// shipping size 0x88
class AVRPawn;

UCLASS(Blueprintable, BlueprintType)
class A2_API UA2NetFilteringSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// 0x145449020: per player pawn, Iris connection filter of the pawn: when bNetFilteringEnabled, the connections of every other player whose
	// arena slot (AVRPawn::GameModeSlot->SlotID) differs are disallowed; otherwise the filter is cleared. Name INFERRED.
	void RefreshFilters();
	// 0x145436d70: AVRPawn::OnAnyPlayerEnteredArena / OnAnyPlayerLeftArena handler: RefreshFilters() while filtering is enabled.
	void HandleArenaSlotChanged(AVRPawn* Pawn, const FString& SlotID);
	// 0x145436390: the NetVars system was created: bind HandleNetVarSystemReady to its ready delegate (+0x48).
	void HandleNetVarSystemCreated();
	// 0x1454363d0: config.networkingSettings.enableNetFiltering read and subscribed.
	void HandleNetVarSystemReady();

	bool bNetFilteringEnabled = true; // +0x30 (non-reflected; config enableNetFiltering; ctor 0x1452ec520 stores 1)
};
