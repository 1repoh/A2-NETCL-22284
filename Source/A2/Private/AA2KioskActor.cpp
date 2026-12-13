// @reconstructed
// NOTE: Done: ctor (0x1453d42f0), BeginPlay (0x1453dc880), OnPlayerCanInteractBeginOverlap (0x1453f0d70),
// NOTE: OnPlayerCanInteractEndOverlap (0x1453f0e10), game virtuals slot 227 OnPlayerStoppedInteracting (0x1453ed360) and
// NOTE: slot 228 OnPlayerStartedInteracting (0x1453f7cb0). The virtual names are guesses.
// NOTE: The pawn widget-interaction switch 0x145504380 is AVRPawn::SetWidgetInteractionEnabled.
// NOTE: Findings: 0x1437f2740 = USceneComponent::SetVisibility(bool, EVisibilityPropagation) (sets bVisible, push-model dirty,
// NOTE: vfunc +0x518 OnVisibilityChanged); 0x1437ee370 = USceneComponent::SetHiddenInGame (+0x520 OnHiddenInGameChanged).
#include "AA2KioskActor.h"
#include "Components/WidgetInteractionComponent.h"
#include "Components/SphereComponent.h"
#include "APlayerRenderer.h"
#include "UA2AnimationSubsystem.h"
#include "AVRPawn.h"
#include "Components/BoxComponent.h"
#include "Components/WidgetComponent.h"

// ctor 0x1453d42f0: default constructor.
AA2KioskActor::AA2KioskActor()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootSceneComponent->SetMobility(EComponentMobility::Static);
	RootComponent = RootSceneComponent;

	PlayerCanInteractBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("PlayerCanInteractBox"));
	PlayerCanInteractBoxComponent->SetMobility(EComponentMobility::Static);
	PlayerCanInteractBoxComponent->SetupAttachment(RootComponent);
	PlayerCanInteractBoxComponent->SetGenerateOverlapEvents(false);
	PlayerCanInteractBoxComponent->SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn")), true);

	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
	WidgetComponent->SetupAttachment(RootComponent);
	WidgetComponent->SetTickMode(ETickMode::Disabled);
	WidgetComponent->SetManuallyRedraw(true);
}

// slot 114, 0x1453dc880
void AA2KioskActor::BeginPlay()
{
	Super::BeginPlay();
	if (WidgetComponent)
	{
		WidgetComponent->SetVisibility(false);
	}
	PlayerCanInteractBoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AA2KioskActor::OnPlayerCanInteractBeginOverlap);
	PlayerCanInteractBoxComponent->OnComponentEndOverlap.AddDynamic(this, &AA2KioskActor::OnPlayerCanInteractEndOverlap);
	PlayerCanInteractBoxComponent->SetGenerateOverlapEvents(true);
}

// slot 227, 0x1453ed360
void AA2KioskActor::OnPlayerStoppedInteracting()
{
	WidgetComponent->SetVisibility(false);
	WidgetComponent->SetTickMode(ETickMode::Disabled);
	WidgetComponent->SetManuallyRedraw(true);
}

// slot 228, 0x1453f7cb0
void AA2KioskActor::OnPlayerStartedInteracting()
{
	WidgetComponent->SetVisibility(true);
	WidgetComponent->SetTickMode(ETickMode::Automatic);
	WidgetComponent->SetManuallyRedraw(false);
}


// native thunk 0x1452e8eb0
// impl 0x1453f0d70
void AA2KioskActor::OnPlayerCanInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || OtherComp != Pawn->GetRootComponent())
	{
		return;
	}
	if (bAffectsPawnWidgetInteraction)
	{
		Pawn->SetWidgetInteractionEnabled(true); // 0x145504380
	}
	OnPlayerStartedInteracting();
}

// native thunk 0x1452e9110
// impl 0x1453f0e10
void AA2KioskActor::OnPlayerCanInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || OtherComp != Pawn->GetRootComponent())
	{
		return;
	}
	if (bAffectsPawnWidgetInteraction)
	{
		Pawn->SetWidgetInteractionEnabled(false); // 0x145504380
	}
	OnPlayerStoppedInteracting();
}
