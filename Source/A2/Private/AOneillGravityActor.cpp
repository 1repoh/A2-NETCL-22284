// @reconstructed
// NOTE: mc helper #30 + #35. All own code real.
// NOTE: Real: ctor 0x14540b760 (FObjectInitializer forwarded, ictor 0x14532f140), BeginPlay (slot 114, 0x145416ec0; inlines
// NOTE:   UpdateRotationVectors), Tick (slot 158, 0x145445190), OnEnterGravityVolume 0x145434830, OnExitGravityVolume 0x145434a50,
// NOTE:   UpdateRotationVectors 0x14544bab0. Dtor 0x14532f660 compiler-generated. SetVisualizersVisibility is a BlueprintImplementableEvent.
// NOTE: Real (mc #35, from the disassembly; Hex-Rays drops the xmm args here): UpdateHardCodedVolume 0x1454154b0, ApplyGravityToPawn
// NOTE:   0x1454198b0, ApplyGravityToComponent 0x14541a120, ApplyGravityToSpectator 0x14541a630, SetPawnGravityModifiers 0x145449600.
// NOTE: Findings: 0x143a1dd50 = UKismetSystemLibrary::GetDisplayName; 0x14102a380 = AActor::SetTickGroup; 0x1411f7970 = TArray::Remove
// NOTE:   (remove all); 0x14109cf20 = FVector::RotateAngleAxis; FVector constants 0x1494BC310 Up / 0x1494BC340 Forward / 0x1494BC370 Right.
// NOTE:   UA2GravityComponent::RemoveGravityModifier takes FString BY VALUE in shipping (callers copy the name; reflection says const&).
// NOTE:   0x140fdf6e0 = FMath::Fmod(float) (FORCENOINLINE); 0x1471c76af = acos (the [-1,1] clamp before it is FMath::Acos(double)'s own);
// NOTE:   0x14403c2a0 = UWorld::GetPlayerControllerIterator; 0x14537dd30 = UA2GravityComponent::UpdateTotalGravity impl;
// NOTE:   0x1453716a0 = GetTotalGravity impl; 0x1453704f0 = GetGravityModifier impl; 0x145378e10 = SetGravityModifier impl.
// NOTE:   The game builds with /fp:fast (UBT default), which is why shipping multiplies by (0.5f / TransitionDegrees) and expands the
// NOTE:   pawn path's GetSafeNormal twice; the arithmetic below is written in shipping's operation order.
// NOTE:   The spectator variant normalizes in place (FVector::Normalize: no == 1 shortcut) and starts from BaseGravityStrength.
// NOTE: Prop paths use UPropMovementComponent::GetGravityComponent 0x1453ea790 (declared by mc #30 with Theo's approval).
// NOTE:   OnEnterGravityVolume: a pawn without a GravityComponent falls through to the prop path (shipping control flow kept).
#include "AOneillGravityActor.h"
#include "AVRPawn.h"
#include "ASpectatorCameraManagerPawn.h"
#include "UA2GravityComponent.h"
#include "UPropMovementComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AOneillGravityActor, VolumeType) == 0x298, "AOneillGravityActor::VolumeType +0x298");
static_assert(STRUCT_OFFSET(AOneillGravityActor, HandReorientationParams) == 0x2C8, "AOneillGravityActor::HandReorientationParams +0x2C8");
static_assert(STRUCT_OFFSET(AOneillGravityActor, StaticMeshRadius) == 0x304, "AOneillGravityActor::StaticMeshRadius +0x304");
static_assert(STRUCT_OFFSET(AOneillGravityActor, RotationAxis) == 0x308, "AOneillGravityActor::RotationAxis +0x308");
static_assert(STRUCT_OFFSET(AOneillGravityActor, ImpactedPawns) == 0x350, "AOneillGravityActor::ImpactedPawns +0x350");
static_assert(STRUCT_OFFSET(AOneillGravityActor, ImpactedPropGravComps) == 0x368, "AOneillGravityActor::ImpactedPropGravComps +0x368");
static_assert(STRUCT_OFFSET(AOneillGravityActor, GravityModifierName) == 0x378, "AOneillGravityActor::GravityModifierName +0x378");
static_assert(STRUCT_OFFSET(AOneillGravityActor, OrientationModifierName) == 0x388, "AOneillGravityActor::OrientationModifierName +0x388");
static_assert(STRUCT_OFFSET(AOneillGravityActor, bLocalPawnInside) == 0x398, "AOneillGravityActor::bLocalPawnInside +0x398");
static_assert(sizeof(AOneillGravityActor) == 0x3A0, "AOneillGravityActor shipping size 0x3A0");
#endif

