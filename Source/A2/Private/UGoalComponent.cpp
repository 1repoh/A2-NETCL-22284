// @reconstructed
// NOTE: Done: EnableGoal, GetForwardVectorLuau, GetPosition, OverlapBegin, OverlapEnd, SetColor, SimulateGoalOnTeam0,
// NOTE: UpdateTeamGoalColors, ResetColor/SetColorByIndex/UpdateCppTeam/UpdateGoalShape (except the Luau net-field writes),
// NOTE: helpers PostGoal (0x1453af7c0, net event send TODO) and OnQueuedGoalTimer (0x1453b4170).
// NOTE: Left: BindLuauClasses (0x145396690, 0xa5c bytes of Luau class binding); the Luau network-table writes through
// NOTE: ULuauBehavior +0x288 (0x14463fe20 field lookup + 0x144643f30 set float) for "teamIndex"/"team"/"goalShape";
// NOTE: the UNetEventsManager send (0x1446b2e20 = World->GetSubsystem<UNetEventsManager>, 0x145383a50 send templated on FGoalInfo + disc).
// NOTE: No ctor/virtuals dump exists for this class.
#include "UGoalComponent.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "UA2PhysicsSync.h"
#include "UPrefabComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

void UGoalComponent::PostGoal(const FGoalInfo& GoalInfo)
{
	SetComponentTickEnabled(false);
	ADiscEntity* Disc = nullptr;
	if (QueuedGoalDisc && QueuedGoalDisc->GetOwner())
	{
		Disc = Cast<ADiscEntity>(QueuedGoalDisc->GetOwner());
	}
	const FString EventName = ObjectPrefabComponent->NetworkGUId + TEXT("_GoalComponent_PostGoalWithDisc");
	// TODO(ida 0x145383a50): GetWorld()->GetSubsystem<UNetEventsManager>() (0x1446b2e20) -> send EventName with (GoalInfo, Disc).
	(void)Disc;
	(void)EventName;
}

void UGoalComponent::OnQueuedGoalTimer()
{
	if (bQueuedGoalValid)
	{
		PostGoal(QueuedGoalInfo);
	}
	bHasQueuedGoal = false;
}

// native thunk 0x145322810
// impl 0x145396690
void UGoalComponent::BindLuauClasses(ULuauVM* LuauVM)
{
	// TODO(ida 0x145396690): Luau class/method registration for UGoalComponent (0xa5c bytes).
}

// native thunk 0x1453228b0
// impl 0x14539e6e0
void UGoalComponent::EnableGoal(bool Enable)
{
	bGoalEnabled = Enable;
}

// native thunk 0x14530f190
// impl 0x1453a0a70
FVector UGoalComponent::GetForwardVectorLuau()
{
	return GetForwardVector();
}

// native thunk 0x1434b8c70 (shared with USceneComponent::K2_GetComponentLocation)
FVector UGoalComponent::GetPosition()
{
	return GetComponentLocation();
}

