// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "AArenaSignUpDrone.generated.h"

class AActor;
class AVRPawn;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x380
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AArenaSignUpDrone : public AActor, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// Shipping +0x298..+0x2B7: IImGuiDebuggable base (0x20 bytes, I-side state modelled in UImGuiDebuggable.h).
	UPROPERTY()
	FVector DroneTargetLocation; // 0x02B8
	UPROPERTY()
	bool bWaitingForPawnToGrab = false; // 0x02D0
	UPROPERTY()
	bool bForcingPawnToGrab = false; // 0x02D1
	UPROPERTY()
	bool bPawnHasGrabbed = false; // 0x02D2
	UPROPERTY()
	bool bPawnHasBeenForcedToGrab = false; // 0x02D3
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldAttachToFace = false; // 0x02D4
	UPROPERTY()
	float TimeLastAudioEventWasPlayed = 0.f; // 0x02D8
	UPROPERTY()
	int32 NumOfAudioEventsPlayed = 0; // 0x02DC
	UPROPERTY()
	int32 MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab = 0; // 0x02E0
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02E8
	UPROPERTY()
	TObjectPtr<AVRPawn> TargetPawn; // 0x02F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> DroneMesh; // 0x02F8
	UPROPERTY()
	bool bFlyingAwayAfterBringingPawnToArena = false; // 0x0300
	UPROPERTY()
	FVector FlyingAwayTargetPosition; // 0x0308
	UPROPERTY()
	FVector HeadAttachTargetPosition; // 0x0320
	UPROPERTY()
	int32 TimeOfRecentRelease = 0; // 0x0338
	UPROPERTY()
	FVector RecentReleaseVelocity; // 0x0340
	UPROPERTY()
	bool bRecentlyReleased = false; // 0x0358
	UPROPERTY()
	FVector TargetPositionAfterRecentRelease; // 0x0360
	UPROPERTY()
	float DistanceBetweenDroneAndFlyAwayLocation = 0.f; // 0x0378
	UPROPERTY()
	bool bIsAttachedToFace = false; // 0x037C
	UPROPERTY()
	bool bIsAttachingToFace = false; // 0x037D

	// ctor 0x145389530 (ictor 0x145307b10 forwards the FObjectInitializer)
	AArenaSignUpDrone(const FObjectInitializer& ObjectInitializer);

	// vslot 114, 0x145393bc0
	virtual void BeginPlay() override;
	// vslot 115, 0x144d25600 (Super only)
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	// vslot 158, 0x1453c53c0
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION()
	bool CheckIfPawnGrabbingDrone(); // thunk 0x14530a010
	UFUNCTION()
	void ForcePawnToGrabDrone(); // thunk 0x14530a080
	UFUNCTION()
	void KillDrone(); // thunk 0x14530a540
	UFUNCTION()
	void OnTargetPawnEndPlay(AActor* Pawn, EEndPlayReason::Type EndPlayReason); // thunk 0x14530a7e0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PlayAudioForRequestingPlayerToGrab();
	UFUNCTION()
	void ResetPawnAfterDroneInteraction(); // thunk 0x14530a940
	UFUNCTION()
	void SetupPawnUponGrabbingDrone(); // thunk 0x14530aa80
	UFUNCTION()
	void StartDroneFlyAway(); // thunk 0x14530aac0
};
