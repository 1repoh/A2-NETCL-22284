// @reconstructed
// NOTE: done: GetLifetimeReplicatedProps, GrabBlock, OnBallThrown (impl 0x1454b5ff0), OnGoal, OnRep_DifficultyLevel
// NOTE: (-> UpdateDifficulty 0x1454c4820), ReleaseBlock.
// NOTE: left: ServerGrabBlock_Implementation (vtable slot 228) and ServerOnGoal_Implementation (slot 227), plus ctor, Tick
// NOTE: and BeginPlay (no virtuals file for this class).
#include "ATrainingModeMiniGame.h"
#include "AAxTextRenderActor.h"
#include "UAxTextRenderComponent.h"
#include "UBallSpawnerComponent.h"
#include "UGrabComponent.h"
#include "Net/UnrealNetwork.h"

void ATrainingModeMiniGame::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ATrainingModeMiniGame, difficultyLevel);
}

// native thunk 0x145350e90, impl 0x1454b0ae0
void ATrainingModeMiniGame::GrabBlock(ETrainingBlock blockGrabbed)
{
	ServerGrabBlock(blockGrabbed);
}

// native thunk 0x145351830, impl 0x1454b5ff0
void ATrainingModeMiniGame::OnBallThrown(UGrabComponent* grabComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity)
{
	if (!ballSpawnerComponent)
	{
		return;
	}
	AActor* Ball = ballSpawnerComponent->SpawnedBalls[0];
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

// native thunk 0x145351a70, impl 0x1454b76c0
void ATrainingModeMiniGame::OnGoal()
{
	ServerOnGoal();
}

// native thunk 0x145352310, impl 0x1454ba140
void ATrainingModeMiniGame::OnRep_DifficultyLevel()
{
	UpdateDifficulty();
}

// native thunk 0x145352c10
void ATrainingModeMiniGame::ReleaseBlock()
{
	bBlockHeld = false;
}

// native thunk 0x145353230 (vtable slot 228)
void ATrainingModeMiniGame::ServerGrabBlock_Implementation(ETrainingBlock blockGrabbed)
{
	// TODO(ida): body at ATrainingModeMiniGame::vftable slot 228 (not in the decomp yet).
}

// native thunk 0x14345ff20 (vtable slot 227)
void ATrainingModeMiniGame::ServerOnGoal_Implementation()
{
	// TODO(ida): body at ATrainingModeMiniGame::vftable slot 227 (not in the decomp yet).
}

// 0x1454c4820
void ATrainingModeMiniGame::UpdateDifficulty()
{
	CurrentLaunchRadius = (float)(difficultyLevel - 1) * scalingBallLaunchRadius;
	if (levelRenderActor)
	{
		FString LevelText(TEXT("Level: "));
		LevelText.AppendInt(difficultyLevel);
		if (UAxTextRenderComponent* TextRender = levelRenderActor->TextRender)
		{
			TextRender->SetText(FText::FromString(LevelText));
		}
	}
}
