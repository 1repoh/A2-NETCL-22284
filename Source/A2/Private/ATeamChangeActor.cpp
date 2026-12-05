// @reconstructed
// NOTE: done: CreateDynamicMaterial (0x14539a990), HandleGamemodeBegun (0x1453a2be0), HandleGamemodeStopped (thunk), InteriorColliderEndOverlapped
// NOTE: (0x1453a34a0), InteriorColliderOverlapped (0x1453a3540), SetDynamicMaterialColor (0x1453be8b0).
// NOTE: left: TeamClearerOverlapped (0x1453c45a0: sets OpacityMul, collision profile "OverlapAll", tick off, then sends the UNetEventsManager
// NOTE: event "<prefix>_TeamChangeActor_ClearerOverlap_OnServer" with the pawn's player index), TeamClearerOverlappedOnServer (0x1453c4770),
// NOTE: TeamSwitcherOverlapped / TeamSwitcherOverlappedOnServer, and the ctor (no virtuals file).
#include "ATeamChangeActor.h"
#include "AVRPawn.h"
#include "UTeamChangeComponent.h"
#include "UTeamChangeComponentInterface.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

bool ATeamChangeActor::IsValidLocalPlayerBody(AActor* OtherActor, UPrimitiveComponent* OtherComp) const
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	return Pawn
		&& Pawn->IsLocallyControlled()
		&& OtherComp == Pawn->rootCollision
		&& (uint8)Pawn->GetPawnTeamIndex() != 0xFF;
}

// native thunk 0x145342680
void ATeamChangeActor::CreateDynamicMaterial()
{
	TeamChangeDynamicMaterial = UMaterialInstanceDynamic::Create(ParentMaterial, this);
	TeamSwitcherMesh->SetMaterial(0, TeamChangeDynamicMaterial);
}

// native thunk 0x145342720
void ATeamChangeActor::HandleGamemodeBegun()
{
	if (bUseTeamChangerEntranceDelay)
	{
		bGamemodeActive = true;
		SetActorTickEnabled(true);
	}
}

// native thunk 0x145342740
void ATeamChangeActor::HandleGamemodeStopped()
{
	if (bUseTeamChangerEntranceDelay)
	{
		bGamemodeActive = false;
		SetActorTickEnabled(true); // shipping passes true here too
	}
}

// native thunk 0x145342760
void ATeamChangeActor::InteriorColliderEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (bUseTeamChangerEntranceDelay && bInteriorCheckEnabled && bGamemodeActive && OtherActor)
	{
		if (IsValidLocalPlayerBody(OtherActor, OtherComp))
		{
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x1453428c0
void ATeamChangeActor::InteriorColliderOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bUseTeamChangerEntranceDelay && bInteriorCheckEnabled && bGamemodeActive && OtherActor)
	{
		if (IsValidLocalPlayerBody(OtherActor, OtherComp))
		{
			SavedPawn = Cast<AVRPawn>(OtherActor);
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x145343720
void ATeamChangeActor::SetDynamicMaterialColor(const FLinearColor& NewColor) const
{
	if (TeamChangeDynamicMaterial)
	{
		TeamChangeDynamicMaterial->SetVectorParameterValue(FName("Color"), NewColor);
	}
}

// native thunk 0x145344200
void ATeamChangeActor::TeamClearerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO(ida 0x1453c45a0): see NOTE
}

// native thunk 0x145344460
void ATeamChangeActor::TeamClearerOverlappedOnServer(int32 PlayerIndex)
{
	// TODO(ida 0x1453c4770)
}

// native thunk 0x1453444f0
void ATeamChangeActor::TeamSwitcherOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO(ida 0x1453444f0)
}

// native thunk 0x145344750
void ATeamChangeActor::TeamSwitcherOverlappedOnServer(int32 PlayerIndex)
{
	// TODO(ida 0x145344750)
}

// ITeamChangeActorInterface slot 2: 0x14125a960 (COMDAT-folded `mov rax,[rcx+0x70]`; the I-side sits at +0x2A0, so +0x310)
UPrimitiveComponent* ATeamChangeActor::GetTeamChangeOverlapComponent()
{
	return TeamSwitcherMesh;
}

// ITeamChangeActorInterface slot 3: 0x1453421e0 (TeamChangeComp +0x318; null -> null, else GetInterfaceAddress 0x1413797C0 with
// UTeamChangeComponentInterface::StaticClass 0x1446a8370). Cast<> UObject->interface is exactly that runtime GetInterfaceAddress call.
ITeamChangeComponentInterface* ATeamChangeActor::GetTeamChangeComponentInterface()
{
	return Cast<ITeamChangeComponentInterface>(TeamChangeComp);
}
