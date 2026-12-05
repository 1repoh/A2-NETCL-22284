// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UBallSpawnerComponent.h"
#include "UObject/NoExportTypes.h"
#include "UBallLauncherComponent.generated.h"

class AActor;
class AAxTextRenderActor;
class UGrabComponent;

// shipping size 0x790
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UBallLauncherComponent : public UBallSpawnerComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	bool bScalingDifficulty = false; // 0x0680
	UPROPERTY(EditAnywhere, Category="A2")
	bool bChallengeMode = false; // 0x0681
	UPROPERTY(EditAnywhere, Category="A2")
	int32 difficultyLevel = 0; // 0x0684
	UPROPERTY(EditAnywhere, Category="A2")
	float ballLaunchTimeToPlayer = 0.f; // 0x0688
	UPROPERTY(EditAnywhere, Category="A2")
	float scalingBallLaunchRadius = 0.f; // 0x068C
	UPROPERTY(EditAnywhere, Category="A2")
	float ballRespawnDuration = 0.f; // 0x0690
	UPROPERTY(VisibleAnywhere, Category="A2")
	float ballRespawnTimer = 0.f; // 0x0694
	UPROPERTY(EditAnywhere, Category="A2")
	float maximumGoalieJumpTime = 0.f; // 0x0698
	UPROPERTY(EditAnywhere, Category="A2")
	float goalieSpeed = 0.f; // 0x069C
	UPROPERTY(EditAnywhere, Category="A2")
	float goalieJumpAcceptance = 0.f; // 0x06A0
	UPROPERTY(EditAnywhere, Category="A2")
	float goalMinRad = 0.f; // 0x06A4
	UPROPERTY(EditAnywhere, Category="A2")
	float goalMaxRad = 0.f; // 0x06A8
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<AActor> playerTarget; // 0x06B0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<AActor> goalie; // 0x06B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> goal; // 0x06C0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> middleBlock; // 0x06C8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> topLeftBlock; // 0x06D0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> topRightBlock; // 0x06D8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> botLeftBlock; // 0x06E0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> botRightBlock; // 0x06E8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AAxTextRenderActor> levelRenderActor; // 0x06F0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FVector projectedBallLocation; // 0x06F8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	float timeToGoal = 0.f; // 0x0710
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateLaunchOneParam OnBallLaunched; // 0x0718

	UFUNCTION(BlueprintCallable, Category="A2")
	void GrabBlock(ETrainingBlock blockGrabbed); // thunk 0x14530f350
	UFUNCTION()
	void OnBallThrown(UGrabComponent* grabComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity); // thunk 0x14530f6a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnGoal(); // thunk 0x14530f7d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReleaseBlock(); // thunk 0x14530f870
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerTarget(AActor* inPlayerTarget); // thunk 0x14530fd70


	UBallLauncherComponent();
	virtual void BeginPlay() override;                                                   // 0x145395340
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;             // 0x14539ecf0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x1453c8200
	virtual void SpawnBall(bool CanSpawnMany, const FVector& OverrideSpawnLocation) override; // slot 210, 0x1453c1d00

protected:
	// non-reflected (shipping +0x728..+0x760), defaults from the ctor 0x14530ce00
	float OrbitRadius = 300.f;                  // +0x728 radius of the launcher's circular idle motion
	float OrbitSpeed = 60.f;                    // +0x72C degrees per second
	float TargetJitterRadius = 0.f;             // +0x730 if non-zero, SpawnBall aims around GrabbedBlockLocation at this radius
	float OrbitAngle = 0.f;                     // +0x734 degrees, wrapped to 360
	FVector OrbitCenter = FVector::ZeroVector;  // +0x738 owner location at BeginPlay
	FVector InitialLocation = FVector::ZeroVector; // +0x750 owner location at BeginPlay
	// non-reflected (shipping +0x768..+0x790)
	bool bBallInFlight = false;                    // +0x768 set by OnBallThrown
	bool bBlockHeld = false;                       // +0x769 set by GrabBlock, cleared by ReleaseBlock
	float GrabbedBlockAngleMin = 0.f;              // +0x76C angle range of the grabbed target block (degrees)
	float GrabbedBlockAngleMax = 360.f;            // +0x770
	FVector GrabbedBlockLocation = FVector::ZeroVector; // +0x778

	void ResetLaunchState();   // shipping 0x1453c11a0
	void IncreaseDifficulty(); // shipping 0x1453a2d20
};
