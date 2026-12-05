// @reconstructed
// NOTE: Done: all 12 native UFUNCTIONs, ctor 0x145495740, GetLifetimeReplicatedProps 0x1454aed80, BeginPlay 0x1454a0540,
// NOTE:   EndPlay 0x1454a9cc0, Tick 0x14303e6e0, IsNetRelevantFor 0x1454b3370, game virtuals 227-236 (see header).
// NOTE: Sources: decomp\A2__AA2ToolBase.c + uncached bin2c\j4.c. Original file: A2\Source\A2\Private\VR\A2ToolBase.cpp.
// NOTE: Inlined callee bodies were matched to their UFUNCTIONs: CheckReturnToKiosk inlines UA2ToolSpawnerKioskComponent::ReturnTool
// NOTE:   (its log is A2ToolSpawnerKioskComponent.cpp:110), BeginPlay/OnGrabbed/OnReleased inline SetHoldingPawn, EndPlay inlines
// NOTE:   UA2ToolSpawnerKioskComponent::ToolDestroyed. UHT callers: 0x145309a60 = Kiosk Server_ToolTaken, 0x145309a20 = Kiosk
// NOTE:   Server_SpawnTool, 0x14534cb50 = AVRPawn::Server_ToolTaken, 0x14534c930 = AVRPawn::Server_SocketGrabbable,
// NOTE:   0x145303010 = Multicast_TriggerAction (FNames resolved from their static initializers).
// NOTE: Slot 231 (Unknown231, shared "return false") has no identified caller.
#include "AA2ToolBase.h"
#include "AVRPawn.h"
#include "UA2ToolSpawnerKioskComponent.h"
#include "UGrabbableComponent.h"
#include "UGrabbableSocketComponent.h"
#include "UGrabComponent.h"
#include "UPropMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

AA2ToolBase::AA2ToolBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	USphereComponent* Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent = Sphere;
	SphereComponent->SetMobility(EComponentMobility::Movable);
	SphereComponent->SetCollisionProfileName(TEXT("Prop"), true);
	SphereComponent->SetSimulatePhysics(false);
	SetRootComponent(SphereComponent);

	GrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>(TEXT("GrabbableComponent"));
	GrabbableComponent->SetupAttachment(RootComponent);
	GrabbableComponent->OnGrabbed.AddDynamic(this, &ThisClass::OnGrabbed);
	GrabbableComponent->OnReleased.AddDynamic(this, &ThisClass::OnReleased);
	GrabbableComponent->OnThrown.AddDynamic(this, &ThisClass::OnThrown);
	GrabbableComponent->bIsClimbable = false;

	PropMovement = CreateDefaultSubobject<UPropMovementComponent>(TEXT("PropMovement"));
	PropMovement->bTickWithSubsystem = true;
	PropMovement->SetUpdatedComponent(SphereComponent);
	PropMovement->SetComponentTickEnabled(false);

	bReplicates = true;
	bAlwaysRelevant = true;
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	ToolKiosk = nullptr;
	ReturnToKioskDelay = 10.f;
	ReturnToKioskPawnDistance = 1000.f;
	ReturnToKioskDelayLimit = 30.f;
	ReturnToKioskDelayTotal = 0.f;
}

// slot 62, 0x1454aed80 (DOREPLIFETIME_WITH_PARAMS with default params)
void AA2ToolBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2ToolBase, ActiveGrabComponent);
}

// slot 114, 0x1454a0540
void AA2ToolBase::BeginPlay()
{
	Super::BeginPlay();
	if (AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner()))
	{
		SetHoldingPawn(OwnerPawn);
	}
}

// slot 115, 0x1454a9cc0
void AA2ToolBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GetLocalRole() == ROLE_Authority && ToolKiosk)
	{
		ToolKiosk->ToolDestroyed(this);
	}
	GetWorldTimerManager().ClearAllTimersForObject(this);
	Super::EndPlay(EndPlayReason);
}

// slot 158, 0x14303e6e0
void AA2ToolBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

