// @reconstructed
// NOTE: Done: all 7 UFUNCTIONs, ctor (named members), BeginPlay/EndPlay/TickComponent control flow, the out-of-bounds timer
// NOTE:   callback 0x1453F1960, both IA2OwningConnectionInterface overrides (I-vtable 0x148493910: +0x10 = empty ret,
// NOTE:   +0x18 = 0x1453F1A20 -> recovery when Argument == 0).
// NOTE: Left (TODO ida): HandleOutOfBoundsRecovery 0x1453F7EF0 (likely TowBot spawn), SetOutOfBoundsMode 0x1453F53C0,
// NOTE:   tick helpers 0x1453F9DD0 / 0x145402030, the registration at BeginPlay (0x1453D2FE0 with globals 0x149C545F0/
// NOTE:   0x149C54C90/0x149C54C98, result stored at +0xB8..+0xD7) and its EndPlay counterpart 0x145404B90, AVRPlayerController
// NOTE:   input-flag bits (+0xBD8/+0xBC8 & 4) checked in Tick, unnamed ctor floats (+0xEC 0.2, +0xF8 500, +0x164 0.1,
// NOTE:   +0x168 2000, +0x1A4 6, +0x1B8 100, +0x1C0 100, +0x1C4 500, +0x1C8 200 -- assigned below to the reflected names at those offsets).
#include "UA2OutOfBoundsComponent.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "AA2TowBot.h"
#include "Engine/World.h"
#include "TimerManager.h"

// ctor 0x1453d7b50 (default ctor via FObjectInitializer::Get)
UA2OutOfBoundsComponent::UA2OutOfBoundsComponent()
{
	bDebugAutoRecovery = false;
	BigChinTickPeriod = 0.2f;              // +0xEC = 0x3E4CCCCD
	TraceDownDistance = 500.0f;            // +0xF8 = 0x43FA0000
	LocationHistoryTickPeriod = 0.1f;      // +0x164 = 0x3DCCCCCD
	MaximumRandomDistanceToTry = 2000.0f;  // +0x168 = 0x44FA0000
	OutOfBoundsDuration = 6.0f;            // +0x1A4 = 0x40C00000
	PlayerSphereRadius = 100.0f;           // +0x1B8 = 100.0
	DistanceToSpawnTowBotInFrontOfPlayer = 200.0f; // +0x1C8 = 0x43480000
	// TODO(ida 0x1453d7b50): +0x1C0 = 100.0f and +0x1C4 = 500.0f are unnamed (non-reflected) members.
	// UActorComponent tick bits at +0x42: bit1 set (bCanEverTick), bit2 cleared (bStartWithTickEnabled).
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

// slot 118, 0x1453de6b0
void UA2OutOfBoundsComponent::BeginPlay()
{
	Super::BeginPlay();
	VRPawn = Cast<AVRPawn>(GetOwner());
	// Shipping dereferences VRPawn without a null check.
	if (VRPawn->IsLocallyControlled())
	{
		VRPawn->OnPlayerEnteredArenaNative.AddUObject(this, &UA2OutOfBoundsComponent::OnPlayerEnteredArena);
		VRPawn->OnPlayerLeftArenaNative.AddUObject(this, &UA2OutOfBoundsComponent::OnPlayerLeftArena);

		// Force SetOutOfBoundsMode to re-apply the configured mode.
		const EA2OutOfBoundsMode ConfiguredMode = OutOfBoundsMode;
		OutOfBoundsMode = EA2OutOfBoundsMode::Max;
		SetOutOfBoundsMode(ConfiguredMode);

		// TODO(ida 0x1453D2FE0): registers this component (globals 0x149C545F0 / 0x149C54C90 / 0x149C54C98) and stores the
		// returned registration (8 bytes + int32 + FString) at +0xB8.

		OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
	}
}

// slot 119, 0x1453e8360
void UA2OutOfBoundsComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (VRPawn->GetLocalRole() == ROLE_Authority && IsValid(TowBot))
	{
		TowBot->Destroy();
		TowBot = nullptr;
	}

	if (VRPawn != nullptr && VRPawn->IsLocallyControlled())
	{
		SetOutOfBoundsMode(EA2OutOfBoundsMode::None);
		VRPawn->OnPlayerEnteredArenaNative.RemoveAll(this);
		VRPawn->OnPlayerLeftArenaNative.RemoveAll(this);
		if (EndPlayReason != EEndPlayReason::Quit)
		{
			// TODO(ida 0x145404B90): if the BeginPlay registration at +0xB8 is set, unregister it (passes a copy).
		}
	}

	Super::EndPlay(EndPlayReason);
}

