// NOTE: not complete: the ULuauBehavior slot overrides are listed in URockWallQuestComponent.cpp (mc #37).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "URockWallQuestComponent.generated.h"

class UHandholdComponent;

// shipping size 0x500
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API URockWallQuestComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2RockWallDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2RockWallQuestEndDelegate, const EQuestDelegateEndReason, EndReason);
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	TArray<TObjectPtr<UHandholdComponent>> RequiredHandholds; // 0x0450
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	TArray<TObjectPtr<UHandholdComponent>> FailureHandholds; // 0x0460
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	TArray<TObjectPtr<UHandholdComponent>> DisabledHandholds; // 0x0470
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FProgressionQuestReference TargetQuest; // 0x0480
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	EA2RockWallThrusterResponseType ThrusterResponseType; // 0x0490
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnCleanupEvent; // 0x0498
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnEndInspectionEvent; // 0x04A8
	UPROPERTY(BlueprintAssignable)
	FA2RockWallQuestEndDelegate OnQuestEndEvent; // 0x04B8
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnQuestStartEvent; // 0x04C8
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnServerDataChangedEvent; // 0x04D8
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnStartInspectionEvent; // 0x04E8

	URockWallQuestComponent();
};
