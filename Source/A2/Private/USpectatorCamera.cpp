// @reconstructed
// NOTE: Done: all 16 UFUNCTIONs (name-tag pair through UNameTagSubsystem +0x40 / +0x50), BeginPlay 0x14545b960, EndPlay 0x145461f50.
// NOTE: Non-reflected members (header; layout padded + asserted by nfix #1): 7 multicast delegates +0xE8..+0x178 (ctor; first 3 unnamed), FollowerCount +0x1AC, TOptional follow transition
// NOTE:   +0x1C0 (IsSet +0x230), CurrentFieldOfView +0x290, ManagerPawn +0x190 (no writer in this class; set from outside).
// NOTE: TickComponent 0x145489260 (transition blend 0x1454ad320 + spring smoothing 0x1454855d0) done. The ctor 0x145456350 is the member-initializer default.
// NOTE: GetNearClippingPlane / SetNearClippingPlane read/write the engine global at 0x1494BCAE4 (= GNearClippingPlane).
#include "USpectatorCamera.h"
#include "AModuleSlot.h"
#include "ASpectatorCameraManagerPawn.h"
#include "Engine/World.h"
#include "Engine/HitResult.h"
#include "Engine/EngineTypes.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/PlayerController.h"
#include "Components/SceneComponent.h"
#include "Components/PrimitiveComponent.h"
#include "UObject/UObjectIterator.h"
#include "UNameTagSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameStateBase.h"

// 0x14545b960
void USpectatorCamera::BeginPlay()
{
	Super::BeginPlay(); // 0x143709dd0
	if (AGameStateBase* GameState = UGameplayStatics::GetGameState(this)) // 0x14391e1e0 (world +0x160)
	{
		AddTickPrerequisiteActor(GameState); // vtable +0x470
	}
	// Three lambdas capturing this re-apply the hide-nearest-head setting to the manager pawn (functors 0x14856E168 / 0x14856E1D0,
	// bodies 0x14544f3e0 / 0x1454621b0): +0xE8 (with the transition by value), OnFollowerAdded (+0x130), OnStoppedFollowing (+0x178).
	UnknownDelegate_0E8.AddLambda([this](FFollowTransition)
	{
		SetHideNearestHead(HideNearestHead);
	});
	OnFollowerAdded.AddLambda([this]()
	{
		SetHideNearestHead(HideNearestHead);
	});
	OnStoppedFollowing.AddLambda([this]()
	{
		SetHideNearestHead(HideNearestHead);
	});
}

// 0x145461f50: every delegate is cleared (0x14113a9b0), then Super.
void USpectatorCamera::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnknownDelegate_0E8.Clear();
	UnknownDelegate_100.Clear();
	UnknownDelegate_118.Clear();
	OnFollowerAdded.Clear();
	OnFollowerRemoved.Clear();
	OnStartedFollowing.Clear();
	OnStoppedFollowing.Clear();
	Super::EndPlay(EndPlayReason); // 0x143715a90
}

namespace
{
	// 0x1454ad320 (t, P1x, 1 - P2x): cubic Bezier ease (control points (0,0) (P1x,0) (P2x,1) (1,1)); the curve parameter for x = t is
	// found by bisection to 1e-4, then the y of that parameter is returned.
	float SpectatorTransitionEase(float T, float P1X, float OneMinusP2X)
	{
		float Hi = 1.0f;
		float Lo = 0.0f;
		do
		{
			const float S = Hi + Lo;
			const float S2 = S * S;
			const float S3Eighth = S2 * (S * 0.125f);
			const float X = ((S3Eighth * 3.0f - S2 * 1.5f) + S * 1.5f) * P1X + (S2 * 0.75f - S3Eighth * 3.0f) * (1.0f - OneMinusP2X) + S3Eighth;
			if (X >= T)
			{
				Hi = S * 0.5f;
			}
			else
			{
				Lo = S * 0.5f;
			}
		}
		while (Hi - Lo > 0.000099999997f);
		const float S = Hi + Lo;
		return (S * S) * 0.75f - (((S * S) * S) * 0.125f + ((S * S) * S) * 0.125f);
	}

	FVector OwnerRootLocation(const UActorComponent* Component)
	{
		const USceneComponent* Root = Component->GetOwner()->GetRootComponent();
		return Root ? Root->GetComponentLocation() : FVector::ZeroVector;
	}

	FRotator OwnerRootRotation(const UActorComponent* Component)
	{
		const USceneComponent* Root = Component->GetOwner()->GetRootComponent();
		return Root ? Root->GetComponentRotation() : FRotator::ZeroRotator;
	}
}

