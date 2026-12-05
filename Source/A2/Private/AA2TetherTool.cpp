// @reconstructed
// NOTE: Done: OnRep_AdjustedMaxDistance, OnRep_WallHit (via the shared "apply wall hit" helper 0x1454C9040, inlined here).
// NOTE: Left: the three Server RPC _Implementation bodies are virtuals (slots 237/238/239 = +0x768/+0x770/+0x778... see thunks:
// NOTE:   ServerSetAdjustedMaxDistance +0x768, ServerDestroy +0x770, ServerSetTetherAttached +0x778) with no virtuals decomp file;
// NOTE:   attach/detach helpers 0x1454A6C10 / 0x1454C13C0 and the non-authority call 0x145303100; ctor/BeginPlay/Tick.
#include "AA2TetherTool.h"
#include "AVRPawn.h"
#include "Net/UnrealNetwork.h"

void AA2TetherTool::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2TetherTool, WallHit);
	DOREPLIFETIME(AA2TetherTool, AdjustedMaxDistance);
}

// native thunk 0x1453040f0, impl 0x1454ba0d0
void AA2TetherTool::OnRep_AdjustedMaxDistance()
{
	const float NewMaxDistance = AdjustedMaxDistance;
	if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled() && GetLocalRole() != ROLE_Authority)
	{
		ServerSetAdjustedMaxDistance(NewMaxDistance);
	}
	AdjustedMaxDistance = NewMaxDistance;
	OnTetherMaxDistanceChanged.Broadcast(AdjustedMaxDistance);
}

// native thunk 0x145304130 -> 0x1454c9040(this, &WallHit)
void AA2TetherTool::OnRep_WallHit()
{
	const FHitResult NewWallHit = WallHit;
	if (GetLocalRole() != ROLE_Authority)
	{
		// TODO(ida 0x145303100): called on non-authority before applying the hit (args not recovered)
	}
	WallHit = NewWallHit;
	if (WallHit.bBlockingHit)
	{
		// TODO(ida 0x1454A6C10): attach tether to WallHit
	}
	else
	{
		// TODO(ida 0x1454C13C0): release tether
	}
}

// native thunk 0x143ae4020 (vtable +0x770)
void AA2TetherTool::ServerDestroy_Implementation()
{
	// TODO(ida AA2TetherTool vtable +0x770): body not decompiled.
}

// native thunk 0x1453045d0 (vtable +0x768)
void AA2TetherTool::ServerSetAdjustedMaxDistance_Implementation(float NewMaxDistance)
{
	// TODO(ida AA2TetherTool vtable +0x768): body not decompiled.
}

// native thunk 0x145304660 (vtable +0x778)
void AA2TetherTool::ServerSetTetherAttached_Implementation(const FHitResult& HitResult)
{
	// TODO(ida AA2TetherTool vtable +0x778): body not decompiled; very likely applies HitResult via helper 0x1454C9040.
}
