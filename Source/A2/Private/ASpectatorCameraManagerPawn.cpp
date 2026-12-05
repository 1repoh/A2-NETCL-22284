// @reconstructed
// NOTE: Done: ctor (0x1454968d0, default ctor), PossessedBy (0x1454bc600), Server_ExitSpectator_Implementation (slot 271, 0x1454c1db0)
// NOTE:   control flow, SetHideNearestHead (impl 0x1454c4fc0) control flow.
// NOTE: Left (Super + TODO, queued for IDA): BeginPlay 0x1454a1180 (game-user-settings branch, Luau plugins disabled on non-local,
// NOTE:   NetVars subscription stored at +0x480/+0x490, Entity register 0x141F74AD0), EndPlay 0x1454a9dc0 (NetVars unsubscribe unless
// NOTE:   EndPlayReason==Quit), Tick 0x1454cc8a0 (0xa55 bytes), SetupPlayerInputComponent 0x1454c9c20 (enhanced-input mapping context
// NOTE:   priority 6 + 7 action bindings + 1 more via 0x145491510).
// NOTE: Ctor: the raw stores +0x328/+0x330/+0x3B0 = 0 after the APawn ctor are not mapped to members (APawn-internal).
// NOTE: PossessedBy attach rules are the .bss global 0x149A072B4 (same unresolved global as AKeypadParent; assumed KeepRelativeTransform).
// NOTE: Finding: USpectatorCamera +0x190 is this pawn; 0x1454C4FC0 = ASpectatorCameraManagerPawn::SetHideNearestHead impl.
#include "ASpectatorCameraManagerPawn.h"
#include "ULuauScriptRunner.h"
#include "ULuauCameraPlugin.h"
#include "UCameraLoader.h"
#include "ULuauInputPlugin.h"
#include "UA2SpectatorEntity.h"
#include "UA2GravityComponent.h"
#include "USpectatorManager.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"

ASpectatorCameraManagerPawn::ASpectatorCameraManagerPawn()
{
	NetVarsSubscriptionName = TEXT("");
	PrimaryActorTick.bCanEverTick = true;           // +0x3A |= 2
	bReplicates = true;                             // +0x63 |= 8
	bOnlyRelevantToOwner = false;                   // +0x60 &= ~4
	bFlag4A0 = false;
	PrimaryActorTick.TickGroup = TG_PostPhysics;    // +0x38 = 4

	scriptRunner = CreateDefaultSubobject<ULuauScriptRunner>(TEXT("Script Runner"));
	cameraPlugin = CreateDefaultSubobject<ULuauCameraPlugin>(TEXT("Camera Plugin"));
	cameraLoader = CreateDefaultSubobject<UCameraLoader>(TEXT("Camera Loader"));
	inputPlugin = CreateDefaultSubobject<ULuauInputPlugin>(TEXT("Input Plugin"));
	Entity = CreateDefaultSubobject<UA2SpectatorEntity>(TEXT("Spectator Entity"));
	cameraLoader->scriptRunner = scriptRunner;
	cameraLoader->rootFolder = TEXT("Scripts/Cameras");
	gravityComponent = CreateDefaultSubobject<UA2GravityComponent>(TEXT("Gravity"));
}

void ASpectatorCameraManagerPawn::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x1454a1180): see NOTE.
}

void ASpectatorCameraManagerPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// TODO(ida 0x1454a9dc0): if (EndPlayReason != EEndPlayReason::Quit) unsubscribe the NetVars subscription (+0x480/+0x490).
}

void ASpectatorCameraManagerPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// TODO(ida 0x1454cc8a0)
}

// slot 245, 0x1454bc600
void ASpectatorCameraManagerPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	// TODO(ida 0x149A072B4): attach rules global unresolved (.bss); KeepRelativeTransform assumed.
	NewController->AttachToActor(this, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);
}

void ASpectatorCameraManagerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// (shipping does not call Super; APawn's version is empty)
	// TODO(ida 0x1454c9c20): add spectatorInputMapping (priority 6) to the local player's enhanced-input subsystem and bind
	// inputExitSpectator / inputToggleSpectatorUI / inputToggleCustomSpectatorUI / inputEnableMic / inputDisableMic /
	// inputEnableGodVoice / inputDisableGodVoice (binder 0x145490FA0), plus 0x145491510. Shipping logs a LogTemp error when the
	// local player subsystem is missing.
}

// native thunk 0x145342e70 -> vtable slot 271 (0x1454c1db0)
void ASpectatorCameraManagerPawn::Server_ExitSpectator_Implementation(APlayerController* PlayerController)
{
	if (PlayerController == nullptr)
	{
		return;
	}
	USpectatorManager* SpectatorManager = GetWorld()->GetSubsystem<USpectatorManager>();
	// TODO(ida 0x1454ab4d0): SpectatorManager exit-spectator helper(PlayerController): Cast<ASpectatorCameraManagerPawn>(PC->GetPawn()),
	// PC->PlayerState 0x143D8E220(false), 0x1453EA530(PC) -> 0x1453F8340(.., PC), then SpectatorPawn->Destroy(false, true).
	(void)SpectatorManager;
}

// native thunk 0x145343940, impl 0x1454c4fc0
void ASpectatorCameraManagerPawn::SetHideNearestHead(bool Value)
{
	if (bHideNearestHead == Value)
	{
		return;
	}
	if (Value)
	{
		// TODO(ida 0x1454AC4C0 / 0x145424B80 / 0x145414610): HiddenHeadEntity = <find nearest player entity>();
		//   <set hidden flag>(HiddenHeadEntity, <entity handle>, 1, true);
	}
	else if (HiddenHeadEntity != nullptr)
	{
		// TODO(ida 0x145414610): <set hidden flag>(HiddenHeadEntity, <entity handle>, 1, false);
		HiddenHeadEntity = nullptr;
	}
	bHideNearestHead = Value;
}
