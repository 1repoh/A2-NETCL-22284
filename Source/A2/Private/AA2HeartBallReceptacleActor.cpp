// @reconstructed
// NOTE: done: ctor (0x145453100), BeginPlay (0x14545ab40), OnBoxBeginOverlap (0x14546f2c0), SetLocked (0x1454831b0).
// NOTE: Tick 0x145486030 moves balls entry -> inside socket (StepBallToward 0x14546a6c0); GetActiveQuestIds 0x14468aa00 reads the
// NOTE:   pawn's ActiveQuests from UServerProgression.
// NOTE: Findings: 0x14351d440 = AActor::SetHidden (push-model dirty); 0x14536f310 = ADiscEntity::Freeze; UPrimitiveComponent vtable +0x730 =
// NOTE: SetCollisionEnabled, +0x738 = SetCollisionProfileName; USceneComponent +0x5a8 = SetMobility.
#include "AA2HeartBallReceptacleActor.h"
#include "Kismet/KismetMathLibrary.h"
#include "UA2PlayerQuestComponent.h"
#include "UServerProgression.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

// 0x145453100: forwards its FObjectInitializer (needed by AA2HeartBallReceptacleGlyphActor's SetDefaultSubobjectClass)
AA2HeartBallReceptacleActor::AA2HeartBallReceptacleActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	EntrySocketName = FName(TEXT("Entry"));
	InsideSocketName = FName(TEXT("Inside"));
	InterpolationSpeed = 100.f;
	bLocked = false;
	bPreventUsageWithoutActiveQuest = false;
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent->SetMobility(EComponentMobility::Static);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetMobility(EComponentMobility::Static);
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->SetGenerateOverlapEvents(false);
	StaticMeshComponent->LDMaxDrawDistance = 1500.f;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	BoxComponent->SetMobility(EComponentMobility::Static);
	BoxComponent->SetupAttachment(RootComponent);
}

void AA2HeartBallReceptacleActor::BeginPlay()
{
	Super::BeginPlay();
	if (GetLocalRole() == ROLE_Authority)
	{
		// Flip the flag so SetLocked re-applies the current state.
		const bool bWasLocked = bLocked;
		bLocked = !bWasLocked;
		SetLocked(bWasLocked);
	}
}

// 0x14546a6c0: one constant-speed step of Ball toward Target (InterpolationSpeed +0x330); true once within 0.1 on every axis
bool AA2HeartBallReceptacleActor::StepBallToward(ADiscEntity* Ball, const FVector& Target, float DeltaSeconds) const
{
	const FVector Current = Ball->GetActorLocation();
	const FVector NewLocation = UKismetMathLibrary::VInterpTo_Constant(Current, Target, DeltaSeconds, InterpolationSpeed);
	Ball->SetActorLocation(NewLocation, false, nullptr, ETeleportType::None); // 0x14351a8c0
	return FMath::Abs(NewLocation.X - Target.X) <= 0.1f && FMath::Abs(NewLocation.Y - Target.Y) <= 0.1f && FMath::Abs(NewLocation.Z - Target.Z) <= 0.1f;
}

// slot 158, 0x145486030: under HeartBallsLock (+0x300), balls move to the entry socket, then to the inside socket (StaticMeshComponent
// +0x350, GetSocketLocation vtable +0x4D8); arriving inside broadcasts OnHeartBallFinishedInterpolation. Dead balls are dropped; when
// no ball is still moving, the actor stops ticking (vtable +0x480).
void AA2HeartBallReceptacleActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x14351f760
	FScopeLock Lock(&HeartBallsLock);
	bool bAnyMoving = false;
	for (auto It = HeartBalls.CreateIterator(); It; ++It)
	{
		ADiscEntity* Ball = It.Key();
		if (Ball == nullptr || !IsValid(Ball))
		{
			It.RemoveCurrent();
			continue;
		}
		EHeartBallInReceptacleState& State = It.Value();
		if (State == EHeartBallInReceptacleState::InterpolatingToEntry)
		{
			if (StepBallToward(Ball, StaticMeshComponent->GetSocketLocation(EntrySocketName), DeltaSeconds)) // +0x2A8
			{
				State = EHeartBallInReceptacleState::InterpolatingInside;
			}
		}
		else if (State == EHeartBallInReceptacleState::InterpolatingInside)
		{
			if (StepBallToward(Ball, StaticMeshComponent->GetSocketLocation(InsideSocketName), DeltaSeconds)) // +0x328
			{
				State = EHeartBallInReceptacleState::FinishedInterpolating;
				OnHeartBallFinishedInterpolation.Broadcast(Ball); // +0x298, 0x14349c9e0
			}
		}
		if (State != EHeartBallInReceptacleState::FinishedInterpolating)
		{
			bAnyMoving = true;
		}
	}
	if (!bAnyMoving)
	{
		SetActorTickEnabled(false);
	}
}

// 0x14468aa00 (AAProgression): the pawn's quest component (UServerProgression::PawnMapping +0x260), then its player instance
// (PlayerInstances +0x2B0) -> ActiveQuests (pair +0x120 = instance +0x118); null when any step is missing
const TSet<FGuid>* AA2HeartBallReceptacleActor::GetActiveQuestIds(AVRPawn* Pawn)
{
	if (Pawn == nullptr || !IsValid(Pawn) || Pawn->GetWorld() == nullptr)
	{
		return nullptr;
	}
	UServerProgression* Server = Pawn->GetWorld()->GetSubsystem<UServerProgression>(); // 0x144684aa0
	if (Server == nullptr)
	{
		return nullptr;
	}
	const TObjectPtr<UA2PlayerQuestComponent>* Component = Server->PawnMapping.Find(Pawn);
	if (Component == nullptr || *Component == nullptr)
	{
		return nullptr;
	}
	const FAAPlayerQuestInstance* Instance = Server->PlayerInstances.Find(TWeakObjectPtr<UA2PlayerQuestComponent>(Component->Get())); // 0x1446846c0
	return Instance != nullptr ? &Instance->ActiveQuests : nullptr;
}

// native thunk 0x1452e8c50
void AA2HeartBallReceptacleActor::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!IsValid(Disc) || !Disc->bIsHeartBall)
	{
		return;
	}
	if (bPreventUsageWithoutActiveQuest)
	{
		const TSet<FGuid>* ActiveQuests = GetActiveQuestIds(Disc->PlayerWhoSpawnedThisBall);
		if (ActiveQuests && !ActiveQuests->Contains(RequiredActiveQuestID))
		{
			return;
		}
	}
	Disc->Freeze(true);
	Disc->SetHidden(false);
	FScopeLock Lock(&HeartBallsLock);
	HeartBalls.Add(Disc, EHeartBallInReceptacleState::InterpolatingToEntry);
	SetActorTickEnabled(true);
}

// native thunk 0x1452e9690
void AA2HeartBallReceptacleActor::SetLocked(const bool bLockedNotUnlocked)
{
	if (GetLocalRole() != ROLE_Authority || bLocked == bLockedNotUnlocked)
	{
		return;
	}
	bLocked = bLockedNotUnlocked;
	if (bLockedNotUnlocked)
	{
		BoxComponent->SetGenerateOverlapEvents(false);
		BoxComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		BoxComponent->OnComponentBeginOverlap.RemoveDynamic(this, &AA2HeartBallReceptacleActor::OnBoxBeginOverlap);
	}
	else
	{
		BoxComponent->OnComponentBeginOverlap.AddUniqueDynamic(this, &AA2HeartBallReceptacleActor::OnBoxBeginOverlap);
		BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		BoxComponent->SetGenerateOverlapEvents(true);
	}
}
