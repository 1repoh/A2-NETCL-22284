// @reconstructed
// NOTE: Done: the 3 UFUNCTIONs (OnOverlapBegin 0x1453f08a0, OnOverlapEnd 0x1453f0c70, SetPlayersHidden 0x1453f5780).
// NOTE: ctor/BeginPlay/Tick done; Tick runs UpdateMinimap 0x1453f67a0 off listen servers (replay frames -> pooled renderers via
// NOTE:   ResizeActorPool 0x1453D2820).
// NOTE: Finding: OnOverlapEnd passes BallRendererBP for the PlayerRenderers pool too (shipping behaviour, kept).
#include "AMinimap.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UA2ReplaySystem.h"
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
		UpdateMinimap(); // 0x1453f67a0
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

namespace
{
	// region space: the point relative to RegionCenter, rotated by the inverse of RegionOrientation
	FVector ToRegionSpace(const FVector& Point, const FVector& Center, const FQuat& Orientation)
	{
		return Orientation.Inverse().RotateVector(Point - Center);
	}

	// the actor's transform applied to a region-space point (rotation, scale, translation)
	FVector FromRegionSpace(const AActor* Actor, const FVector& Local)
	{
		const USceneComponent* Root = Actor->GetRootComponent();
		if (Root == nullptr)
		{
			return Local;
		}
		const FTransform& Transform = Root->GetComponentTransform();
		return Transform.GetLocation() + Transform.GetRotation().RotateVector(Local * Transform.GetScale3D());
	}
}

// 0x1453f67a0
void AMinimap::UpdateMinimap()
{
	UA2ReplaySystem* Replay = GetWorld() != nullptr ? GetWorld()->GetSubsystem<UA2ReplaySystem>() : nullptr; // 0x145358580
	if (Replay == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AMinimap: no replay system"));
		return;
	}
	TArray<FReplayFrame> Frames;
	if (bShowReplays) // +0x33C
	{
		if (!Replay->GetAllFrames(Frames, true, true)) // 0x145466080
		{
			UE_LOG(LogTemp, Warning, TEXT("AMinimap: could not read the replay frames"));
			return;
		}
	}
	else
	{
		Replay->GetLiveFrame(LiveFrame); // 0x145465700 into +0x340
		Frames.Add(LiveFrame);
	}
	if (PlayerRendererBP == nullptr) // +0x328
	{
		UE_LOG(LogTemp, Warning, TEXT("AMinimap: no player renderer class"));
		return;
	}
	const FVector Scale = (GetRootComponent() != nullptr ? GetRootComponent()->GetComponentScale() : FVector::OneVector) * (double)EntityScale; // +0x338
	auto InRegion = [this](const FVector& Local)
	{
		return !bRegionOnly || (FMath::Abs(Local.X) < RegionSize.X && FMath::Abs(Local.Y) < RegionSize.Y && FMath::Abs(Local.Z) < RegionSize.Z); // +0x299, +0x2E0
	};

	// players
	TArray<FVector> PlayerPositions;
	TArray<FQuat> PlayerRotations;
	TArray<FColor> PlayerColors;
	if (Replay->GetAllFrames(Frames, true, true))
	{
		for (const FReplayFrame& Frame : Frames)
		{
			for (const FReplayPlayer& Player : Frame.Players)
			{
				const FVector Local = ToRegionSpace(Player.Head.Position, RegionCenter, RegionOrientation); // +0x60, +0x2A0 / +0x2C0
				if (InRegion(Local))
				{
					PlayerPositions.Add(Local);
					PlayerRotations.Add(RegionOrientation.Inverse() * Player.Head.Rotation); // +0x80
					PlayerColors.Add(Player.RoleColor); // +0x208
				}
			}
		}
	}
	ResizeActorPool(GetWorld(), PlayerPositions.Num(), PlayerRenderers, PlayerRendererBP); // 0x1453d2820, +0x2F8
	PlayerMaterials.SetNumZeroed(PlayerPositions.Num()); // +0x308
	for (int32 Index = 0; Index < PlayerPositions.Num(); ++Index)
	{
		AActor* Renderer = PlayerRenderers[Index];
		if (Renderer == nullptr)
		{
			continue;
		}
		Renderer->SetActorLocationAndRotation(FromRegionSpace(this, PlayerPositions[Index]), PlayerRotations[Index], false, nullptr, ETeleportType::None); // 0x14351aa70
		Renderer->SetActorScale3D(Scale); // 0x14351b830
		if (UStaticMeshComponent* Mesh = Renderer->FindComponentByClass<UStaticMeshComponent>())
		{
			if (PlayerMaterials[Index] == nullptr)
			{
				PlayerMaterials[Index] = UMaterialInstanceDynamic::Create(Mesh->GetMaterial(0), Mesh); // 0x143823820 / 0x145b161e0
			}
			PlayerMaterials[Index]->SetVectorParameterValue(FName("Emissive Color"), FLinearColor(PlayerColors[Index])); // 0x145b283d0
			Mesh->SetMaterial(0, PlayerMaterials[Index]); // vtable +0x668
		}
	}

	// balls
	if (BallRendererBP == nullptr || !bShowBalls) // +0x330, +0x298
	{
		return;
	}
	TArray<FVector> BallPositions;
	for (const FReplayFrame& Frame : Frames)
	{
		for (const FReplayBall& Ball : Frame.Balls) // stride 0x70
		{
			const FVector Local = ToRegionSpace(Ball.Transform.Position, RegionCenter, RegionOrientation);
			if (InRegion(Local))
			{
				BallPositions.Add(Local);
			}
		}
	}
	ResizeActorPool(GetWorld(), BallPositions.Num(), BallRenderers, BallRendererBP); // +0x318
	for (int32 Index = 0; Index < BallPositions.Num(); ++Index)
	{
		if (AActor* Renderer = BallRenderers[Index])
		{
			Renderer->SetActorLocation(FromRegionSpace(this, BallPositions[Index]), false, nullptr, ETeleportType::None); // 0x14351a8c0
			Renderer->SetActorScale3D(Scale);
		}
	}
}