// 0x14540b760
AOneillGravityActor::AOneillGravityActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	VolumeType = EOneillVolumeType::HARD_CODED_CYLINDER;
	OneillType = EOneillType::POLYHEDRON;
	HandReorientationParams.ReorientationScale = 0.3f;
	HandReorientationParams.LerpIn = 5.0f;
	HandReorientationParams.LerpOut = 0.0f;
	HandReorientationParams.LerpOutRangeDegrees = 10.0f;
	HandReorientationParams.MinHorizontalSwimHandSpeed = 0.5f;
	HandReorientationParams.LingerTime = 0.05f;
	HandReorientationParams.bRequireSurfaceContact = false;
	GravityAxis = EGravityAxis::Y;
	MaxGravityDistance = 100.0f;
	OneillWidth = 100.0f;
	PadOverlap = 100.0f;
	NumberOfSides = 12;
	DegreesPerSide = 0.0f;
	DegreesOffset = 0.0f;
	TransitionDegrees = 5.0f;
	bUseTransitionZoneAsEntranceThreshold = false;
	bLockGravityToOrientation = false;
	bEnableSoccerChin = false;
	bGravityIsAdditive = false;
	ManualReorientationScale = 0.35f;
	ReorientationSpeed = 300.0f;
	ArenaZone = 0.2f;
	ArenaGravityStrength = 0.0f;
	TransitionZone = 0.3f;
	TransitionGravityStrength = 0.0f;
	ThrusterZone = 0.35f;
	ThrusterGravityStrength = 0.0f;
	BaseGravityStrength = 550.0f;
	DisableReorientation = false;
	EnableLerpReorient = false;
	InvertGravity = false;
	DisableSlidingOutsideArenaZones = false;
	StaticMeshRadius = 50.0f;
	RotationAxis = FVector::ZeroVector;
	RotationUp = FVector::ZeroVector;
	RotationLeft = FVector::ZeroVector;
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	bAsyncPhysicsTickEnabled = false;
	SetTickGroup(TG_PostPhysics); // 0x14102a380

	// Append returns FString&, so these pick FString's range operator= (AssignRange(Data, Len), 0x140fc1250) as in shipping.
	GravityModifierName = UKismetSystemLibrary::GetDisplayName(this).Append("_Gravity");
	OrientationModifierName = UKismetSystemLibrary::GetDisplayName(this).Append("_Orientation");
}

// slot 114, 0x145416ec0
void AOneillGravityActor::BeginPlay()
{
	Super::BeginPlay();
	UpdateRotationVectors(); // inlined in shipping
	SetActorTickEnabled(true);
}

// slot 158, 0x145445190
void AOneillGravityActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateHardCodedVolume();
}

namespace
{
	// Inlined twice in 0x1454154b0 (pawn and spectator paths): is Location inside the hard-coded cylinder around Center?
	// The axis distance is checked against PadOverlap + OneillWidth, the radial distance against PadOverlap + MaxGravityDistance.
	bool IsInsideHardCodedCylinder(const AOneillGravityActor& Volume, const FVector& Location, const FVector& Center)
	{
		switch (Volume.GravityAxis)
		{
		case EGravityAxis::X:
			if (FMath::Abs(Location.X - Center.X) <= Volume.PadOverlap + Volume.OneillWidth)
			{
				return FMath::Square(Volume.PadOverlap + Volume.MaxGravityDistance) >= FMath::Square(Center.Z - Location.Z) + FMath::Square(Center.Y - Location.Y);
			}
			return false;
		case EGravityAxis::Y:
			if (FMath::Abs(Location.Y - Center.Y) <= Volume.PadOverlap + Volume.OneillWidth)
			{
				return FMath::Square(Center.Z - Location.Z) + FMath::Square(Center.X - Location.X) <= FMath::Square(Volume.PadOverlap + Volume.MaxGravityDistance);
			}
			return false;
		case EGravityAxis::Z:
			if (FMath::Abs(Location.Z - Center.Z) <= Volume.PadOverlap + Volume.OneillWidth)
			{
				return FMath::Square(Center.Y - Location.Y) + FMath::Square(Center.X - Location.X) <= FMath::Square(Volume.PadOverlap + Volume.MaxGravityDistance);
			}
			return false;
		default:
			return false;
		}
	}

