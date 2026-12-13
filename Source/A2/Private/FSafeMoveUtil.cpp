// @reconstructed
// NOTE: pawn helper #9: FSafeMoveUtil (A2Types.h), the game's copy of UMovementComponent's move helpers. All 5 vftable slots
// NOTE:   (0x1484D6AA0) + SafeMoveUpdatedComponent 0x1454C1800 (+ FRotator overload 0x1454C19C0) + Init 0x1454C9350 are real, from pedis disasm
// NOTE:   (decomp scratchpad\pawn9\d1.c, decomp_verify 11/11). Differences from the engine copy, all binary-checked: no ConstrainDirectionToPlane
// NOTE:   anywhere, no logs/stats, UpdatedPrimitive instead of UpdatedComponent, and OverlapTest re-copies bReturnMaterialOnMove after
// NOTE:   InitSweepCollisionParams (0x1454BACC3). The three tunables are plain file statics (no cvar registration refs found).

#include "A2Types.h"
#include "CollisionQueryParams.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "Templates/UnrealTemplate.h"

#if !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FSafeMoveUtil) == 0x18, "FSafeMoveUtil size");
static_assert(STRUCT_OFFSET(FSafeMoveUtil, MoveComponentFlags) == 0x08, "FSafeMoveUtil::MoveComponentFlags");
static_assert(STRUCT_OFFSET(FSafeMoveUtil, UpdatedPrimitive) == 0x10, "FSafeMoveUtil::UpdatedPrimitive");
#endif

namespace SafeMoveUtilCVars
{
	// dword 0x149C5CE10 (.bss, only reader 0x1454C1905): engine MovementComponentCVars::MoveIgnoreFirstBlockingOverlap.
	static int32 MoveIgnoreFirstBlockingOverlap = 0;
	// float 0x1495DF950 = 0.125 (only reader 0x1454AF954): engine PenetrationPullbackDistance.
	static float PenetrationPullbackDistance = 0.125f;
	// float 0x1495DF954 = 0.1 (only reader 0x1454C1046): engine PenetrationOverlapCheckInflation.
	static float PenetrationOverlapCheckInflation = 0.100f;
}

// shipping 0x1454C9350 (callers: AVRPawn ctor 0x1454DA0EB/0x1454DA11D/0x1454DA14F, 0x145362B57, 0x1453EE873, 0x1454D7690)
void FSafeMoveUtil::Init(EMoveComponentFlags InMoveComponentFlags, TObjectPtr<UPrimitiveComponent> InUpdatedPrimitive)
{
	MoveComponentFlags = InMoveComponentFlags;
	UpdatedPrimitive = InUpdatedPrimitive;
}

// vftable slot 1, shipping 0x1454AF920
FVector FSafeMoveUtil::GetPenetrationAdjustment(const FHitResult& Hit) const
{
	if (!Hit.bStartPenetrating)
	{
		return FVector::ZeroVector;
	}

	FVector Result;
	const float PullBackDistance = FMath::Abs(SafeMoveUtilCVars::PenetrationPullbackDistance);
	const float PenetrationDepth = (Hit.PenetrationDepth > 0.f ? Hit.PenetrationDepth : 0.125f); // 0.125 = float 0x147366DFC

	Result = Hit.Normal * (PenetrationDepth + PullBackDistance);
	return Result;
}

// vftable slot 2, shipping 0x1454C0FC0
bool FSafeMoveUtil::ResolvePenetration(const FVector& ProposedAdjustment, const FHitResult& Hit, const FQuat& NewRotationQuat)
{
	const FVector Adjustment = ProposedAdjustment;
	if (!Adjustment.IsZero() && UpdatedPrimitive)
	{
		// See if we can fit at the adjusted location without overlapping anything.
		AActor* ActorOwner = UpdatedPrimitive->GetOwner();
		if (!ActorOwner)
		{
			return false;
		}

		const float OverlapInflation = SafeMoveUtilCVars::PenetrationOverlapCheckInflation;
		bool bEncroached = OverlapTest(Hit.TraceStart + Adjustment, NewRotationQuat, UpdatedPrimitive->GetCollisionObjectType(), UpdatedPrimitive->GetCollisionShape(OverlapInflation), ActorOwner);
		if (!bEncroached)
		{
			// Move without sweeping.
			MoveUpdatedComponent(Adjustment, NewRotationQuat, false, nullptr, ETeleportType::TeleportPhysics);
			return true;
		}
		else
		{
			// Clear MOVECOMP_NeverIgnoreBlockingOverlaps (and 0xFFFFFFFB at 0x1454C112F) so the sweep can leave the object.
			TGuardValue<EMoveComponentFlags> ScopedFlagRestore(MoveComponentFlags, EMoveComponentFlags(MoveComponentFlags & (~MOVECOMP_NeverIgnoreBlockingOverlaps)));

			// Try sweeping as far as possible...
			FHitResult SweepOutHit(1.f);
			bool bMoved = MoveUpdatedComponent(Adjustment, NewRotationQuat, true, &SweepOutHit, ETeleportType::TeleportPhysics);

			// Still stuck?
			if (!bMoved && SweepOutHit.bStartPenetrating)
			{
				// Combine two MTD results to get a new direction that gets out of multiple surfaces.
				const FVector SecondMTD = GetPenetrationAdjustment(SweepOutHit);
				const FVector CombinedMTD = Adjustment + SecondMTD;
				if (SecondMTD != Adjustment && !CombinedMTD.IsZero())
				{
					bMoved = MoveUpdatedComponent(CombinedMTD, NewRotationQuat, true, nullptr, ETeleportType::TeleportPhysics);
				}
			}

			// Still stuck?
			if (!bMoved)
			{
				// Try moving the proposed adjustment plus the attempted move direction.
				const FVector MoveDelta = Hit.TraceEnd - Hit.TraceStart;
				if (!MoveDelta.IsZero())
				{
					bMoved = MoveUpdatedComponent(Adjustment + MoveDelta, NewRotationQuat, true, nullptr, ETeleportType::TeleportPhysics);

					// Finally, try the original move without MTD adjustments, but allowing depenetration along the MTD normal.
					if (!bMoved && FVector::DotProduct(MoveDelta, Adjustment) > 0.f)
					{
						bMoved = MoveUpdatedComponent(MoveDelta, NewRotationQuat, true, nullptr, ETeleportType::TeleportPhysics);
					}
				}
			}

			return bMoved;
		}
	}

	return false;
}

