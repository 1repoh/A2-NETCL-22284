// @reconstructed
// NOTE: done: OverlapBegin (0x1453b29a0), OverlapEnd (0x1453b2d10), ReachBegin (0x1453b41d0), ReachEnd (0x1453b4350).
// NOTE: Each one enables component tick (slot 123, SetComponentTickEnabled) from the zone flags at +0x491..+0x495.
// NOTE: Disc player = AVRPawn::GetPlayerByID(World, Disc->GetLastHitPlayerID()), or AVRPawn::GetLocalPlayer(World) when the ID is -1.
// NOTE: Shipping does not null-check the disc when only a UBallComponent matched; the null check here is added.
#include "UPasserSpawnerComponent.h"
#include "A2LuauClasses.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "UBallComponent.h"
#include "UA2PlayerEntity.h"
#include "Components/SphereComponent.h"
#include "Kismet/KismetMathLibrary.h"

UPasserSpawnerComponent::UPasserSpawnerComponent()
{
	// ctor 0x14538bf20 (ULuauBehavior ctor 0x146720250 first)
	InterpSpeed = 20.f; // +0x478 = 0x41A00000
	bDiscHeldInZone = bDiscBeingHeld = bCatchPending = bReachPending = bReachActive = false; // +0x491..+0x495
	PrimaryComponentTick.bCanEverTick = true;           // +0x42 |= 2
	PrimaryComponentTick.bStartWithTickEnabled = false; // +0x42 &= ~4
	PassingPlayer = nullptr; // +0x4C0 / +0x4C8 zeroed
	SpawnedPasser = nullptr;
	ComponentName = FString("passerSpawner"); // +0x360
}

// 0x145395980: the "Catch" / "Reach" tagged child spheres get the overlap handlers
void UPasserSpawnerComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1446cc040
	TArray<USceneComponent*> Children;
	GetChildrenComponents(false, Children); // 0x14583b1e0
	for (USceneComponent* Child : Children)
	{
		if (Child == nullptr)
		{
			continue;
		}
		if (Child->ComponentHasTag(FName("Catch")))
		{
			CatchCollider = Cast<USphereComponent>(Child); // +0x480
		}
		else if (Child->ComponentHasTag(FName("Reach")))
		{
			ReachCollider = Cast<USphereComponent>(Child); // +0x488
		}
	}
	if (CatchCollider != nullptr && ReachCollider != nullptr)
	{
		CatchCollider->OnComponentBeginOverlap.AddUniqueDynamic(this, &UPasserSpawnerComponent::OverlapBegin);
		CatchCollider->OnComponentEndOverlap.AddUniqueDynamic(this, &UPasserSpawnerComponent::OverlapEnd);
		ReachCollider->OnComponentBeginOverlap.AddUniqueDynamic(this, &UPasserSpawnerComponent::ReachBegin);
		ReachCollider->OnComponentEndOverlap.AddUniqueDynamic(this, &UPasserSpawnerComponent::ReachEnd);
	}
}

// 0x1453c90b0
void UPasserSpawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// a disc thrown into reach: the passer turns toward it, and while the reach is fresh steps forward
	if (bReachPending && SpawnedPasser != nullptr && PassingPlayer != nullptr && ReachDisc != nullptr && !bCatchPending)
	{
		const FRotator Target = (ReachDisc->GetActorLocation() - SpawnedPasser->GetActorLocation()).Rotation();
		SpawnedPasser->SetActorRotation(UKismetMathLibrary::RInterpTo(SpawnedPasser->GetActorRotation(), Target, DeltaTime, InterpSpeed));
		if (bReachActive)
		{
			const FVector PasserLocation = SpawnedPasser->GetActorLocation();
			const FVector Forward = SpawnedPasser->GetActorForwardVector();
			SpawnedPasser->SetActorLocation(UKismetMathLibrary::VInterpTo(PasserLocation, PasserLocation + Forward * 2.0, DeltaTime, 100.f));
			SetWorldLocation(UKismetMathLibrary::VInterpTo(SpawnedPasser->GetActorLocation(), GetComponentLocation() + Forward * 2.0, DeltaTime, 100.f));
		}
	}
	// a caught disc: the passer faces the thrower and the disc is pushed 3 units away from the thrower, then the pass is done
	if (bCatchPending && SpawnedPasser != nullptr && PassingPlayer != nullptr && CaughtDisc != nullptr && PassingPlayer->entity != nullptr)
	{
		const FVector PlayerLocation = PassingPlayer->entity->GetLatestData().root.position; // entity +0x928
		const FRotator Target = (PlayerLocation - SpawnedPasser->GetActorLocation()).Rotation();
		SpawnedPasser->SetActorRotation(UKismetMathLibrary::RInterpTo(SpawnedPasser->GetActorRotation(), Target, DeltaTime, InterpSpeed));
		const FVector DiscLocation = CaughtDisc->GetActorLocation();
		const FVector Away = (DiscLocation - PlayerLocation).GetSafeNormal();
		CaughtDisc->SetActorLocation(UKismetMathLibrary::VInterpTo(DiscLocation, DiscLocation + Away * 3.0, DeltaTime, 100.f));
		bReachActive = false;
		UpdateTickEnabled(); // 0x14539ef30
	}
	// a held disc in the zone: once released, the zone it is in decides catch or reach
	if (bDiscHeldInZone && GeneralDisc != nullptr && GeneralPlayer != nullptr && !GeneralDisc->IsBeingHeld() && bDiscBeingHeld) // 0x145370be0
	{
		bool bTaken = false;
		if (CatchCollider->IsOverlappingActor(GeneralDisc))
		{
			PassingPlayer = GeneralPlayer;
			CaughtDisc = GeneralDisc;
			bCatchPending = true;
			bTaken = true;
		}
		else if (ReachCollider->IsOverlappingActor(GeneralDisc))
		{
			PassingPlayer = GeneralPlayer;
			ReachDisc = GeneralDisc;
			bTaken = true;
		}
		if (bTaken)
		{
			bReachPending = true;
			bReachActive = true;
		}
		bDiscBeingHeld = GeneralDisc->IsBeingHeld();
		UpdateTickEnabled();
	}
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
	// impl 0x145397390: _G.PasserSpawner, properties "caughtDisc" (+0x4A0) and "passingPlayer" (+0x4B0)
	if (lua_State* L = A2LuauClasses::StateOf(LuauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "PasserSpawner");
	}
	A2LuauClasses::ObjectProperty("caughtDisc", &UPasserSpawnerComponent::CaughtDisc);
	A2LuauClasses::ObjectProperty("passingPlayer", &UPasserSpawnerComponent::PassingPlayer);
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