// slot 160, 0x1454b3370
bool AA2ToolBase::IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const
{
	const AActor* ToolOwner = GetOwner();
	if (ToolOwner == nullptr || RealViewer == ToolOwner->GetInstigatorController())
	{
		return Super::IsNetRelevantFor(RealViewer, ViewTarget, SrcLocation);
	}
	const bool bRelevant = Super::IsNetRelevantFor(RealViewer, ViewTarget, SrcLocation);
	return HasActiveGrabComponent() ? bRelevant : false;
}

// native thunk 0x145303600, impl 0x1454a3920
void AA2ToolBase::CheckReturnToKiosk()
{
	if (ToolKiosk == nullptr || GetLocalRole() != ROLE_Authority)
	{
		GetWorldTimerManager().ClearTimer(ReturnToKioskTimer);
		return;
	}
	if (ActiveGrabComponent != nullptr)
	{
		return;
	}

	ReturnToKioskDelayTotal += ReturnToKioskDelay;
	if (ReturnToKioskDelayTotal < ReturnToKioskDelayLimit && HoldingPawn != nullptr)
	{
		const double DistSquared = FVector::DistSquared(GetActorLocation(), HoldingPawn->GetActorLocation());
		if (DistSquared < ReturnToKioskPawnDistance * ReturnToKioskPawnDistance)
		{
			return;
		}
	}

	ReturnToKioskDelayTotal = 0.f;
	GetWorldTimerManager().ClearTimer(ReturnToKioskTimer);
	ToolKiosk->ReturnTool(this);
}

// native thunk 0x145303760 (inline)
UGrabComponent* AA2ToolBase::GetActiveGrabComponent() const
{
	return ActiveGrabComponent;
}

// native thunk 0x145303b20, impl 0x1433197e0
AVRPawn* AA2ToolBase::GetVRPawn() const
{
	return HoldingPawn;
}

// native thunk 0x145303bd0, impl 0x1454b3190
bool AA2ToolBase::IsGrabbed() const
{
	return GrabbableComponent->bIsGrabbed;
}

// native thunk 0x145303c00, slot 227 0x1454b5bc0
void AA2ToolBase::Multicast_TriggerAction_Implementation(AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool ActionState, EControllerHand Hand)
{
	OnTriggerAction.Broadcast(OwnerPawn, Grabber, ActionState, Hand);
	bTriggerInputPressed = ActionState;
	if (ActionState)
	{
		OnTriggerPressed();
	}
	else
	{
		OnTriggerReleased();
	}
}

// native thunk 0x145303d60, slot 234 0x1454b7fc0
void AA2ToolBase::OnGrabbed(UGrabComponent* GrabComponent)
{
	if (GetWorld() == nullptr || GetWorld()->GetNetMode() != NM_Client)
	{
		ActiveGrabComponent = GrabComponent;
	}
	SetActorHiddenInGame(false);
	SetHoldingPawn(GrabComponent->Pawn);
	if (GrabComponent->Pawn)
	{
		GrabComponent->Pawn->Server_ToolTaken(this);
	}
	if (IsValid(ToolKiosk))
	{
		GetWorldTimerManager().ClearTimer(ReturnToKioskTimer);
	}
}

// native thunk 0x145303ea0, slot 235 0x1454b9ad0
void AA2ToolBase::OnReleased(UGrabComponent* GrabComponent)
{
	if (GetWorld() == nullptr || GetWorld()->GetNetMode() != NM_Client)
	{
		ActiveGrabComponent = nullptr;
	}
	Multicast_TriggerAction(HoldingPawn, nullptr, false, EControllerHand::Left);

	if (GetWorld()->GetNetMode() >= NM_Client)
	{
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (PC && PC->GetPawn())
		{
			if (AVRPawn* LocalPawn = Cast<AVRPawn>(PC->GetPawn()))
			{
				TArray<UGrabbableSocketComponent*> Sockets;
				LocalPawn->GetComponents<UGrabbableSocketComponent>(Sockets);
				for (UGrabbableSocketComponent* Socket : Sockets)
				{
					if (FVector::DistSquared(GetActorLocation(), Socket->GetComponentLocation()) < 900.0)
					{
						LocalPawn->Server_SocketGrabbable(Socket, GrabbableComponent);
						break;
					}
				}
			}
		}
	}

	if (!IsValid(ToolKiosk))
	{
		return;
	}
	GetWorldTimerManager().SetTimer(ReturnToKioskTimer, this, &AA2ToolBase::CheckReturnToKiosk, ReturnToKioskDelay, true, ReturnToKioskDelay);
	SetHoldingPawn(nullptr);
}