	// Inlined in 0x1454198b0: the pawn flag at +0x1C88 is only written when it changes.
	void SetSlidingAllowed(AVRPawn* Pawn, bool bAllowed)
	{
		if (Pawn->bSlidingAllowed != bAllowed)
		{
			Pawn->bSlidingAllowed = bAllowed;
		}
	}
}

// 0x1454154b0
void AOneillGravityActor::UpdateHardCodedVolume()
{
	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator) // 0x14403c2a0
	{
		APlayerController* PlayerController = Iterator->Get();
		if (PlayerController == nullptr || PlayerController->GetPawn() == nullptr)
		{
			continue;
		}
		if (AVRPawn* Pawn = Cast<AVRPawn>(PlayerController->GetPawn()))
		{
			if (VolumeType != EOneillVolumeType::HARD_CODED_CYLINDER)
			{
				continue;
			}
			const bool bInside = IsInsideHardCodedCylinder(*this, Pawn->GetActorLocation(), GetActorLocation());
			if (bInside)
			{
				ApplyGravityToPawn(Pawn);
			}
			else if (bLocalPawnInside)
			{
				Pawn->GravityComponent->RemoveGravityModifier(GravityModifierName);
				Pawn->GravityComponent->RemoveGravityModifier(OrientationModifierName);
				Pawn->bEnableSoccerChin = true;
			}
			bLocalPawnInside = bInside;
			continue;
		}
		if (ASpectatorCameraManagerPawn* Spectator = Cast<ASpectatorCameraManagerPawn>(PlayerController->GetPawn()))
		{
			// No VolumeType check on this path in shipping.
			const bool bInside = IsInsideHardCodedCylinder(*this, Spectator->GetActorLocation(), GetActorLocation());
			if (bInside)
			{
				ApplyGravityToSpectator(Spectator);
			}
			else if (bLocalPawnInside)
			{
				Spectator->gravityComponent->RemoveGravityModifier(GravityModifierName);
			}
			bLocalPawnInside = bInside;
		}
	}

	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_Client)
	{
		if (VolumeType == EOneillVolumeType::VOLUMES)
		{
			for (AVRPawn* Pawn : ImpactedPawns)
			{
				ApplyGravityToPawn(Pawn);
			}
		}
		for (UA2GravityComponent* GravityComp : ImpactedPropGravComps)
		{
			if (GravityComp)
			{
				ApplyGravityToComponent(GravityComp);
			}
		}
	}
}

