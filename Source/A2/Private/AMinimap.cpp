// @reconstructed
// NOTE: Done: the 3 UFUNCTIONs (OnOverlapBegin 0x1453f08a0, OnOverlapEnd 0x1453f0c70, SetPlayersHidden 0x1453f5780).
// NOTE: Left: ctor/BeginPlay/Tick. There's no decomp\virtuals file, and the vtable found via the InternalConstructor
// NOTE:   (0x1484fbc88) doesn't line up with AActor's, so the overrides weren't located. TODO(ida) the pool helper
// NOTE:   0x1453D2820(World, Count, TArray<AActor*>*, TSubclassOf<AActor>*): resizes an actor pool (called with 0 = clear).
// NOTE: Finding: OnOverlapEnd passes BallRendererBP for the PlayerRenderers pool too (shipping behaviour, kept).
#include "AMinimap.h"
#include "GameFramework/Pawn.h"
#include "Components/PrimitiveComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"

// 0x1453D2820: grows Pool to Count actors (spawned from Class at the origin with default spawn parameters) or shrinks it,
// destroying from the back. Does nothing unless Class is a valid AActor subclass.
static void ResizeActorPool(UWorld* World, int32 Count, TArray<TObjectPtr<AActor>>& Pool, const TSubclassOf<AActor>& Class)
{
	if (Class == nullptr || !Class->IsChildOf(AActor::StaticClass()))
	{
		return;
	}
	const int32 Num = Pool.Num();
	if (Num < Count)
	{
		for (int32 i = Count - Num; i > 0; --i)
		{
			FActorSpawnParameters SpawnParams;
			AActor* Spawned = World->SpawnActor(Class, nullptr, nullptr, SpawnParams);
			Pool.Add(Spawned);
		}
	}
	else if (Num > Count)
	{
		for (int32 Index = Num - 1; Index >= Count; --Index)
		{
			Pool[Index]->Destroy();
			Pool.RemoveAt(Index);
		}
	}
}

// 0x1453d6fa0
AMinimap::AMinimap(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bShowBalls = true;
	bRegionOnly = false;
	EntityScale = 1.f;
	bShowReplays = false;
	PrimaryActorTick.bCanEverTick = true;
}

// slot 114, 0x1453de180
void AMinimap::BeginPlay()
{
	Super::BeginPlay();

	// Shipping calls this without a null check.
	GetComponentByClass<UStaticMeshComponent>()->SetCullDistance(2000.f);

	if (UBoxComponent* Box = GetComponentByClass<UBoxComponent>())
	{
		Box->OnComponentBeginOverlap.AddDynamic(this, &AMinimap::OnOverlapBegin);
		Box->OnComponentEndOverlap.AddDynamic(this, &AMinimap::OnOverlapEnd);
	}

	SetActorTickEnabled(false);
	for (AActor* PlayerRenderer : PlayerRenderers)
	{
		PlayerRenderer->SetActorHiddenInGame(true);
	}
}

// slot 158, 0x1453f9150
void AMinimap::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_ListenServer)
	{
		// TODO(ida 0x1453f67a0): the minimap update helper (positions/pools the player and ball renderers).
	}
}

// native thunk 0x14532c680, impl 0x1453f08a0
void AMinimap::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (APawn* Pawn = Cast<APawn>(OtherActor))
	{
		if (Pawn->IsLocallyControlled() && OtherComp == Pawn->GetRootComponent())
		{
			SetActorTickEnabled(true);
			SetPlayersHidden(false);
		}
	}
}

// native thunk 0x14532cb10, impl 0x1453f0c70
void AMinimap::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (APawn* Pawn = Cast<APawn>(OtherActor))
	{
		if (Pawn->IsLocallyControlled() && OtherComp == Pawn->GetRootComponent())
		{
			SetActorTickEnabled(false);
			SetPlayersHidden(true);
			ResizeActorPool(GetWorld(), 0, BallRenderers, BallRendererBP);
			ResizeActorPool(GetWorld(), 0, PlayerRenderers, BallRendererBP);
		}
	}
}

// native thunk 0x14532d310, impl 0x1453f5780
void AMinimap::SetPlayersHidden(bool bHidePlayers)
{
	for (AActor* PlayerRenderer : PlayerRenderers)
	{
		PlayerRenderer->SetActorHiddenInGame(bHidePlayers);
	}
}