// 0x145489260
void USpectatorCamera::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14372c3c0
	AActor* Owner = GetOwner(); // +0x98

	if (Transition.IsSet()) // +0x230
	{
		FFollowTransition& Blend = Transition.GetValue();
		const float T = (float)((GetWorld()->GetTimeSeconds() - Blend.StartTime) / Blend.PositionBlendTime); // world +0x6C0
		if (T < 1.0f)
		{
			const float Alpha = SpectatorTransitionEase(T, Blend.RotationBlendTime, Blend.FieldOfViewBlendTime);
			const FVector To = OwnerRootLocation(followedCamera);
			const FVector From = OwnerRootLocation(Blend.FromCamera);
			Owner->SetActorLocation((To - From) * Alpha + From, false, nullptr, ETeleportType::None); // 0x14351a8c0
			const USceneComponent* FollowedRoot = followedCamera->GetOwner()->GetRootComponent();
			const FQuat ToRotation = FollowedRoot ? FollowedRoot->GetComponentQuat() : FQuat::Identity;
			Owner->SetActorRotation(FQuat::Slerp(Blend.StartRotation, ToRotation, Alpha).GetNormalized(), ETeleportType::None); // 0x14351b7a0
			CurrentFieldOfView = (followedCamera->fieldOfView - Blend.StartFieldOfView) * Alpha + Blend.StartFieldOfView; // +0x290
			return;
		}
		Transition.Reset();
	}

	if (followedCamera != nullptr) // +0x248
	{
		cameraPosition = OwnerRootLocation(followedCamera); // +0xA8
		Owner->SetActorLocation(cameraPosition, false, nullptr, ETeleportType::None);
		cameraRotation = OwnerRootRotation(followedCamera).Quaternion(); // +0xC0
		Owner->SetActorRotation(OwnerRootRotation(followedCamera), ETeleportType::None); // 0x14351b7f0
		fieldOfView = followedCamera->CurrentFieldOfView; // +0xE0 <- followed +0x290
		CurrentFieldOfView = followedCamera->CurrentFieldOfView;
		return;
	}

	// Free camera: critically damped springs from the owner's transform / the current FOV toward cameraPosition / cameraRotation /
	// fieldOfView (0x1454855d0).
	const FVector CurrentPosition = OwnerRootLocation(this);
	const FQuat CurrentRotation = OwnerRootRotation(this).Quaternion();
	if (cameraRotation.X == 0.0 && cameraRotation.Y == 0.0 && cameraRotation.Z == 0.0 && cameraRotation.W == 0.0)
	{
		cameraRotation = FQuat::Identity;
	}

	// Position: omega = 4 ln 2 / positionSmoothing (+0x198), half of it as the decay rate.
	{
		const float InvTime = 1.0f / (positionSmoothing + 0.0000000099999999f);
		const float Omega = InvTime * 2.7725887f;
		const float HalfOmega = Omega * 0.5f;
		const FVector Goal = cameraPosition; // + Omega * GoalVelocity(0) / (InvTime^2 * 1.9218121)
		const FVector X = CurrentPosition - Goal;
		const FVector Temp = X * HalfOmega + SmoothedPositionVelocity;
		const float Decay = FMath::Exp(-(HalfOmega * DeltaTime));
		const FVector NewPosition = (Temp * DeltaTime + X) * Decay + Goal;
		SmoothedPositionVelocity = (SmoothedPositionVelocity - Temp * HalfOmega * DeltaTime) * Decay; // +0x260
		Owner->SetActorLocation(NewPosition, false, nullptr, ETeleportType::None);
	}

	// Rotation: spring on the rotator of Goal^-1 * Current (degrees), skipped inside rotationDeadzone (+0x1A4).
	{
		FQuat NewRotation = CurrentRotation;
		const double Dot = CurrentRotation.X * cameraRotation.X + CurrentRotation.Y * cameraRotation.Y + CurrentRotation.Z * cameraRotation.Z + CurrentRotation.W * cameraRotation.W;
		const double AngleDeg = FMath::Acos(FMath::Clamp((Dot + Dot) * Dot - 1.0, -1.0, 1.0)) * 57.29577951308232;
		// The second test is the size of FRotator(SmoothedRotationVelocity).Quaternion(), i.e. always ~1 >= 0.01 (as in shipping).
		if (AngleDeg > rotationDeadzone || FRotator(SmoothedRotationVelocity.X, SmoothedRotationVelocity.Y, SmoothedRotationVelocity.Z).Quaternion().Size() >= 0.009999999776482582)
		{
			const FQuat Delta = cameraRotation.Inverse() * CurrentRotation;
			const FRotator Zero = FQuat::Identity.Rotator();
			const FRotator DeltaRot = Delta.Rotator();
			const float Omega = 1.3862944f / (rotationSmoothing + 0.0000000099999999f);
			const FVector X(DeltaRot.Pitch - Zero.Pitch, DeltaRot.Yaw - Zero.Yaw, DeltaRot.Roll - Zero.Roll);
			const FVector Temp = X * Omega + SmoothedRotationVelocity;
			const float Decay = FMath::Exp(-(Omega * DeltaTime));
			const FVector NewDelta = (Temp * DeltaTime + X) * Decay + FVector(Zero.Pitch, Zero.Yaw, Zero.Roll);
			NewRotation = cameraRotation * FRotator(NewDelta.X, NewDelta.Y, NewDelta.Z).Quaternion();
			SmoothedRotationVelocity = (SmoothedRotationVelocity - Temp * Omega * DeltaTime) * Decay; // +0x278
		}
		Owner->SetActorRotation(NewRotation, ETeleportType::None);
	}

	// Field of view: omega = 2 ln 2 / fieldOfViewSmoothing (+0x1A0).
	{
		const float Omega = 1.3862944f / (fieldOfViewSmoothing + 0.0000000099999999f);
		const float Decay = FMath::Exp(-(Omega * DeltaTime));
		const float X = CurrentFieldOfView - fieldOfView;
		const float Temp = X * Omega + FieldOfViewVelocity;
		CurrentFieldOfView = (Temp * DeltaTime + X) * Decay + fieldOfView; // +0x290
		FieldOfViewVelocity = (FieldOfViewVelocity - Temp * Omega * DeltaTime) * Decay; // +0x294
	}
}