// vftable slot 3, shipping 0x1454BAC10
bool FSafeMoveUtil::OverlapTest(const FVector& Location, const FQuat& RotationQuat, const ECollisionChannel CollisionChannel, const FCollisionShape& CollisionShape, const AActor* IgnoreActor) const
{
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(MovementOverlapTest), false, IgnoreActor); // FName static 0x149C5D128, "MovementOverlapTest"
	FCollisionResponseParams ResponseParam;
	UpdatedPrimitive->InitSweepCollisionParams(QueryParams, ResponseParam); // no null check in shipping (0x1454BACAC)
	QueryParams.bReturnPhysicalMaterial = UpdatedPrimitive->bReturnMaterialOnMove; // +0x25A mask 0x40 -> QueryParams +0x13
	return UpdatedPrimitive->GetWorld()->OverlapBlockingTestByChannel(Location, RotationQuat, CollisionChannel, CollisionShape, QueryParams, ResponseParam);
}

// vftable slot 4, shipping 0x1454B5B40
bool FSafeMoveUtil::MoveUpdatedComponent(const FVector& Delta, const FQuat& NewRotation, bool bSweep, FHitResult* OutHit, ETeleportType Teleport)
{
	if (UpdatedPrimitive)
	{
		const FVector NewDelta = Delta; // local copy at 0x1454B5B53; the engine's ConstrainDirectionToPlane is not called
		return UpdatedPrimitive->MoveComponent(NewDelta, NewRotation, bSweep, OutHit, MoveComponentFlags, Teleport); // vt +0x538 MoveComponentImpl
	}

	return false;
}

// shipping 0x1454C1800
bool FSafeMoveUtil::SafeMoveUpdatedComponent(const FVector& Delta, const FQuat& NewRotation, bool bSweep, FHitResult& OutHit, ETeleportType Teleport)
{
	if (UpdatedPrimitive == nullptr)
	{
		OutHit.Reset(1.f);
		return false;
	}

	bool bMoveResult = false;

	// Scope for move flags
	{
		// Conditionally ignore blocking overlaps (0xC at 0x1454C18FA, cmovne on dword 0x149C5CE10)
		const EMoveComponentFlags IncludeBlockingOverlapsWithoutEvents = (MOVECOMP_NeverIgnoreBlockingOverlaps | MOVECOMP_DisableBlockingOverlapDispatch);
		TGuardValue<EMoveComponentFlags> ScopedFlagRestore(MoveComponentFlags, SafeMoveUtilCVars::MoveIgnoreFirstBlockingOverlap ? MoveComponentFlags : (MoveComponentFlags | IncludeBlockingOverlapsWithoutEvents));
		bMoveResult = MoveUpdatedComponent(Delta, NewRotation, bSweep, &OutHit, Teleport);
	}

	// Handle initial penetrations
	if (OutHit.bStartPenetrating && UpdatedPrimitive)
	{
		const FVector RequestedAdjustment = GetPenetrationAdjustment(OutHit);
		if (ResolvePenetration(RequestedAdjustment, OutHit, NewRotation))
		{
			// Retry original move
			bMoveResult = MoveUpdatedComponent(Delta, NewRotation, bSweep, &OutHit, Teleport);
		}
	}

	return bMoveResult;
}

// shipping 0x1454C19C0 (FRotator::Quaternion 0x141099650, then 0x1454C1800)
bool FSafeMoveUtil::SafeMoveUpdatedComponent(const FVector& Delta, const FRotator& NewRotation, bool bSweep, FHitResult& OutHit, ETeleportType Teleport)
{
	return SafeMoveUpdatedComponent(Delta, NewRotation.Quaternion(), bSweep, OutHit, Teleport);
}
