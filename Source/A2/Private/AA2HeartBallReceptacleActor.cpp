// @reconstructed
// NOTE: done: ctor (0x145453100), BeginPlay (0x14545ab40), OnBoxBeginOverlap (0x14546f2c0), SetLocked (0x1454831b0).
// NOTE: left: Tick (0x145486030), which interpolates the HeartBalls through EntrySocketName -> InsideSocketName under HeartBallsLock and
// NOTE: broadcasts OnHeartBallFinishedInterpolation; and GetActiveQuestIds (0x14468aa00, AAProgression; the result is checked with
// NOTE: Contains(RequiredActiveQuestID)).
// NOTE: Findings: 0x14351d440 = AActor::SetHidden (push-model dirty); 0x14536f310 = ADiscEntity::Freeze; UPrimitiveComponent vtable +0x730 =
// NOTE: SetCollisionEnabled, +0x738 = SetCollisionProfileName; USceneComponent +0x5a8 = SetMobility.
#include "AA2HeartBallReceptacleActor.h"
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

void AA2HeartBallReceptacleActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// TODO(ida 0x145486030): see NOTE
}

const TSet<FGuid>* AA2HeartBallReceptacleActor::GetActiveQuestIds(AVRPawn* Pawn)
{
	// TODO(ida 0x14468aa00)
	return nullptr;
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