// native thunk 0x145303f30, impl 0x1454ba010
void AA2ToolBase::OnRep_ActiveGrabComponent()
{
	if (ActiveGrabComponent != nullptr)
	{
		AVRPawn* GrabPawn = ActiveGrabComponent->Pawn;
		if (GrabPawn != nullptr && !GrabPawn->IsLocallyControlled())
		{
			if (GrabbableComponent != nullptr)
			{
				GrabbableComponent->OnGrabbed.Broadcast(ActiveGrabComponent);
			}
			LastRepGrabComponent = ActiveGrabComponent;
		}
	}
	else if (LastRepGrabComponent != nullptr)
	{
		AVRPawn* GrabPawn = LastRepGrabComponent->Pawn;
		if (GrabPawn != nullptr && !GrabPawn->IsLocallyControlled())
		{
			if (GrabbableComponent != nullptr)
			{
				GrabbableComponent->OnReleased.Broadcast(LastRepGrabComponent);
			}
			LastRepGrabComponent = nullptr;
		}
	}
}

// native thunk 0x145304150, slot 236 0x14392a250 (shared body: forwards to vtable slot 235 with the same first argument)
void AA2ToolBase::OnThrown(UGrabComponent* GrabComponent, const FVector& ThrowVelocity, const FVector& ThrowAngularVelocity)
{
	OnReleased(GrabComponent);
}

// native thunk 0x1434ab040, slot 228 0x1454c2200
void AA2ToolBase::Server_ToolTaken_Implementation()
{
	if (ToolKiosk)
	{
		ToolKiosk->Server_ToolTaken(this);
	}
}

// native thunk 0x145304750, impl 0x1454c5060
void AA2ToolBase::SetHoldingPawn(AVRPawn* NewPawn)
{
	if (bHasHoldingPawn && NewPawn == HoldingPawn)
	{
		return;
	}
	if (NewPawn != nullptr && NewPawn->IsLocallyControlled())
	{
		HoldingPawn = NewPawn;
	}
	if (!bHasHoldingPawn && ToolKiosk)
	{
		ToolKiosk->Server_ToolTaken(this);
	}
	bHasHoldingPawn = NewPawn != nullptr;
}

// native thunk 0x145304970, impl 0x1454c9130
void AA2ToolBase::SetToolKiosk(UA2ToolSpawnerKioskComponent* NewToolKiosk)
{
	ToolKiosk = NewToolKiosk;
}

// slot 229, 0x1454a02e0
void AA2ToolBase::AttachToPawn()
{
	if (ToolKiosk == nullptr && HoldingPawn != nullptr)
	{
		SphereComponent->SetSimulatePhysics(false);
		const FString NetRole = GetLocalRole() == ROLE_Authority ? TEXT("Server") : TEXT("Client");
		const FString Message = FString::Printf(TEXT("Attaching to pawn (%s)"), *NetRole);
		UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);
		SetActorHiddenInGame(true);
	}
}

// slot 230, 0x1454b3d00
bool AA2ToolBase::HasActiveGrabComponent() const
{
	return IsValid(ActiveGrabComponent);
}

// slot 231, 0x140f9a580
bool AA2ToolBase::Unknown231() const
{
	return false;
}

// slot 232, 0x140f9a450 (empty)
void AA2ToolBase::OnTriggerPressed()
{
}

// slot 233, 0x140f9a450 (empty)
void AA2ToolBase::OnTriggerReleased()
{
}
