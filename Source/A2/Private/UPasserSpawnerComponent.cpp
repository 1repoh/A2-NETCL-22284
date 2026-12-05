// @reconstructed
// NOTE: done: OverlapBegin (0x1453b29a0), OverlapEnd (0x1453b2d10), ReachBegin (0x1453b41d0), ReachEnd (0x1453b4350).
// NOTE: Each one enables component tick (slot 123, SetComponentTickEnabled) from the zone flags at +0x491..+0x495.
// NOTE: Disc player = AVRPawn::GetPlayerByID(World, Disc->GetLastHitPlayerID()), or AVRPawn::GetLocalPlayer(World) when the ID is -1.
// NOTE: left: ctor (0x14538bf20), BeginPlay (0x145395980, 0x483: binds the four handlers to CatchCollider/ReachCollider and spawns the
// NOTE: passer from PlayerRendererClass), TickComponent (0x1453c90b0, 0xb15: interpolates the caught/reached disc to the passer at
// NOTE: InterpSpeed and passes it back), ULuauBehavior slot 199 (0x145391110, a 5-byte thunk) and BindLuauClasses (0x145397390, TODO(luau)).
// NOTE: Shipping does not null-check the disc when only a UBallComponent matched; the null check here is added.
#include "UPasserSpawnerComponent.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "UBallComponent.h"

UPasserSpawnerComponent::UPasserSpawnerComponent()
{
	// TODO(ida 0x14538bf20): ILuauPlugin bookkeeping and the reflected defaults
}

void UPasserSpawnerComponent::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x145395980): see NOTE.
}

void UPasserSpawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// TODO(ida 0x1453c90b0): see NOTE.
}

AVRPawn* UPasserSpawnerComponent::ResolveDiscPlayer(ADiscEntity* Disc) const
{
	const int32 PlayerID = Disc->GetLastHitPlayerID(); // 0x145370c10
	return PlayerID == -1 ? AVRPawn::GetLocalPlayer(GetWorld()) : AVRPawn::GetPlayerByID(GetWorld(), PlayerID);
}

void UPasserSpawnerComponent::UpdateTickEnabled()
{
	SetComponentTickEnabled(bReachPending || bCatchPending || bDiscHeldInZone);
}

// native thunk 0x1453305e0, impl 0x145397390
void UPasserSpawnerComponent::BindLuauClasses(ULuauVM* LuauVM)
{
	// TODO(luau)
}

// native thunk 0x145331ab0, impl 0x1453b29a0
void UPasserSpawnerComponent::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!SpawnedPasser)
	{
		return;
	}
	UBallComponent* Ball = OtherActor->FindComponentByClass<UBallComponent>();
	if (Ball)
	{
		Ball->inGoal = true;
	}
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!Disc)
	{
		return;
	}
	if (AVRPawn* Player = ResolveDiscPlayer(Disc))
	{
		GeneralDisc = Disc;
		GeneralPlayer = Player;
		bDiscBeingHeld = Disc->IsBeingHeld(); // 0x145370be0
		if (bDiscBeingHeld || bCatchPending)
		{
			bDiscHeldInZone = true;
		}
		else
		{
			PassingPlayer = Player;
			CaughtDisc = Disc;
			bCatchPending = true;
		}
		UpdateTickEnabled();
	}
}

// native thunk 0x145331f70, impl 0x1453b2d10
void UPasserSpawnerComponent::OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!SpawnedPasser)
	{
		return;
	}
	if (UBallComponent* Ball = OtherActor->FindComponentByClass<UBallComponent>())
	{
		Ball->inGoal = false;
		PassingPlayer = nullptr;
		CaughtDisc = nullptr;
		bCatchPending = false;
		SetComponentTickEnabled(bReachPending || bDiscHeldInZone);
	}
}

// native thunk 0x1453322c0, impl 0x1453b41d0
void UPasserSpawnerComponent::ReachBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	if (!SpawnedPasser)
	{
		return;
	}
	UBallComponent* Ball = OtherActor->FindComponentByClass<UBallComponent>();
	if (Ball)
	{
		Ball->inGoal = true;
	}
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!Disc)
	{
		return;
	}
	if (AVRPawn* Player = ResolveDiscPlayer(Disc))
	{
		GeneralDisc = Disc;
		GeneralPlayer = Player;
		bDiscBeingHeld = Disc->IsBeingHeld();
		if (bDiscBeingHeld)
		{
			bDiscHeldInZone = true;
		}
		else
		{
			bReachPending = true;
			bReachActive = true;
			PassingPlayer = Player;
			ReachDisc = Disc;
		}
		UpdateTickEnabled();
	}
}

// native thunk 0x145332520, impl 0x1453b4350
void UPasserSpawnerComponent::ReachEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!SpawnedPasser)
	{
		return;
	}
	bReachPending = false;
	bReachActive = false;
	bDiscHeldInZone = false;
	SetComponentTickEnabled(bCatchPending);
}
