// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/EngineTypes.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AGolfHole.generated.h"

class AActor;
class AGolfCourse;
class AGolfCup;
class AGolfTee;
class AVRPawn;
class UPrimitiveComponent;
class UStaticMeshComponent;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfHole : public AActor
{
	GENERATED_BODY()

public:
	AGolfHole(const FObjectInitializer& ObjectInitializer);
	virtual void PostInitializeComponents() override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGolfHoleTeeActivatedDelegate, AGolfHole*, Hole, AGolfTee*, Tee);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGolfHoleDelegate, AGolfHole*, Hole);
	UPROPERTY(BlueprintAssignable)
	FGolfHoleTeeActivatedDelegate OnTeeActivated; // 0x0298
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StartPlayingTrigger; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FText HoleTitle; // 0x02B0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AGolfCourse> ParentCourse; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AGolfTee> StartingTee; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<AGolfCup>> EndingCups; // 0x02D0
	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 CompletedScore = 0; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 ParScore = 0; // 0x02E4
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 PlayerCount = 0; // 0x02E8

	UFUNCTION(BlueprintCallable, Category="A2")
	void CompletedHole(int32 NewScore); // thunk 0x145326660
	UFUNCTION(BlueprintCallable, Category="A2")
	void DeactivateHole(); // thunk 0x1453267a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void DecrementPlayerCount(); // thunk 0x1453267c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void IncrementPlayerCount(); // thunk 0x145326b00
	UFUNCTION()
	void OnPawnEndPlay(AActor* Actor, EEndPlayReason::Type EndPlayReason); // thunk 0x145327070
	UFUNCTION()
	void OnPlayerCountChanged(); // thunk 0x145327140
	UFUNCTION()
	void OnStartPlayingTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145327210
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBallToTee(); // thunk 0x1453279f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCupOutlineVisibility(bool Show); // thunk 0x145327ac0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnableCupHUDIndicator(bool Enable); // thunk 0x145327d10
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartListenToEndPlay(AVRPawn* Pawn); // thunk 0x145327ff0
	UFUNCTION(BlueprintCallable, Category="A2")
	void StopListenToEndPlay(AVRPawn* Pawn); // thunk 0x145328080
};