// native thunk 0x14533ff40, impl 0x145490680
bool USpectatorCamera::_LuauGetShowNameTags()
{
	return GetWorld()->GetSubsystem<UNameTagSubsystem>()->bUnknown50; // 0x1454081f0, bool +0x50 (0x141c4f2f0)
}

// native thunk 0x14533ff70, impl 0x1454906b0
void USpectatorCamera::_LuauSetShowNameTags(bool Visible)
{
	// 0x1453f60f0: when the value changes, every registered tag (+0x40 array, 16-byte entries) gets SetVisibility 0x1437f2740(Visible);
	// the flag +0x50 is stored in every case.
	UNameTagSubsystem* NameTags = GetWorld()->GetSubsystem<UNameTagSubsystem>();
	if (Visible != NameTags->bUnknown50)
	{
		for (const FA2ParkedNameTag& Tag : NameTags->ParkedNameTags)
		{
			Tag.NameTag->SetVisibility(Visible); // 0x1437f2740 (bPropagateToChildren = false)
		}
	}
	NameTags->bUnknown50 = Visible;
}

// native thunk 0x14533d7d0, impl 0x14545e0b0
FRayHit USpectatorCamera::CastRay(const FVector& Start, const FVector& End) const
{
	FRayHit Result;
	FHitResult Hit;
	Result.Successful = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility,
		FCollisionQueryParams::DefaultQueryParam, FCollisionResponseParams::DefaultResponseParam);
	Result.Position = Hit.ImpactPoint;
	Result.Normal = Hit.ImpactNormal;
	return Result;
}

// native thunk 0x14533d900, impl 0x14545e1f0
FRayHit USpectatorCamera::CastRayFromMouse() const
{
	FRayHit Result;
	FHitResult Hit;
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	Result.Successful = PC->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), false, Hit);
	Result.Position = Hit.ImpactPoint;
	Result.Normal = Hit.ImpactNormal;
	if (Result.Successful)
	{
		// SpectatorCamera.cpp:67, LogTemp Warning
		UE_LOG(LogTemp, Warning, TEXT("Hit: %s, %s"), *Hit.GetComponent()->GetName(), *Hit.GetComponent()->GetOwner()->GetName());
	}
	return Result;
}

// native thunk 0x14533da30, impl 0x145464080
void USpectatorCamera::FollowCamera(const USpectatorCamera* camera)
{
	USpectatorCamera* Target = const_cast<USpectatorCamera*>(camera);
	if (Target == nullptr)
	{
		Transition.Reset();
		if (followedCamera != nullptr)
		{
			--followedCamera->FollowerCount;
			followedCamera->OnFollowerRemoved.Broadcast();
			OnStoppedFollowing.Broadcast();
		}
		followedCamera = nullptr;
	}

	if (followedCamera != Target)
	{
		if (followedCamera != nullptr)
		{
			--followedCamera->FollowerCount;
			followedCamera->OnFollowerRemoved.Broadcast();
			OnStoppedFollowing.Broadcast();
		}
		if (Target != nullptr)
		{
			++Target->FollowerCount;
			OnStartedFollowing.Broadcast();
			Target->OnFollowerAdded.Broadcast();

			FFollowTransition NewTransition;
			NewTransition.PositionBlendTime = 0.5f;
			NewTransition.RotationBlendTime = 0.5f;
			NewTransition.FieldOfViewBlendTime = 0.5f;
			NewTransition.StartTime = GetWorld()->TimeSeconds;
			USceneComponent* Root = GetOwner()->GetRootComponent();
			NewTransition.StartPosition = Root ? Root->GetComponentLocation() : FVector::ZeroVector;
			NewTransition.StartRotation = (Root ? Root->GetComponentRotation() : FRotator::ZeroRotator).Quaternion();
			NewTransition.StartFieldOfView = fieldOfView;
			NewTransition.Name = TEXT("");
			NewTransition.FromCamera = followedCamera != nullptr ? followedCamera.Get() : this;
			Transition = NewTransition;
		}
		followedCamera = Target;
	}
}

