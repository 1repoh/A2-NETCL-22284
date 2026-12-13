// @reconstructed
// NOTE: ctor 0x145453860, BeginPlay 0x14545ae30 (gate box binding), OnGateBoxBeginOverlap (broadcasts OnGateBoxBeginOverlapPawn for valid AVRPawn overlaps).
#include "AA2QuestGateActor.h"
#include "Components/BoxComponent.h"
#include "AVRPawn.h"

// native thunk 0x1452f6000, impl 0x14546fff0
void AA2QuestGateActor::OnGateBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor != nullptr)
	{
		AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
		if (Pawn != nullptr && IsValid(Pawn))
		{
			OnGateBoxBeginOverlapPawn.Broadcast(Pawn);
		}
	}
}

// 0x145453860
AA2QuestGateActor::AA2QuestGateActor()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~6
	PrimaryActorTick.bStartWithTickEnabled = false;
	bFireEventOnClientNotServer = true; // +0x2A8
	GateBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("GateBox")); // +0x2B0
	RootComponent = GateBoxComponent;
	RootComponent->SetMobility(EComponentMobility::Static); // vtable +0x5A8
}

// slot 114, 0x14545ae30: the gate box reports pawns on clients/listen/standalone (bFireEventOnClientNotServer) or on the authority;
// everywhere else its overlap events are turned off
void AA2QuestGateActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1434f65a0
	bool bBind;
	if (bFireEventOnClientNotServer) // +0x2A8
	{
		bBind = GetNetMode() != NM_DedicatedServer; // 0x14350b680: Standalone / ListenServer / Client
	}
	else
	{
		bBind = GetLocalRole() == ROLE_Authority; // +0x158 == 3
	}
	if (GateBoxComponent == nullptr)
	{
		return;
	}
	if (bBind)
	{
		GateBoxComponent->OnComponentBeginOverlap.AddUniqueDynamic(this, &AA2QuestGateActor::OnGateBoxBeginOverlap);
	}
	else
	{
		GateBoxComponent->SetGenerateOverlapEvents(false);
	}
}
