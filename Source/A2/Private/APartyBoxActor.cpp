// @reconstructed
// NOTE: done: ctor (0x14540b9d0), GetLifetimeReplicatedProps (0x145425480), BeginPlay (slot 114, 0x145417050), all 5 UFUNCTIONs.
// NOTE: Real vtable 0x14850b710 (vtables.json has no entry): overrides only dtor, GetLifetimeReplicatedProps,
// NOTE: ValidateGeneratedRepEnums, BeginPlay.
// NOTE: The server-side membership lists use NetMode == 2 (NM_ListenServer) in shipping, as written here; on other net modes
// NOTE: only the outline material changes. Logs are LogTemp Warning (PartyBoxActor.cpp:118 / :146).
// NOTE: The ctor clears AActor bit +0x65/0x20 (bAsyncPhysicsTickEnabled in the shipping layout; default false, not written here).
#include "APartyBoxActor.h"
#include "Net/UnrealNetwork.h"
#include "AVRPawn.h"
#include "UAxTextRenderComponent.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerState.h"
#include "Materials/MaterialInstance.h"

// ctor 0x14540b9d0
APartyBoxActor::APartyBoxActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	LastButtonReleaseTime = 0.0;
	bLocalButtonPressed = false;
	ButtonCooldown = 1.0;

	MyRootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = MyRootComponent;
	SetTickGroup(TG_PostPhysics);
}

// slot 62, 0x145425480
void APartyBoxActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(APartyBoxActor, ImpactedPawns);
}

// slot 114, 0x145417050
void APartyBoxActor::BeginPlay()
{
	Super::BeginPlay();

	Button->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	OnActorBeginOverlap.AddDynamic(this, &APartyBoxActor::OnOverlapBegin);
	OnActorEndOverlap.AddDynamic(this, &APartyBoxActor::OnOverlapEnd);

	if (GetWorld() && GetWorld()->GetNetMode() == NM_Client)
	{
		Button->SetGenerateOverlapEvents(true);
		Button->OnComponentBeginOverlap.AddDynamic(this, &APartyBoxActor::OnLocalButtonBeginOverlap);
		Button->OnComponentEndOverlap.AddDynamic(this, &APartyBoxActor::OnLocalButtonEndOverlap);
	}
}

// native thunk 0x1453312d0, impl 0x145435110
void APartyBoxActor::OnLocalButtonBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsValid(Pawn) && Pawn->IsLocallyControlled() && !bLocalButtonPressed
		&& GetWorld()->TimeSeconds - LastButtonReleaseTime >= ButtonCooldown)
	{
		Pawn->Server_ApplyParty(this);
		bLocalButtonPressed = true;
		Button->SetMaterial(0, ButtonPressedMaterial);
	}
}

// native thunk 0x145331530, impl 0x1454351d0
void APartyBoxActor::OnLocalButtonEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (bLocalButtonPressed)
	{
		bLocalButtonPressed = false;
		LastButtonReleaseTime = GetWorld()->TimeSeconds;
		Button->SetMaterial(0, ButtonNormalMaterial);
	}
}

// native thunk 0x145331760, impl 0x145436a00
void APartyBoxActor::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor == nullptr || OtherActor == this)
	{
		return;
	}
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!Pawn)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_ListenServer)
	{
		ImpactedPawns.AddUnique(Pawn);
	}
	else
	{
		BoxOutline->SetMaterial(0, OutlineActiveMaterial);
	}
	UE_LOG(LogTemp, Warning, TEXT("Pawn entered the party box. New count: %d"), ImpactedPawns.Num());
}

// native thunk 0x145331900, impl 0x145436bc0
void APartyBoxActor::OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor == nullptr || OtherActor == this)
	{
		return;
	}
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!Pawn)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_ListenServer)
	{
		if (ImpactedPawns.Contains(Pawn))
		{
			ImpactedPawns.Remove(Pawn);
		}
	}
	else
	{
		BoxOutline->SetMaterial(0, OutlineNormalMaterial);
	}
	UE_LOG(LogTemp, Warning, TEXT("Pawn left the party box. New count: %d"), ImpactedPawns.Num());
}

// native thunk 0x1453319d0, impl 0x1454379e0
void APartyBoxActor::OnRep_PlayerList()
{
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_ListenServer)
	{
		FString List;
		for (AVRPawn* Pawn : ImpactedPawns)
		{
			List += Pawn->GetPlayerState()->GetPlayerName() + TEXT("\n");
		}
		PlayerList->SetText(FText::FromString(List));
	}
}
