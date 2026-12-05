// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2TimedQuestActor.h"
#include "AA2RedCoinTimedQuestActor.generated.h"

class AA2ProgressionButtonActor;
class AA2RedCoinActor;
class AVRPawn;
class UA2SoundComponent;
class UAkAudioEvent;
class UAkRtpc;

// shipping size 0x4E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2RedCoinTimedQuestActor : public AA2TimedQuestActor
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FA2OnRedCoinTimedQuestEndedLocally, AA2RedCoinTimedQuestActor*, RedCoinTimedQuestActor, const bool, bCompleteNotFail, const AVRPawn*, Pawn);
	// Non-reflected (bin1 #2 request, Theo-approved). Bound by AA2RedCoinTimedQuestManagerActor::BeginPlay (0x14545b161).
	FA2OnRedCoinTimedQuestEndedLocally OnRedCoinTimedQuestEndedLocally; // shipping +0x330
	UPROPERTY(EditInstanceOnly, Category="A2")
	float DoubleTickSoundDuration = 0.f; // 0x0340
	UPROPERTY(EditInstanceOnly, Category="A2")
	float Duration = 0.f; // 0x0344
	UPROPERTY(Transient)
	TArray<TObjectPtr<AA2RedCoinActor>> ActiveRedCoins; // 0x0348
	UPROPERTY(Transient)
	TObjectPtr<AA2ProgressionButtonActor> Button; // 0x0360
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> CollectedRtpc; // 0x0368
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> CollectedSound; // 0x0370
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsMeshProperties CollectedMeshEffectProperties; // 0x0380
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> CompleteSound; // 0x0410
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsMeshProperties CompleteMeshEffectProperties; // 0x0420
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> FailSound; // 0x04B0
	UPROPERTY(EditInstanceOnly, Category="A2")
	TArray<TObjectPtr<AA2RedCoinActor>> RedCoins; // 0x04B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TickSound; // 0x04C8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> RedCoinTimedQuestSoundComponent; // 0x04D0
};
