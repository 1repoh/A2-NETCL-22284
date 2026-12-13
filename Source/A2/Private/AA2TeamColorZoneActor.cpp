// @reconstructed
// NOTE: done: ctor (0x1453d5240), BeginPlay (slot 114, 0x1453dcfd0), all 6 native UFUNCTIONs (SetPlayerColor impl 0x1453f5680,
// NOTE: PawnLeftTeamBounds 0x1453f1e90, Team1..4ButtonHitOnClient 0x1453f8a10/af0/bd0/cb0 -> team index 0..3).
// NOTE: Button colors: Team1 Red, Team2 Blue, Team3 Green, Team4 Yellow (FColor constants). The team color passed is
// NOTE: {Primary = Secondary = TeamNColor, TeamLogoIndex 0, TeamName "NoPreference", TeamRowId None}.
// NOTE: 0x1437a66a0 = UPrimitiveComponent::SetCullDistance. The rest of BeginPlay after the five overlap binds (0x1453dd38a) is
// NOTE: the end of the function; the code after it belongs to the next function.
#include "AA2TeamColorZoneActor.h"
#include "AVRPawn.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

namespace
{
	FTeamColor MakeZoneTeamColor(const FColor& Color)
	{
		FTeamColor TeamColor;
		TeamColor.Primary = Color;
		TeamColor.Secondary = Color;
		TeamColor.TeamLogoIndex = 0;
		TeamColor.TeamName = FName("NoPreference");
		TeamColor.TeamRowId = NAME_None;
		return TeamColor;
	}
}

// ctor 0x1453d5240
AA2TeamColorZoneActor::AA2TeamColorZoneActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	LastTimeUsed = 0.f;
	CooldownBetweenUses = 0.f;
	bPawnHadColorsSet = false;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	SetRootComponent(RootScene);
	RootScene->SetMobility(EComponentMobility::Static);

	RootMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RootMesh"));
	RootMesh->SetupAttachment(RootScene);
	RootMesh->SetCollisionProfileName(FName("BlockAll"), false);
	RootMesh->SetCullDistance(2500.f);
	RootMesh->SetMobility(EComponentMobility::Static);

	TObjectPtr<UStaticMeshComponent>* Buttons[] = { &Team1Button, &Team2Button, &Team3Button, &Team4Button };
	const TCHAR* ButtonNames[] = { TEXT("Team1Button"), TEXT("Team2Button"), TEXT("Team3Button"), TEXT("Team4Button") };
	for (int32 Index = 0; Index < 4; ++Index)
	{
		UStaticMeshComponent* Button = CreateDefaultSubobject<UStaticMeshComponent>(ButtonNames[Index]);
		*Buttons[Index] = Button;
		Button->SetupAttachment(RootScene);
		Button->SetCollisionProfileName(FName("OverlapOnlyPawn"), false);
		Button->SetGenerateOverlapEvents(true);
		Button->SetCullDistance(500.f);
		Button->SetMobility(EComponentMobility::Static);
	}

	TeamBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("TeamBounds"));
	TeamBounds->SetupAttachment(RootScene);
	TeamBounds->SetCollisionProfileName(FName("OverlapOnlyPawn"), false);
	TeamBounds->SetGenerateOverlapEvents(true);
	TeamBounds->SetMobility(EComponentMobility::Static);

	Team1Color = FColor::Red;
	Team2Color = FColor::Blue;
	Team3Color = FColor::Green;
	Team4Color = FColor::Yellow;
}

// slot 114, 0x1453dcfd0
void AA2TeamColorZoneActor::BeginPlay()
{
	Super::BeginPlay();
	GetWorld();
	CooldownBetweenUses = 1.f;
	Team1Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::Team1ButtonHitOnClient);
	Team2Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::Team2ButtonHitOnClient);
	Team3Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::Team3ButtonHitOnClient);
	Team4Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::Team4ButtonHitOnClient);
	TeamBounds->OnComponentEndOverlap.AddDynamic(this, &AA2TeamColorZoneActor::PawnLeftTeamBounds);
}

// native thunk 0x1453043c0, impl 0x1453f1e90
void AA2TeamColorZoneActor::PawnLeftTeamBounds(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!bPawnHadColorsSet)
	{
		return;
	}
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		LocalPawn->ClearTeam();
		bPawnHadColorsSet = false;
		EmitLockSoundAtLocation(LocalPawn->GetActorLocation());
	}
}

// native thunk 0x1453047e0, impl 0x1453f5680
void AA2TeamColorZoneActor::SetPlayerColor(AVRPawn* Pawn, const FTeamColor& TeamColor, const int8 TeamIndex)
{
	const double Now = GetWorld()->TimeSeconds;
	if ((float)(Now - LastTimeUsed) > CooldownBetweenUses)
	{
		LastTimeUsed = Now;
		bPawnHadColorsSet = true;
		Pawn->SetColorAndTeamIndex(TeamColor, TeamIndex);
		EmitLockSoundAtLocation(GetActorLocation());
	}
}

// native thunk 0x145304d30, impl 0x1453f8a10
void AA2TeamColorZoneActor::Team1ButtonHitOnClient(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team1Color), 0);
	}
}

// native thunk 0x145304f90, impl 0x1453f8af0
void AA2TeamColorZoneActor::Team2ButtonHitOnClient(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team2Color), 1);
	}
}

// native thunk 0x1453051f0, impl 0x1453f8bd0
void AA2TeamColorZoneActor::Team3ButtonHitOnClient(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team3Color), 2);
	}
}

// native thunk 0x145305450, impl 0x1453f8cb0
void AA2TeamColorZoneActor::Team4ButtonHitOnClient(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team4Color), 3);
	}
}
