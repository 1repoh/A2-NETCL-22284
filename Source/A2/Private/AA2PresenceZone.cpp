// @reconstructed
// NOTE: Complete: ctor (0x1453d46c0, default ctor via ictor 0x1452f3a30), BeginPlay (slot 114, 0x1453dca70),
// NOTE:   OnOverlapBegin (0x1453f07d0), OnOverlapEnd (0x1453f0930). Real vtable 0x14849ee58 (only slots 0/114 differ from AActor).
// NOTE: Findings: Bounds ShapeColor = FColor(169,7,228) (0x14735cc14), LineThickness 10 via SetLineThickness (0x1437ee970);
// NOTE:   Volume = box extents product * 0.125 from GetComponentsBoundingBox (AActor slot +0x628).
#include "AA2PresenceZone.h"
#include "AAxPlayerState.h"
#include "AVRPlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/PrimitiveComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"

// shipping 0x1453d46c0
AA2PresenceZone::AA2PresenceZone()
{
	ZoneName = TEXT("Space");
	PrimaryActorTick.bCanEverTick = false;
	Volume = 0.f;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(Root);
	RootComponent->SetMobility(EComponentMobility::Static);

	Bounds = CreateDefaultSubobject<UBoxComponent>(TEXT("Module Bounds"));
	Bounds->SetMobility(EComponentMobility::Static);
	Bounds->SetupAttachment(Root);
	Bounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Bounds->ShapeColor = FColor(169, 7, 228, 255);
	Bounds->SetLineThickness(10.0f);
	Bounds->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), true);
	Bounds->SetHiddenInGame(true);
}

// slot 114, shipping 0x1453dca70
void AA2PresenceZone::BeginPlay()
{
	Super::BeginPlay();

	Bounds->OnComponentBeginOverlap.AddUniqueDynamic(this, &AA2PresenceZone::OnOverlapBegin);
	Bounds->OnComponentEndOverlap.AddUniqueDynamic(this, &AA2PresenceZone::OnOverlapEnd);

	const FBox Box = GetComponentsBoundingBox(false, false);
	Volume = static_cast<float>((Box.Max.Y - Box.Min.Y) * (Box.Max.X - Box.Min.X) * ((Box.Max.Z - Box.Min.Z) * 0.125));
}

// native thunk 0x1452f6560
// impl 0x1453f07d0
void AA2PresenceZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || !OtherComp)
	{
		return;
	}
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn || OtherComp != Pawn->GetRootComponent())
	{
		return;
	}
	AVRPlayerController* PC = Cast<AVRPlayerController>(Pawn->GetController());
	if (!PC)
	{
		return;
	}
	if (AAxPlayerState* PlayerState = Cast<AAxPlayerState>(PC->PlayerState))
	{
		PlayerState->SetPresenceString(ZoneName);
	}
}

// native thunk 0x1452f67c0
// impl 0x1453f0930
void AA2PresenceZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor || !OtherComp)
	{
		return;
	}
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn)
	{
		return;
	}
	AVRPlayerController* PC = Cast<AVRPlayerController>(Pawn->GetController());
	if (OtherComp != Pawn->GetRootComponent() || !PC)
	{
		return;
	}
	AAxPlayerState* PlayerState = Cast<AAxPlayerState>(PC->PlayerState);
	if (!PlayerState)
	{
		return;
	}

	TArray<AActor*> OverlappingZones;
	OtherActor->GetOverlappingActors(OverlappingZones, AA2PresenceZone::StaticClass());
	if (OverlappingZones.Num() == 0)
	{
		PlayerState->SetPresenceString(FString("Space"));
		return;
	}
	if (OverlappingZones.Num() == 1)
	{
		AA2PresenceZone* OnlyZone = Cast<AA2PresenceZone>(OverlappingZones[0]);
		if (OnlyZone == this)
		{
			PlayerState->SetPresenceString(FString("Space"));
		}
		else
		{
			PlayerState->SetPresenceString(OnlyZone->ZoneName);
		}
		return;
	}

	// Pick the smallest other zone the player is still inside.
	AA2PresenceZone* BestZone = Cast<AA2PresenceZone>(OverlappingZones[0]);
	for (AActor* Actor : OverlappingZones)
	{
		AA2PresenceZone* Zone = Cast<AA2PresenceZone>(Actor);
		if (BestZone->Volume > Zone->Volume && Zone != this)
		{
			BestZone = Zone;
		}
	}
	if (IsValid(BestZone))
	{
		PlayerState->SetPresenceString(BestZone->ZoneName);
	}
}
