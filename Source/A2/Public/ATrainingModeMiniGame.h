// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "ATrainingModeMiniGame.generated.h"

class AActor;
class AAxTextRenderActor;
class UBallSpawnerComponent;
class UGrabComponent;

// shipping size 0x3B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ATrainingModeMiniGame : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBallSpawnerComponent> ballSpawnerComponent; // 0x0298
	UPROPERTY(EditAnywhere, Category="A2")
	bool bScalingDifficulty = false; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	bool bChallengeMode = false; // 0x02A1
	UPROPERTY(EditAnywhere, ReplicatedUsing=OnRep_DifficultyLevel, Category="A2")
	int32 difficultyLevel = 0; // 0x02A4
	UPROPERTY(EditAnywhere, Category="A2")
	float ballLaunchTimeToPlayer = 0.f; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	float scalingBallLaunchRadius = 0.f; // 0x02AC
	UPROPERTY(EditAnywhere, Category="A2")
	float ballRespawnDuration = 0.f; // 0x02B0
	UPROPERTY(VisibleAnywhere, Category="A2")
	float ballRespawnTimer = 0.f; // 0x02B4
	UPROPERTY(EditAnywhere, Category="A2")
	float maximumGoalieJumpTime = 0.f; // 0x02B8
	UPROPERTY(EditAnywhere, Category="A2")
	float goalieSpeed = 0.f; // 0x02BC
	UPROPERTY(EditAnywhere, Category="A2")
	float goalieJumpAcceptance = 0.f; // 0x02C0
	UPROPERTY(EditAnywhere, Category="A2")
	float goalMinRad = 0.f; // 0x02C4
	UPROPERTY(EditAnywhere, Category="A2")
	float goalMaxRad = 0.f; // 0x02C8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<AActor> goalie; // 0x02D0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> goal; // 0x02D8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> middleBlock; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> topLeftBlock; // 0x02E8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> topRightBlock; // 0x02F0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> botLeftBlock; // 0x02F8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> botRightBlock; // 0x0300
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AAxTextRenderActor> levelRenderActor; // 0x0308
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FVector projectedBallLocation; // 0x0310
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	float timeToGoal = 0.f; // 0x0328
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateLaunchOneParam OnBallLaunched; // 0x0330

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category="A2")
	void GrabBlock(ETrainingBlock blockGrabbed); // thunk 0x145350e90
	UFUNCTION()
	void OnBallThrown(UGrabComponent* grabComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity); // thunk 0x145351830
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnGoal(); // thunk 0x145351a70
	UFUNCTION()
	void OnRep_DifficultyLevel(); // thunk 0x145352310
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReleaseBlock(); // thunk 0x145352c10
	UFUNCTION(Server, Reliable)
	void ServerGrabBlock(ETrainingBlock blockGrabbed); // thunk 0x145353230
	UFUNCTION(Server, Reliable)
	void ServerOnGoal(); // thunk 0x14345ff20


protected:
	float CurrentLaunchRadius = 0.f; // shipping +0x348 (non-reflected; (difficultyLevel - 1) * scalingBallLaunchRadius)
	float SpawnerOrbitRadius = 300.f;  // shipping +0x340 (non-reflected; the ball spawner circles the spawner base at this radius)
	float SpawnerOrbitSpeed = 60.f;    // shipping +0x344 (degrees per second)
	float SpawnerOrbitAngle = 0.f;     // shipping +0x34C (degrees, wrapped to 360)
	FVector SpawnerBase = FVector::ZeroVector; // shipping +0x350 (actor location at BeginPlay)
	FVector GoalBase = FVector::ZeroVector;    // shipping +0x368 (actor location at BeginPlay)
	bool bBallInFlight = false;      // shipping +0x380 (non-reflected; set by OnBallThrown)
	bool bBlockHeld = false;         // shipping +0x381 (non-reflected; set by ServerGrabBlock, cleared by ReleaseBlock 0x1454bf8f0)
	bool bGoalieActive = false;      // shipping +0x382 (the goalie defends from difficulty 5)
	float BlockMinAngle = 0.f;       // shipping +0x384 (degrees; the held block's launch arc)
	float BlockMaxAngle = 360.f;     // shipping +0x388
	FVector HeldBlockLocation = FVector::ZeroVector; // shipping +0x390
	int32 NetModeAtBeginPlay = 0;    // shipping +0x3A8

	virtual void BeginPlay() override;              // slot 114, 0x1454a15a0
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x1454cd430
	void PlaceGoalAndGoalie();  // 0x1454c9680
	void RespawnBall();         // 0x1454ca270

	void UpdateDifficulty(); // shipping 0x1454c4820

	ATrainingModeMiniGame(); // 0x145496c60
};
