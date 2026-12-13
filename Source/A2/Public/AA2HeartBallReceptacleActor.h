// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
class AVRPawn;

#include "AA2HeartBallReceptacleActor.generated.h"

class AActor;
class ADiscEntity;
class UBoxComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

// shipping size 0x358
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2HeartBallReceptacleActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FA2OnHeartBallFinishedInterpolation OnHeartBallFinishedInterpolation; // 0x0298
	UPROPERTY(VisibleDefaultsOnly, Category="A2")
	FName EntrySocketName; // 0x02A8
	UPROPERTY(Transient)
	TMap<TObjectPtr<ADiscEntity>, EHeartBallInReceptacleState> HeartBalls; // 0x02B0
	UPROPERTY(VisibleDefaultsOnly, Category="A2")
	FName InsideSocketName; // 0x0328
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InterpolationSpeed = 0.f; // 0x0330
	UPROPERTY(EditAnywhere, Category="A2")
	bool bLocked = false; // 0x0334
	UPROPERTY(EditAnywhere, Category="A2")
	bool bPreventUsageWithoutActiveQuest = false; // 0x0335
	UPROPERTY(EditAnywhere, Category="A2")
	FGuid RequiredActiveQuestID; // 0x0338
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> BoxComponent; // 0x0348
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x0350

	UFUNCTION()
	void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1452e8c50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetLocked(const bool bLockedNotUnlocked); // thunk 0x1452e9690

	AA2HeartBallReceptacleActor(const FObjectInitializer& ObjectInitializer); // 0x145453100 (forwards the initializer; bin2 #4, Theo-approved)
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

protected:
	FCriticalSection HeartBallsLock; // shipping +0x300 (guards HeartBalls)

	// shipping 0x14468aa00: the spawning pawn's active-quest id set (nullptr when unavailable).
	bool StepBallToward(ADiscEntity* Ball, const FVector& Target, float DeltaSeconds) const; // 0x14546a6c0
	static const TSet<FGuid>* GetActiveQuestIds(AVRPawn* Pawn);
};