// 0x1454198b0
void AOneillGravityActor::ApplyGravityToPawn(AVRPawn* Pawn)
{
	FVector Delta = Pawn->GetActorLocation() - GetActorLocation();
	switch (GravityAxis)
	{
	case EGravityAxis::X:
		Delta.X = 0.0;
		break;
	case EGravityAxis::Y:
		Delta.Y = 0.0;
		break;
	case EGravityAxis::Z:
		Delta.Z = 0.0;
		break;
	}
	const float Distance = Delta.Size();
	// Shipping expands GetSafeNormal twice (two separate 1/sqrt), one copy per direction.
	FVector GravityDir = Delta.GetSafeNormal();
	FVector OrientationDir = Delta.GetSafeNormal();

	float Angle = FMath::RadiansToDegrees((float)FMath::Acos(FVector::DotProduct(GravityDir, RotationUp)));
	if (FVector::DotProduct(GravityDir, RotationLeft) > 0.0)
	{
		Angle = 360.f - Angle;
	}

	bool bInTransition = false;
	if (OneillType == EOneillType::POLYHEDRON)
	{
		const int32 Side = (int32)(Angle / DegreesPerSide);
		const float Remainder = FMath::Fmod(Angle, DegreesPerSide); // 0x140fdf6e0
		const float SideCenter = ((float)Side + 0.5f) * DegreesPerSide;
		float OrientationAngle = SideCenter;
		float GravityAngle = SideCenter;
		float NeighborCenter = 0.f;
		bool bNearEdge = true;
		bool bUseRotatedOrientation = true;
		bool bUseRotatedGravity = true;
		if (Remainder <= TransitionDegrees)
		{
			NeighborCenter = ((float)(Side - 1) + 0.5f) * DegreesPerSide;
			OrientationAngle = FMath::Lerp(NeighborCenter, SideCenter, (TransitionDegrees + Remainder) * (0.5f / TransitionDegrees));
		}
		else if (Remainder >= DegreesPerSide - TransitionDegrees)
		{
			NeighborCenter = ((float)(Side + 1) + 0.5f) * DegreesPerSide;
			OrientationAngle = FMath::Lerp(SideCenter, NeighborCenter, (Remainder - (DegreesPerSide - TransitionDegrees)) * (0.5f / TransitionDegrees));
		}
		else
		{
			bNearEdge = false;
		}

		if (bNearEdge)
		{
			bInTransition = true;
			if (bUseTransitionZoneAsEntranceThreshold)
			{
				if (Pawn->bInTransitionZone)
				{
					const FA2Gravity Current = Pawn->GravityComponent->GetGravityModifier(bLockGravityToOrientation ? GravityModifierName : OrientationModifierName);
					if (Current.bInitialized)
					{
						bUseRotatedOrientation = false;
						OrientationDir = Current.GravityDir;
						if (bLockGravityToOrientation)
						{
							GravityDir = Current.GravityDir;
							bUseRotatedGravity = false;
						}
					}
				}
				GravityAngle = OrientationAngle;
				OrientationAngle = NeighborCenter;
			}
		}
		Pawn->bInTransitionZone = bInTransition;

		const FVector RotatedOrientation = RotationUp.RotateAngleAxis(OrientationAngle, RotationAxis); // 0x14109cf20
		const FVector RotatedGravity = RotationUp.RotateAngleAxis(GravityAngle, RotationAxis);
		if (bUseRotatedOrientation)
		{
			OrientationDir = RotatedOrientation;
		}
		if (bUseRotatedGravity)
		{
			GravityDir = bLockGravityToOrientation ? OrientationDir : RotatedGravity;
		}
	}

	if (InvertGravity)
	{
		GravityDir = -GravityDir;
	}

	const float Ratio = FMath::Clamp(Distance / MaxGravityDistance, 0.f, 1.f);
	FA2Gravity Gravity;
	Gravity.GravityDir = GravityDir;
	Gravity.bInitialized = false;
	Gravity.bIsAdditive = false;
	bool bSeparateOrientation = false;
	if (Ratio <= ArenaZone)
	{
		SetSlidingAllowed(Pawn, true);
		Gravity.GravityScale = ArenaGravityStrength;
		Gravity.bAffectsOrientation = false;
	}
	else
	{
		if (Ratio <= TransitionZone)
		{
			SetSlidingAllowed(Pawn, !DisableSlidingOutsideArenaZones);
			Gravity.GravityScale = TransitionGravityStrength;
		}
		else
		{
			bool bThrusterZone = Ratio <= ThrusterZone;
			if (InvertGravity)
			{
				bThrusterZone = !bThrusterZone;
			}
			SetSlidingAllowed(Pawn, !DisableSlidingOutsideArenaZones);
			Gravity.GravityScale = bThrusterZone ? ThrusterGravityStrength : BaseGravityStrength;
		}
		bSeparateOrientation = !bLockGravityToOrientation && bInTransition;
		Gravity.bAffectsOrientation = !bSeparateOrientation;
	}

	FA2Gravity Orientation;
	Orientation.GravityDir = bSeparateOrientation ? OrientationDir : FVector::ZeroVector;
	Orientation.GravityScale = 0.f;
	Orientation.bAffectsOrientation = bSeparateOrientation;
	Orientation.bInitialized = false;
	Orientation.bIsAdditive = false;
	SetPawnGravityModifiers(Pawn, Gravity, Orientation); // 0x145449600
}

