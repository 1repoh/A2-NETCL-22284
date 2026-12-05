// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2ProgressionButtonActor.generated.h"

class AActor;
class AVRPawn;
class UA2SoundComponent;
class UAkAudioEvent;
class UBoxComponent;
class UPrimitiveComponent;

// shipping size 0x2E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2ProgressionButtonActor : public AActor
{
	GENERATED_BODY()

public:
	// shipping ctor 0x1454534f0 (ictor 0x1452f3a40); default ctor (AActor::AActor() 0x1434ee930 called with `this` only)
	AA2ProgressionButtonActor();

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2OnProgressionButtonPressedLocally, AA2ProgressionButtonActor*, Button, AVRPawn*, VRPawn);
	UPROPERTY(BlueprintAssignable)
	FA2OnProgressionButtonPressedLocally OnButtonPressedLocally; // 0x0298
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ButtonPushAkAudioEvent; // 0x02A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float Cooldown = 0.f; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	bool bLocked = false; // 0x02B4
	UPROPERTY(EditAnywhere, Category="A2")
	FGuid RequiredActiveQuestID; // 0x02BC
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> ButtonBoxComponent; // 0x02D0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> ProgressionButtonSoundComponent; // 0x02D8

	UFUNCTION()
	void OnLocalButtonBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1452f6260
	UFUNCTION()
	void OnLocalQuestUpdated(const FAARuntimeQuestState& Quest); // thunk 0x1452f64c0
	UFUNCTION()
	void OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression); // thunk 0x1452f6920

	// Non-reflected members (shipping offsets)
	float NextAllowedPressTime = 0.0f; // shipping +0x2B8 (World TimeSeconds + Cooldown)
};
