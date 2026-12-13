// @reconstructed
// NOTE: Done: ctor (0x1453d89e0), BeginPlay (0x1453e0940), TickComponent (0x145400580), UpdatePriorityProps (0x145405000, bin1 #5).
// NOTE: Findings: prop owners are ADiscEntity (+0x4F0 physicsSync, +0x149 bForceLODSimOff, +0x4C8 MovementComponent);
// NOTE:   0x145316780 / 0x145316800 = ADiscEntity::ResetMainBodyColor / SetMainBodyColor UHT callers (IDA names Event::dConfigs /
// NOTE:   UDataTableComponent::GetIndex_145316800 are folded/wrong); 0x14382e010 = FConvexVolume::IntersectSphere on UA2GameInstance::ViewFrustum.
// NOTE: Candidate sort 0x144cd5b70 verified from its partition loop: ascending DistanceSquared (closest first).
// NOTE: Uncertain: the ctor's 0x143729730(this, 0) writes byte +0x40 (taken as SetTickGroup(TG_PrePhysics)); the BeginPlay
// NOTE:   timer rate is taken as PropPriorityUpdateDelay (looping); the per-prop "+0x92 bit 3" test is taken as IsRegistered().
#include "UPropMovementManagerComponent.h"
#include "UPropMovementComponent.h"
#include "ADiscEntity.h"
#include "UA2PhysicsSync.h"
#include "UA2GameInstance.h"
#include "ConvexVolume.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "TimerManager.h"

// shipping 0x1453d89e0
UPropMovementManagerComponent::UPropMovementManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PropPriorityUpdateDelay = 0.5f;
	PriorityPropsMaxCount = 4;
	PriorityPropsMaxCheckedPerFrame = 20;
	bPriorityUpdatedThisFrame = false;
	PriorityScanIndex = 0;
	SetTickGroup(TG_PrePhysics);
	PriorityPropsTag = FName(TEXT("Ball"));
	bVisualizePriorityProps = false;
	ActivePriorityPropsColor = FLinearColor(1.0f, 0.0f, 1.0f, 1.0f);
}

// shipping 0x1453e0940
void UPropMovementManagerComponent::BeginPlay()
{
	Super::BeginPlay();
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client)
	{
		LocalPawn = GetWorld()->GetFirstPlayerController()->GetPawn();
		if (LocalPawn)
		{
			FTimerHandle Handle;
			GetOwner()->GetWorldTimerManager().SetTimer(Handle, this, &UPropMovementManagerComponent::UpdatePriorityProps, PropPriorityUpdateDelay, true);
		}
	}
}

// shipping 0x145400580
void UPropMovementManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bPriorityUpdatedThisFrame && PriorityScanIndex > 0)
	{
		UpdatePriorityProps();
	}
	bPriorityUpdatedThisFrame = false;

	for (int32 Index = 0; Index < PropMovementComponents.Num(); ++Index)
	{
		UPropMovementComponent* Prop = PropMovementComponents[Index];
		if (Prop && !Prop->IsComponentTickEnabled() && Prop->bTickWithSubsystem && Prop->IsRegistered())
		{
			Prop->TickComponent(DeltaTime, LEVELTICK_All, &Prop->PrimaryComponentTick);
		}
	}
}

// native thunk 0x145336290, impl 0x145405000
void UPropMovementManagerComponent::UpdatePriorityProps()
{
	if (LocalPawn == nullptr)
	{
		return;
	}
	const int32 ScanStart = PriorityScanIndex;
	const int32 ScanEnd = FMath::Min(ScanStart + PriorityPropsMaxCheckedPerFrame, PropMovementComponents.Num());
	bPriorityUpdatedThisFrame = true;
	const FVector PawnLocation = LocalPawn->GetActorLocation();

	// Every prop owner is an ADiscEntity in shipping (its physicsSync / MovementComponent are read without a type check).
	if (ScanStart == 0)
	{
		// Keep the current priority props as candidates, unless this client owns their simulation.
		for (UPropMovementComponent* Prop : PriorityProps)
		{
			if (Prop)
			{
				ADiscEntity* Disc = static_cast<ADiscEntity*>(Prop->GetOwner());
				if (Disc->physicsSync && !Disc->physicsSync->HasLocalAuthority())
				{
					PriorityCandidates.Add({ Disc, (float)FVector::DistSquared(Disc->GetActorLocation(), PawnLocation) });
				}
			}
		}
	}

	for (; PriorityScanIndex < ScanEnd; ++PriorityScanIndex)
	{
		ADiscEntity* Disc = static_cast<ADiscEntity*>(PropMovementComponents[PriorityScanIndex]->GetOwner());
		if (Disc->ActorHasTag(PriorityPropsTag) && !Disc->physicsSync->HasLocalAuthority() && Disc->physicsSync->bForceLODSimOff)
		{
			PriorityCandidates.Add({ Disc, (float)FVector::DistSquared(Disc->GetActorLocation(), PawnLocation) });
		}
	}

	if (PriorityScanIndex < PropMovementComponents.Num())
	{
		return;
	}
	PriorityScanIndex = 0;

	// Demote the previous priority props.
	for (UPropMovementComponent* Prop : PriorityProps)
	{
		if (Prop)
		{
			if (ADiscEntity* Disc = Cast<ADiscEntity>(Prop->GetOwner()))
			{
				Disc->physicsSync->bForceLODSimOff = true;
				if (bVisualizePriorityProps)
				{
					Disc->ResetMainBodyColor(); // UHT caller 0x145316780
				}
			}
		}
	}
	PriorityProps.Reset(PriorityPropsMaxCount);

	// 0x144cd5b70 = Algo::IntroSort over the 16-byte candidates. Partition at 0x144cd5c59/0x144cd5c6e: `comiss [Min+8], [Pivot+8]; jbe`
	// and `comiss [Pivot+8], [Max+8]; jbe`, i.e. Predicate(A, B) = A.DistanceSquared (+0x8, float) < B.DistanceSquared: ascending.
	PriorityCandidates.Sort([](const FPriorityCandidate& A, const FPriorityCandidate& B) { return A.DistanceSquared < B.DistanceSquared; });

	UWorld* World = GetWorld();
	UA2GameInstance* GameInstance = World ? Cast<UA2GameInstance>(World->GetGameInstance()) : nullptr;
	int32 NumPromoted = 0;
	for (const FPriorityCandidate& Candidate : PriorityCandidates)
	{
		if (NumPromoted >= PriorityPropsMaxCount)
		{
			break;
		}
		// 0x14382e010 = FConvexVolume::IntersectSphere (radius 0) on the game instance's cached view frustum (shipping: no null check).
		if (GameInstance->ViewFrustum.IntersectSphere(Candidate.Actor->GetActorLocation(), 0.f))
		{
			ADiscEntity* Disc = static_cast<ADiscEntity*>(Candidate.Actor);
			Disc->physicsSync->bForceLODSimOff = false;
			PriorityProps.Add(Disc->MovementComponent);
			if (bVisualizePriorityProps)
			{
				Disc->SetMainBodyColor(ActivePriorityPropsColor); // UHT caller 0x145316800
			}
			++NumPromoted;
		}
	}
	PriorityCandidates.Reset();
}
