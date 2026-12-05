// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "URedCoinTimedQuestComponent.generated.h"

class AA2RedCoinActor;
class AVRPawn;

// shipping size 0x5A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API URedCoinTimedQuestComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	float DoubleTickSoundDuration = 0.f; // 0x0450
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	float Duration = 0.f; // 0x0454
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FProgressionQuestReference TargetQuest; // 0x0458
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	EA2RedCoinThrusterResponseType ThrusterResponseType; // 0x0468
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AA2RedCoinActor> RedcoinBlueprint; // 0x0470
	UPROPERTY()
	TArray<TObjectPtr<AA2RedCoinActor>> SpawnedCoins; // 0x0478
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TMap<FName, FCoinType> CoinTypes; // 0x0548

	UFUNCTION()
	void OnBeforeEnterCoinEditMode(); // thunk 0x1452e3e80
	UFUNCTION()
	void OnEnterCoinEditMode(); // thunk 0x1452e3e80
	UFUNCTION()
	void OnExitCoinEditMode(); // thunk 0x1452e3e80
	UFUNCTION()
	void OnThrustersStateChanged(const AVRPawn* Pawn, const bool IsOn); // thunk 0x145339db0
};
