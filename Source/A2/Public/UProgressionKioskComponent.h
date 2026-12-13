// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "UProgressionKioskComponent.generated.h"


// shipping size 0x490
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UProgressionKioskComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<FProgressionQuestReference> TargetQuests; // 0x0450
	UPROPERTY()
	FString Header; // 0x0460
	UPROPERTY()
	FString PreviousHeader; // 0x0470
	UPROPERTY()
	FString RewardHeader; // 0x0480

	UProgressionKioskComponent(); // 0x145455d20

	virtual void LuauSlot196_OnServerDataChanged() override; // slot 196, 0x1454718d0
};
