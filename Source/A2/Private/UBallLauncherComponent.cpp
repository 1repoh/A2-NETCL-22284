// @reconstructed
// NOTE: done: GrabBlock (0x1453a24f0), OnBallThrown (0x1453a9250), OnGoal (0x1453af720), ReleaseBlock, SetPlayerTarget.
// NOTE: done: ResetLaunchState (0x1453c11a0), IncreaseDifficulty (0x1453a2d20).
// NOTE: done (regenerated virtuals): ctor 0x14530ce00, BeginPlay, EndPlay, TickComponent, SpawnBall override (vtable slot 210).
// NOTE: sub_145397a20 = SpawnedBalls.Remove(nullptr) (compaction), sub_145378b30 = disc velocity helper (see SpawnBall). EndPlay calls ULuauBehavior::EndPlay directly in shipping (it skips UBallSpawnerComponent::EndPlay).
#include "UBallLauncherComponent.h"
#include "UPropMovementComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "ADiscEntity.h"
#include "AAxTextRenderActor.h"
#include "UAxTextRenderComponent.h"
#include "GameFramework/Actor.h"

UBallLauncherComponent::UBallLauncherComponent()
{
	bScalingDifficulty = true;
	bChallengeMode = false;
	difficultyLevel = 1;
	ballLaunchTimeToPlayer = 2.f;
	scalingBallLaunchRadius = 75.f;
	ballRespawnDuration = 2.f;
	ballRespawnTimer = 0.f;
	maximumGoalieJumpTime = 2.f;
	goalieSpeed = 700.f;
	goalieJumpAcceptance = 25.f;
	goalMinRad = 600.f;
	goalMaxRad = 650.f;
}

void UBallLauncherComponent::BeginPlay()
{
	Super::BeginPlay();
	const FVector OwnerLocation = GetOwner()->GetActorLocation();
	OrbitCenter = OwnerLocation;
	InitialLocation = OwnerLocation;
}

void UBallLauncherComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ULuauBehavior::EndPlay(EndPlayReason); // shipping skips UBallSpawnerComponent::EndPlay
	if (EndPlayReason == EEndPlayReason::Destroyed)
	{
		for (AActor* Ball : SpawnedBalls)
		{
			if (Ball)
			{
				Ball->Destroy();
			}
		}
		SpawnedBalls.Empty();
	}
	playerTarget = nullptr;
}

void UBallLauncherComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (playerTarget)
	{
		AActor* Ball = SpawnedBalls[0]; // shipping reads [0] without a bounds check
		if (!IsValid(Ball))
		{
			bBallInFlight = false;
			if (bBlockHeld)
			{
				ballRespawnTimer += DeltaTime;
				if (ballRespawnTimer >= ballRespawnDuration)
				{
					SpawnBall(false, FVector::ZeroVector);
				}
			}
		}
		else if (bBallInFlight)
		{
			timeToGoal -= DeltaTime;
			if (timeToGoal <= maximumGoalieJumpTime)
			{
				const FVector GoalieLocation = goalie->GetActorLocation();
				if (FVector::Dist(projectedBallLocation, GoalieLocation) > goalieJumpAcceptance)
				{
					const FVector Dir = (projectedBallLocation - GoalieLocation).GetSafeNormal();
					goalie->SetActorLocation(GoalieLocation + Dir * goalieSpeed * DeltaTime);
				}
			}
		}
	}

	float Sin, Cos;
	FMath::SinCos(&Sin, &Cos, FMath::DegreesToRadians(OrbitAngle));
	SetWorldLocation(FVector(OrbitCenter.X, Sin * OrbitRadius + OrbitCenter.Y, Cos * OrbitRadius + OrbitCenter.Z));
	OrbitAngle += DeltaTime * OrbitSpeed;
	OrbitAngle = FMath::Fmod(OrbitAngle, 360.f);
}

void UBallLauncherComponent::SpawnBall(bool CanSpawnMany, const FVector& OverrideSpawnLocation)
{
	KillBall(0);
	Super::SpawnBall(false, FVector::ZeroVector); // shipping ignores both parameters
	if (SpawnedBalls.Num() <= 0 || !SpawnedBalls[0] || !playerTarget)
	{
		return;
	}

	const FVector Center = FMath::Abs(TargetJitterRadius) > KINDA_SMALL_NUMBER ? GrabbedBlockLocation : playerTarget->GetActorLocation();
	float Sin, Cos;
	FMath::SinCos(&Sin, &Cos, FMath::DegreesToRadians(FMath::FRandRange(GrabbedBlockAngleMin, GrabbedBlockAngleMax)));
	const FVector Target(Center.X, Sin * TargetJitterRadius + Center.Y, Cos * TargetJitterRadius + Center.Z);
	const FVector BallLocation = SpawnedBalls[0]->GetActorLocation();
	const FVector LaunchVelocity = (Target - BallLocation) * (1.f / ballLaunchTimeToPlayer);

	SpawnedBalls.Remove(nullptr); // sub_145397a20: compacts out null entries
	if (SpawnedBalls.Num() != 0 && SpawnedBalls[0])
	{
		// sub_145378b30 (inlined disc helper): MovementComponent->Velocity = v, AngularVelocity = 0
		if (ADiscEntity* LaunchedDisc = Cast<ADiscEntity>(SpawnedBalls[0]))
		{
			LaunchedDisc->MovementComponent->Velocity = LaunchVelocity;
			LaunchedDisc->MovementComponent->AngularVelocity = FVector::ZeroVector;
		}
	}
	if (UGrabbableComponent* Grabbable = SpawnedBalls[0]->FindComponentByClass<UGrabbableComponent>())
	{
		Grabbable->OnThrown.AddDynamic(this, &UBallLauncherComponent::OnBallThrown);
	}
	OnBallLaunched.Broadcast(SpawnedBalls[0]->GetActorLocation());
}