// 0x14541a120
void AOneillGravityActor::ApplyGravityToComponent(UA2GravityComponent* GravityComp)
{
	AActor* PropOwner = GravityComp->GetOwner();
	if (PropOwner == nullptr)
	{
		return;
	}
	UPropMovementComponent* Movement = Cast<UPropMovementComponent>(PropOwner->FindComponentByClass(UPropMovementComponent::StaticClass())); // 0x143505790
	if (Movement && GravityComp->GetTotalGravity().bInitialized && !Movement->bShouldUpdate)
	{
		return;
	}

	FVector Delta = PropOwner->GetActorLocation() - GetActorLocation();
	switch (GravityAxis)
	{
	case EGravityAxis::X:
		Delta.X = 0.0;
		break;
	case EGravityAxis::Y:
		Delta.Y = 0.0;
		break;
	case EGravityAxis::Z:
		Delta.Z = 0.0;
		break;
	}
	const float Distance = Delta.Size();
	FVector Direction = Delta.GetSafeNormal();

	float Angle = FMath::RadiansToDegrees((float)FMath::Acos(FVector::DotProduct(Direction, RotationUp)));
	if (FVector::DotProduct(Direction, RotationLeft) > 0.0)
	{
		Angle = 360.f - Angle;
	}
	if (OneillType == EOneillType::POLYHEDRON)
	{
		const int32 Side = (int32)(Angle / DegreesPerSide);
		Direction = RotationUp.RotateAngleAxis(((float)Side + 0.5f) * DegreesPerSide, RotationAxis);
	}
	if (InvertGravity)
	{
		Direction = -Direction;
	}

	const float Ratio = FMath::Clamp(Distance / MaxGravityDistance, 0.f, 1.f);
	float Strength;
	if (Ratio <= ArenaZone)
	{
		Strength = ArenaGravityStrength;
	}
	else if (Ratio <= TransitionZone)
	{
		Strength = TransitionGravityStrength;
	}
	else
	{
		bool bThrusterZone = Ratio <= ThrusterZone;
		if (InvertGravity)
		{
			bThrusterZone = !bThrusterZone;
		}
		Strength = bThrusterZone ? ThrusterGravityStrength : BaseGravityStrength;
	}

	FA2Gravity Gravity;
	Gravity.GravityDir = Direction;
	Gravity.GravityScale = Strength;
	Gravity.bAffectsOrientation = false;
	Gravity.bInitialized = false;
	Gravity.bIsAdditive = false;
	GravityComp->SetGravityModifier(GravityModifierName, Gravity);
	GravityComp->UpdateTotalGravity(); // 0x14537dd30
}

// 0x14541a630
void AOneillGravityActor::ApplyGravityToSpectator(ASpectatorCameraManagerPawn* Spectator)
{
	FVector Delta = Spectator->GetActorLocation() - GetActorLocation();
	switch (GravityAxis)
	{
	case EGravityAxis::X:
		Delta.X = 0.0;
		break;
	case EGravityAxis::Y:
		Delta.Y = 0.0;
		break;
	case EGravityAxis::Z:
		Delta.Z = 0.0;
		break;
	}
	const float Distance = Delta.Size();
	Delta.Normalize();

	float Angle = FMath::RadiansToDegrees((float)FMath::Acos(FVector::DotProduct(Delta, RotationUp)));
	if (FVector::DotProduct(Delta, RotationLeft) > 0.0)
	{
		Angle = 360.f - Angle;
	}
	FVector Direction = Delta;
	if (OneillType == EOneillType::POLYHEDRON)
	{
		const int32 Side = (int32)(Angle / DegreesPerSide);
		Direction = RotationUp.RotateAngleAxis(((float)Side + 0.5f) * DegreesPerSide, RotationAxis);
	}
	if (InvertGravity)
	{
		Direction = -Direction;
	}

	const float Ratio = FMath::Clamp(Distance / MaxGravityDistance, 0.f, 1.f);
	float Strength = BaseGravityStrength;
	if (Ratio <= ArenaZone)
	{
		Strength = ArenaGravityStrength;
	}
	else if (Ratio <= TransitionZone)
	{
		Strength = TransitionGravityStrength;
	}
	else
	{
		bool bThrusterZone = Ratio <= ThrusterZone;
		if (InvertGravity)
		{
			bThrusterZone = !bThrusterZone;
		}
		if (bThrusterZone)
		{
			Strength = ThrusterGravityStrength;
		}
	}

	FA2Gravity Gravity;
	Gravity.GravityDir = Direction;
	Gravity.GravityScale = Strength;
	Gravity.bAffectsOrientation = false;
	Gravity.bInitialized = false;
	Gravity.bIsAdditive = false;
	Spectator->gravityComponent->SetGravityModifier(GravityModifierName, Gravity);
}

// 0x145449600
void AOneillGravityActor::SetPawnGravityModifiers(AVRPawn* Pawn, const FA2Gravity& Gravity, const FA2Gravity& Orientation)
{
	Pawn->GravityComponent->SetGravityModifier(GravityModifierName, Gravity);
	Pawn->GravityComponent->SetGravityModifier(OrientationModifierName, Orientation);
	if (Pawn->rotationMode != RotationMode)
	{
		Pawn->bQueuedToUpdateRotationMode = true;
		Pawn->QueuedRotationMode = RotationMode;
	}
	Pawn->manualReorientScale = ManualReorientationScale;
	Pawn->smoothReorientationSpeed = ReorientationSpeed;
	Pawn->HandReorientationParams = HandReorientationParams;
	Pawn->bEnableSoccerChin = bEnableSoccerChin;
}