// native thunk 0x14533dac0, impl 0x145464d90
AModuleSlot* USpectatorCamera::GetClosestGamemodeSlot()
{
	TArray<AModuleSlot*> Slots;
	for (TObjectIterator<AModuleSlot> It; It; ++It)
	{
		Slots.Add(*It);
	}

	AModuleSlot* Closest = nullptr;
	double ClosestDistance = INFINITY;
	for (AModuleSlot* Slot : Slots)
	{
		if (Slot == nullptr)
		{
			continue;
		}
		const double Distance = FVector::Dist(Slot->GetActorLocation(), cameraPosition);
		if (Closest == nullptr || Distance < ClosestDistance)
		{
			Closest = Slot;
			ClosestDistance = Distance;
		}
	}
	return Closest;
}

// native thunk 0x14533daf0 (inline)
float USpectatorCamera::GetCurrentFieldOfView() const
{
	return CurrentFieldOfView;
}

// native thunk 0x14533db10 (inline)
float USpectatorCamera::GetNearClippingPlane()
{
	return GNearClippingPlane;
}

// native thunk 0x14533dbb0, impl 0x145468c50
FVector USpectatorCamera::GetSmoothedPosition()
{
	USceneComponent* Root = GetOwner()->GetRootComponent();
	return Root ? Root->GetComponentLocation() : FVector::ZeroVector;
}

// native thunk 0x14533dbf0, impl 0x145468cc0
FQuat USpectatorCamera::GetSmoothedRotation()
{
	USceneComponent* Root = GetOwner()->GetRootComponent();
	return (Root ? Root->GetComponentRotation() : FRotator::ZeroRotator).Quaternion();
}

// native thunk 0x14533e120 (inline)
bool USpectatorCamera::IsFollowed() const
{
	return FollowerCount > 0;
}

// native thunk 0x14533e150, impl 0x143ee67c0
bool USpectatorCamera::IsTransitioning() const
{
	return Transition.IsSet();
}

// native thunk 0x14533e180, impl 0x14546dd70
void USpectatorCamera::LookAt(const FVector& Target, const FVector& UpVector)
{
	const FVector Forward = (Target - cameraPosition).GetSafeNormal();
	const FVector Right = (UpVector ^ Forward).GetSafeNormal();
	const FVector Up = Forward ^ Right;
	cameraRotation = FMatrix(Forward, Right, Up, FVector::ZeroVector).ToQuat();
}

// native thunk 0x14533e270, impl 0x14546e060
void USpectatorCamera::LookAtBasic(const FVector& Target)
{
	cameraRotation = FRotationMatrix::MakeFromX(Target - cameraPosition).Rotator().Quaternion();
}

// native thunk 0x14533f220, impl 0x145483150
void USpectatorCamera::SetHideNearestHead(bool Value)
{
	if (followedCamera == nullptr && (isCameraActive || FollowerCount > 0))
	{
		ManagerPawn->SetHideNearestHead(Value); // impl 0x1454C4FC0
	}
	HideNearestHead = Value;
}

// native thunk 0x14533fc70, impl 0x145483540
void USpectatorCamera::SetNearClippingPlane(float Value)
{
	GNearClippingPlane = Value;
}

// ctor 0x145456350 (shipping; UActorComponent() first)
USpectatorCamera::USpectatorCamera()
{
	PrimaryComponentTick.bCanEverTick = true;        // byte +0x42 |= 2
	PrimaryComponentTick.TickGroup = TG_PostPhysics; // byte +0x40 = 4
	fieldOfView = 90.f;            // +0xE0
	positionSmoothing = 0.1f;      // +0x198
	rotationSmoothing = 0.1f;      // +0x19C
	fieldOfViewSmoothing = 0.1f;   // +0x1A0
	rotationDeadzone = 0.f;        // +0x1A4
}