// slot 121, 0x1453fc390
void UA2OutOfBoundsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// TODO(ida 0x1453F9DD0): tick helper (likely the BigChin / ground-trace tick).
	// TODO(ida 0x145402030): tick helper (likely the location-history tick).

	if (bIsOutOfBounds && bOutOfBoundsTimerFired)
	{
		if (AVRPlayerController* PlayerController = Cast<AVRPlayerController>(VRPawn->Controller))
		{
			const bool bRecoveryInputPressed = false; // TODO(ida 0x1453FC390): (PC+0xBD8 & 4) || (PC+0xBC8 & 4)
			if (bRecoveryInputPressed)
			{
				if (OutOfBoundsMode == EA2OutOfBoundsMode::TowBot)
				{
					HandleOutOfBoundsRecovery();
				}
				bOutOfBoundsTimerFired = false;
			}
		}
	}
}

// I-vtable +0x10 (0x140f9a450: empty)
void UA2OutOfBoundsComponent::OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument)
{
}

// I-vtable +0x18 (0x1453f1a20)
void UA2OutOfBoundsComponent::OnServerOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument)
{
	if (Argument == 0)
	{
		HandleOutOfBoundsRecovery();
	}
}

// 0x1453f1960
void UA2OutOfBoundsComponent::OnOutOfBoundsTimerExpired()
{
	bOutOfBoundsTimerFired = true;
	OnPlayerOutOfBounds.Broadcast(VRPawn);
	if (bDebugAutoRecovery)
	{
		if (OutOfBoundsMode == EA2OutOfBoundsMode::TowBot)
		{
			HandleOutOfBoundsRecovery();
		}
		bOutOfBoundsTimerFired = false;
	}
}

// 0x1453f7ef0
void UA2OutOfBoundsComponent::HandleOutOfBoundsRecovery()
{
	// TODO(ida 0x1453F7EF0): not reconstructed yet.
}

// 0x1453f53c0
void UA2OutOfBoundsComponent::SetOutOfBoundsMode(EA2OutOfBoundsMode NewMode)
{
	// TODO(ida 0x1453F53C0): not reconstructed yet (BeginPlay/EndPlay rely on it to apply/clear the mode).
	(void)NewMode;
}

// native thunk 0x1452ef3f0 (inline)
AA2TowBot* UA2OutOfBoundsComponent::GetTowBot() const
{
	return TowBot;
}

// native thunk 0x1452ef590, impl 0x1453f0470
void UA2OutOfBoundsComponent::OnGravityModifiersChanged(const TArray<FA2Gravity>& GravityModifiers)
{
	if (GravityModifiers.Num() == 0)
	{
		if (!bIsOutOfBounds)
		{
			bOutOfBoundsTimerFired = false;
			bIsOutOfBounds = true;
			GetWorld()->GetTimerManager().SetTimer(OutOfBoundsTimerHandle,
				FTimerDelegate::CreateUObject(this, &UA2OutOfBoundsComponent::OnOutOfBoundsTimerExpired),
				OutOfBoundsDuration, false, -1.0f);
			bAwaitingTowBotGrab = true;
		}
		ActiveZoneType = EA2PlayerZoneType::Space;
		OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
		return;
	}

	if (bIsOutOfBounds)
	{
		bIsOutOfBounds = false;
		bOutOfBoundsTimerFired = false;
		OnPlayerReturnedToBounds.Broadcast(VRPawn);
		GetWorld()->GetTimerManager().ClearTimer(OutOfBoundsTimerHandle);
	}
	if (ActiveZoneType == EA2PlayerZoneType::Space)
	{
		ActiveZoneType = EA2PlayerZoneType::Station;
		OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
	}
}

// native thunk 0x1452ef640, impl 0x1453f0f40
void UA2OutOfBoundsComponent::OnPlayerEnteredArena(const FString& listenerOcclusionZone)
{
	ActiveZoneType = EA2PlayerZoneType::Arena;
	OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
}

// native thunk 0x1452ef6e0, impl 0x1453f0f60
void UA2OutOfBoundsComponent::OnPlayerLeftArena(const FString& listenerOcclusionZone)
{
	ActiveZoneType = EA2PlayerZoneType::Station;
	OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
}

// native thunk 0x1452ef7c0, impl 0x1453f14f0
void UA2OutOfBoundsComponent::OnTowBotDestroyed(AActor* DestroyedActor)
{
	if (bIsOutOfBounds)
	{
		bOutOfBoundsTimerFired = true;
	}
}

// native thunk 0x1452ef850, impl 0x1453f1510
void UA2OutOfBoundsComponent::OnTowBotGrabbed(AA2TowBot* GrabbedTowBot)
{
	bAwaitingTowBotGrab = false;
}

// native thunk 0x1452ef8e0, impl 0x1453f1520
void UA2OutOfBoundsComponent::OnTowBotReleased(AA2TowBot* GrabbedTowBot)
{
	if (bIsOutOfBounds)
	{
		bAwaitingTowBotGrab = true;
	}
}
