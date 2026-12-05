// @reconstructed
// NOTE: Done: ctor 0x1453d4520, BeginPlay 0x1453dca40, OnConstruction 0x1453f03a0, helpers 0x1453e2350 (GatherRecoveryNavNodes)
// NOTE:   and 0x1453e9e00 (SpawnRecoveryNavNode). Source: decomp\virtuals + uncached j3.c (bin2 #4), data refs checked with pedis.
// NOTE: Left: the 8 non-reflected bytes at +0x2B0 (no reader found; the dtor only frees RecoveryNavNodes).
// NOTE: Sweep = sphere r=60, ECC_WorldStatic (0), FQuat::Identity, default response params; a node is kept when the sweep
// NOTE:   from this spot to the node does NOT block (shipping tests FHitResult::bBlockingHit in memory, not the return value).
#include "AA2OutOfBoundsRecoverySpot.h"
#include "AA2RecoveryNavNode.h"
#include "UA2RecoveryPathVisualizerComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

AA2OutOfBoundsRecoverySpot::AA2OutOfBoundsRecoverySpot(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;

	TeleportDestinationComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("TeleportDestination"));
	SetRootComponent(TeleportDestinationComponent);
	TeleportDestinationComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TeleportDestinationComponent->SetCollisionResponseToAllChannels(ECR_Ignore);

	TowBotDestinationComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("TowBotDestination"));
	TowBotDestinationComponent->SetupAttachment(TeleportDestinationComponent);
	TowBotDestinationComponent->ArrowLength = 300.f;
	TowBotDestinationComponent->SetRelativeRotation(FRotator(90.0, 0.0, 0.0));

	RecoveryPathVisualizer = CreateDefaultSubobject<UA2RecoveryPathVisualizerComponent>(TEXT("RecoveryPathVisualizer"));
}

// slot 114, 0x1453dca40
void AA2OutOfBoundsRecoverySpot::BeginPlay()
{
	Super::BeginPlay();
	GatherRecoveryNavNodes();
	SpawnRecoveryNavNode();
}

// slot 190, 0x1453f03a0 (shipping does not call Super: AActor::OnConstruction is empty)
void AA2OutOfBoundsRecoverySpot::OnConstruction(const FTransform& Transform)
{
	GatherRecoveryNavNodes();
}

// 0x1453e2350
void AA2OutOfBoundsRecoverySpot::GatherRecoveryNavNodes()
{
	RecoveryNavNodes.Empty();

	TArray<AActor*> NavNodeActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AA2RecoveryNavNode::StaticClass(), NavNodeActors);

	for (AActor* NavNodeActor : NavNodeActors)
	{
		const float Distance = FVector::Distance(GetActorLocation(), NavNodeActor->GetActorLocation());
		if (Distance <= 20000.f)
		{
			FHitResult Hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			Params.AddIgnoredActor(NavNodeActor);

			GetWorld()->SweepSingleByChannel(Hit, GetActorLocation(), NavNodeActor->GetActorLocation(), FQuat::Identity,
				ECC_WorldStatic, FCollisionShape::MakeSphere(60.f), Params);
			if (!Hit.bBlockingHit)
			{
				RecoveryNavNodes.Add(Cast<AA2RecoveryNavNode>(NavNodeActor));
			}
		}
	}
}

// 0x1453e9e00
void AA2OutOfBoundsRecoverySpot::SpawnRecoveryNavNode()
{
	FHitResult Hit;
	FCollisionQueryParams Params;

	const FVector Start = GetActorLocation();
	const FVector End = Start + GetActorUpVector() * 2000.0;
	GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic, Params);

	FVector SpawnLocation;
	if (Hit.bBlockingHit)
	{
		SpawnLocation = GetActorLocation() + GetActorUpVector() * Hit.Distance * 0.5;
	}
	else
	{
		SpawnLocation = Hit.TraceEnd;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	AActor* SpawnedNode = GetWorld()->SpawnActor(AA2RecoveryNavNode::StaticClass(), &SpawnLocation, &FRotator::ZeroRotator, SpawnParams);
	if (SpawnedNode)
	{
		RecoveryNavNodes.Add(Cast<AA2RecoveryNavNode>(SpawnedNode));
	}
}