// native thunk 0x14530f350
void UBallLauncherComponent::GrabBlock(ETrainingBlock blockGrabbed)
{
	KillBall(0);
	ballRespawnTimer = 0.f;
	ResetLaunchState();
	bBlockHeld = true;

	AActor* Block = nullptr;
	switch (blockGrabbed)
	{
	case TOP_LEFT:
		Block = topLeftBlock;
		GrabbedBlockAngleMin = 180.f;
		GrabbedBlockAngleMax = 270.f;
		break;
	case TOP_RIGHT:
		Block = topRightBlock;
		GrabbedBlockAngleMin = 90.f;
		GrabbedBlockAngleMax = 180.f;
		break;
	case MIDDLE:
		Block = middleBlock;
		GrabbedBlockAngleMin = 0.f;
		GrabbedBlockAngleMax = 360.f;
		break;
	case BOT_LEFT:
		Block = botLeftBlock;
		GrabbedBlockAngleMin = 270.f;
		GrabbedBlockAngleMax = 360.f;
		break;
	case BOT_RIGHT:
		Block = botRightBlock;
		GrabbedBlockAngleMin = 0.f;
		GrabbedBlockAngleMax = 90.f;
		break;
	default:
		return;
	}
	GrabbedBlockLocation = Block->GetActorLocation();
}

// native thunk 0x14530f6a0
void UBallLauncherComponent::OnBallThrown(UGrabComponent* grabComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity)
{
	AActor* Ball = SpawnedBalls[0];
	if (Ball && goalie)
	{
		const FVector BallLocation = Ball->GetActorLocation();
		const FVector GoalieLocation = goalie->GetActorLocation();
		const float Distance = FMath::Abs(BallLocation.X - GoalieLocation.X);
		timeToGoal = Distance / FMath::Abs((float)throwVelocity.X);
		projectedBallLocation = BallLocation + throwVelocity * timeToGoal;
		bBallInFlight = true;
	}
}

// native thunk 0x14530f7d0
void UBallLauncherComponent::OnGoal()
{
	AActor* Ball = SpawnedBalls[0];
	if (UPropMovementComponent* Movement = Ball->FindComponentByClass<UPropMovementComponent>())
	{
		Movement->Velocity = FVector::ZeroVector;
	}
	if (bScalingDifficulty && !bChallengeMode)
	{
		IncreaseDifficulty();
	}
}

// native thunk 0x14530f870
void UBallLauncherComponent::ReleaseBlock()
{
	bBlockHeld = false;
}

// native thunk 0x14530fd70
void UBallLauncherComponent::SetPlayerTarget(AActor* inPlayerTarget)
{
	playerTarget = inPlayerTarget;
}

void UBallLauncherComponent::ResetLaunchState()
{
	// sub_14539e6f0, inlined in two of the cases below
	auto SetGoalieActive = [this](bool bActive)
	{
		goalie->SetActorHiddenInGame(!bActive);
		goalie->SetActorEnableCollision(bActive);
		goalie->SetActorLocation(InitialLocation);
	};

	const float Angle = FMath::RandHelper(32768) * (2.f * PI / 32767.f); // (rand() & 0x7FFF) * 2pi/32767
	const float RadiusY = FMath::FRandRange(goalMinRad, goalMaxRad);
	const float RadiusZ = FMath::FRandRange(goalMinRad, goalMaxRad);
	float Sin, Cos;
	FMath::SinCos(&Sin, &Cos, Angle);

	switch (difficultyLevel)
	{
	case 2:
	case 3:
	case 4:
		SetGoalieActive(false);
		if (goal)
		{
			goal->SetActorLocation(FVector(InitialLocation.X - 100.0,
				(Sin * TargetJitterRadius + Sin * TargetJitterRadius) + InitialLocation.Y,
				(Cos * TargetJitterRadius + Cos * TargetJitterRadius) + InitialLocation.Z));
		}
		break;
	case 5: case 6: case 7: case 8: case 9: case 10:
		SetGoalieActive(true);
		if (goal)
		{
			goal->SetActorLocation(FVector(InitialLocation.X - 100.0, Sin * RadiusY + InitialLocation.Y, Cos * RadiusZ + InitialLocation.Z));
		}
		break;
	default:
		SetGoalieActive(false);
		if (goal)
		{
			goal->SetActorLocation(FVector(InitialLocation.X - 100.0, InitialLocation.Y, InitialLocation.Z));
		}
		break;
	}

	if (bChallengeMode && bScalingDifficulty)
	{
		IncreaseDifficulty();
	}
}

void UBallLauncherComponent::IncreaseDifficulty()
{
	difficultyLevel = FMath::Max(1, (difficultyLevel + 1) % 11);
	TargetJitterRadius = (float)(difficultyLevel - 1) * scalingBallLaunchRadius;
	if (levelRenderActor)
	{
		FString LevelString(TEXT("Level: "));
		LevelString.AppendInt(difficultyLevel);
		levelRenderActor->TextRender->SetText(FText::FromString(LevelString));
	}
}
