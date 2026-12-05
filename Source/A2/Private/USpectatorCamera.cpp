// @reconstructed
// NOTE: Done: all 16 UFUNCTIONs except the name-tag pair (bodies call into UNameTagSubsystem, which declares nothing yet):
// NOTE:   _LuauGetShowNameTags = GetWorld()->GetSubsystem<UNameTagSubsystem>() (0x1454081F0) -> bool at +0x50 (0x141C4F2F0);
// NOTE:   _LuauSetShowNameTags -> setter 0x1453F60F0(Subsystem, Visible). TODO until UNameTagSubsystem declares them.
// NOTE: Non-reflected members (header; layout padded + asserted by nfix #1): 7 multicast delegates +0xE8..+0x178 (ctor; first 3 unnamed), FollowerCount +0x1AC, TOptional follow transition
// NOTE:   +0x1C0 (IsSet +0x230), CurrentFieldOfView +0x290, ManagerPawn +0x190 (who sets it is in BeginPlay/Tick, TODO).
// NOTE: Left: BeginPlay 0x14545b960, EndPlay 0x145461f50, TickComponent 0x145489260 (Super + TODO, queued for IDA); ctor 0x145456350.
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

void USpectatorCamera::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x14545b960)
}

void USpectatorCamera::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// TODO(ida 0x145461f50)
}

void USpectatorCamera::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// TODO(ida 0x145489260): camera smoothing / follow transition.
}

// native thunk 0x14533ff40, impl 0x145490680
bool USpectatorCamera::_LuauGetShowNameTags()
{
	// TODO(ida 0x1454081F0 / 0x141C4F2F0): return GetWorld()->GetSubsystem<UNameTagSubsystem>()-><bool +0x50>;
	return false;
}

// native thunk 0x14533ff70, impl 0x1454906b0
void USpectatorCamera::_LuauSetShowNameTags(bool Visible)
{
	// TODO(ida 0x1453F60F0): GetWorld()->GetSubsystem<UNameTagSubsystem>()-><SetShowNameTags>(Visible);
	(void)Visible;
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