// native thunk 0x145322ed0
// impl 0x1453b22d0
void UGoalComponent::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OverlappedComponent != Collider)
	{
		return;
	}
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!Disc || Disc->ModuleSlot != ModuleSlot)
	{
		return;
	}
	if (bHasQueuedGoal && Disc->FindComponentByClass<UA2PhysicsSync>() == QueuedGoalDisc)
	{
		return;
	}
	if (bHasQueuedGoal && Disc->FindComponentByClass<UA2PhysicsSync>() != QueuedGoalDisc)
	{
		// A different disc entered: post the goal queued for the previous one right away.
		if (bQueuedGoalValid)
		{
			PostGoal(QueuedGoalInfo);
		}
		bHasQueuedGoal = false;
	}

	bInGoal = true;
	const float Distance = Disc->IsBeingHeld() ? 0.f : FVector::Dist(Disc->networkedReleasePosition, GetComponentLocation());
	const FVector GoalPosition = GetComponentLocation();

	FString PlayerScored;
	int32 PlayerScoredTeam = 0;
	int32 PlayerScoredID = 0;
	if (Disc->GetLastHitPlayerID() == -1)
	{
		PlayerScored = TEXT("The Server");
		PlayerScoredID = -1;
		PlayerScoredTeam = FMath::RandHelper(2);
	}
	else
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), Disc->GetLastHitPlayerID());
		if (!Pawn || !Pawn->IsValidLowLevel())
		{
			return;
		}
		PlayerScored = Pawn->storedName;
		PlayerScoredTeam = (int32)Pawn->GetPawnTeamIndex();
		PlayerScoredID = Pawn->PlayerIndex;
	}

	FGoalInfo GoalInfo;
	GoalInfo.ScoringTeam = Team == 0 ? 1 : 0;
	GoalInfo.Velocity = Disc->GetDiscVelocity();
	GoalInfo.Distance = Distance;
	GoalInfo.GoalPosition = GoalPosition;
	GoalInfo.PlayerScored = PlayerScored;
	GoalInfo.GoalPoints = 1;
	GoalInfo.Bounces = Disc->GetDiscBounces();
	GoalInfo.Passes = Disc->networkedPassCount;
	GoalInfo.PlayerScoredTeam = PlayerScoredTeam;
	GoalInfo.PlayerScoredID = PlayerScoredID;
	GoalInfo.Timestamp = GetWorld()->TimeSeconds;
	QueuedGoalInfo = GoalInfo;

	QueuedGoalDisc = Disc->FindComponentByClass<UA2PhysicsSync>();
	if (QueuedGoalDisc)
	{
		QueuedGoalDiscOwner = QueuedGoalDisc->PhysicsSyncRepData.owningActor;
	}
	bQueuedGoalValid = true;
	bHasQueuedGoal = true;
	SetComponentTickEnabled(true);
	GetWorld()->GetTimerManager().SetTimer(QueuedGoalTimerHandle, FTimerDelegate::CreateUObject(this, &UGoalComponent::OnQueuedGoalTimer), 0.125f, false, -1.f);
}

// native thunk 0x145323130
// impl 0x1453b2d00
void UGoalComponent::OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	bInGoal = false;
}

// native thunk 0x145323650
// impl 0x1453ba680
void UGoalComponent::ResetColor(bool bResetBlocks)
{
	ObjectPrefabComponent = GetOwner()->FindComponentByClass<UPrefabComponent>();
	if (bResetBlocks)
	{
		SetNeutralGoalieBlocks.Broadcast();
	}
	// TODO(ida 0x14463fe20/0x144643f30): Luau net field "teamIndex" (ULuauBehavior +0x288) = -1.0f
}

// native thunk 0x145323790
// impl 0x1453be3c0
void UGoalComponent::SetColor(const FLinearColor& GoalColor)
{
	SetColorAction.Broadcast(GoalColor);
}

// native thunk 0x145323820
// impl 0x1453be3f0
void UGoalComponent::SetColorByIndex(int32 TeamIndex)
{
	// TODO(ida 0x14463fe20/0x144643f30): Luau net field "teamIndex" (ULuauBehavior +0x288) = (float)TeamIndex
}

// native thunk 0x145323d10
// impl 0x1453c1690
void UGoalComponent::SimulateGoalOnTeam0()
{
	bInGoal = true;
	FGoalInfo GoalInfo;
	GoalInfo.ScoringTeam = 1;
	GoalInfo.Velocity = FVector::ZeroVector;
	GoalInfo.Distance = 100.f;
	GoalInfo.GoalPosition = FVector::ZeroVector;
	GoalInfo.PlayerScored = TEXT("Server");
	GoalInfo.GoalPoints = 1;
	GoalInfo.Bounces = 1;
	GoalInfo.Passes = 1;
	GoalInfo.PlayerScoredTeam = 0;
	GoalInfo.PlayerScoredID = -1;
	GoalInfo.Timestamp = GetWorld()->TimeSeconds;
	PostGoal(GoalInfo);
}

// native thunk 0x145323ed0
// impl 0x1453cb610
void UGoalComponent::UpdateCppTeam(int32 NewTeam)
{
	// TODO(ida 0x14463fe20/0x144643f30): Luau net field "team" (ULuauBehavior +0x288) = (float)NewTeam
}

// native thunk 0x145323fe0
// impl 0x1453cb790
void UGoalComponent::UpdateGoalShape(int32 NewShape)
{
	Shape = NewShape;
	// TODO(ida 0x14463fe20/0x144643f30): Luau net field "goalShape" (ULuauBehavior +0x288) = (float)Shape
}

// native thunk 0x145324070
// impl 0x1453cbcb0
void UGoalComponent::UpdateTeamGoalColors(bool bResetBlocks)
{
	ObjectPrefabComponent = GetOwner()->FindComponentByClass<UPrefabComponent>();
	if (bResetBlocks)
	{
		SetNeutralGoalieBlocks.Broadcast();
	}
}