// native thunk 0x145330f90, impl 0x145434830
void AOneillGravityActor::OnEnterGravityVolume(AActor* otherActor)
{
	if (otherActor == nullptr || otherActor == this)
	{
		return;
	}
	if (AVRPawn* Pawn = Cast<AVRPawn>(otherActor))
	{
		if (VolumeType != EOneillVolumeType::VOLUMES)
		{
			return;
		}
		if (Pawn->GravityComponent)
		{
			ImpactedPawns.AddUnique(Pawn);
			if (Pawn->rotationMode != RotationMode)
			{
				Pawn->bQueuedToUpdateRotationMode = true;
				Pawn->QueuedRotationMode = RotationMode;
			}
			Pawn->manualReorientScale = ManualReorientationScale;
			Pawn->smoothReorientationSpeed = ReorientationSpeed;
			Pawn->bEnableSoccerChin = bEnableSoccerChin;
			ApplyGravityToPawn(Pawn);
			return;
		}
	}
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_Client)
	{
		if (UPropMovementComponent* Movement = Cast<UPropMovementComponent>(otherActor->FindComponentByClass(UPropMovementComponent::StaticClass()))) // 0x143505790
		{
			if (UA2GravityComponent* GravityComp = Movement->GetGravityComponent())
			{
				ImpactedPropGravComps.AddUnique(GravityComp);
				ApplyGravityToComponent(GravityComp);
			}
		}
	}
}

// native thunk 0x145331020, impl 0x145434a50
void AOneillGravityActor::OnExitGravityVolume(AActor* otherActor)
{
	if (otherActor == nullptr || otherActor == this)
	{
		return;
	}
	if (AVRPawn* Pawn = Cast<AVRPawn>(otherActor))
	{
		if (ImpactedPawns.Contains(Pawn))
		{
			ImpactedPawns.Remove(Pawn); // 0x1411f7970
			Pawn->GravityComponent->RemoveGravityModifier(GravityModifierName);
			Pawn->GravityComponent->RemoveGravityModifier(OrientationModifierName);
			Pawn->bEnableSoccerChin = true;
		}
	}
	if (ASpectatorCameraManagerPawn* Spectator = Cast<ASpectatorCameraManagerPawn>(otherActor))
	{
		if (ImpactedPropGravComps.Contains(Spectator->gravityComponent))
		{
			Spectator->gravityComponent->RemoveGravityModifier(GravityModifierName);
			ImpactedPropGravComps.Remove(Spectator->gravityComponent);
		}
	}
	if (UPropMovementComponent* Movement = Cast<UPropMovementComponent>(otherActor->FindComponentByClass(UPropMovementComponent::StaticClass())))
	{
		if (UA2GravityComponent* GravityComp = Movement->GetGravityComponent())
		{
			if (ImpactedPropGravComps.Contains(GravityComp))
			{
				GravityComp->RemoveGravityModifier(GravityModifierName);
				ImpactedPropGravComps.Remove(GravityComp);
			}
		}
	}
}

// native thunk 0x145332820, impl 0x14544bab0
void AOneillGravityActor::UpdateRotationVectors()
{
	const FVector* LeftSource;
	switch (GravityAxis)
	{
	case EGravityAxis::X:
		RotationAxis = FVector::ForwardVector;
		RotationUp = FVector::UpVector.RotateAngleAxis(DegreesOffset, RotationAxis);
		LeftSource = &FVector::RightVector;
		break;
	case EGravityAxis::Y:
		RotationAxis = FVector::RightVector;
		RotationUp = FVector::UpVector.RotateAngleAxis(DegreesOffset, RotationAxis);
		LeftSource = &FVector::ForwardVector;
		break;
	case EGravityAxis::Z:
		RotationAxis = FVector::UpVector;
		RotationUp = FVector::RightVector.RotateAngleAxis(DegreesOffset, RotationAxis);
		LeftSource = &FVector::ForwardVector;
		break;
	default:
		return;
	}
	RotationLeft = -LeftSource->RotateAngleAxis(DegreesOffset, RotationAxis);
}
