// @reconstructed
// NOTE: (mc helper #46) The earlier "no game code" NOTE was wrong. The vtable 0x148508280 / tickable sub-vtable 0x148508578 override
// NOTE:   slot 0 with Tick 0x1453f95c0; the ictor 0x14532f1c0 also stores byte +0x50 = 1 (bUnknown50).
// NOTE: Done: RegisterNameTag 0x1453f3800, UnregisterNameTag 0x145404a80, layout +0x40/+0x50 (asserted).
// NOTE: (mc #55) Done: Tick 0x1453f95c0 (sort predicate 0x1453DA440 via IntroSort 0x1453D20C0) and GetStatId 0x140fb5b60 (tickable slot 4,
// NOTE:   returns the empty shipping TStatId). Verified against the bases: primary vtable 0x148508280 differs from UTickableWorldSubsystem's
// NOTE:   0x147F25980 only in slot 0 (the compiler dtor 0x14532f800); tickable slot 5 0x14532f464 is the compiler's `this - 0x30` dtor
// NOTE:   thunk; 0x14532f880 is NOT a slot of this class (it is UNetVarImageLoaderCache's dtor, the next vtable 0x1485085C0).
// NOTE:   Initialize/Deinitialize (slots 88/89) are the shared empty USubsystem bodies 0x1414129a0 / 0x143f7bc00.
// NOTE: Findings: 0x143f835a0 = UWorldSubsystem::GetWorld (Outer IsA UWorld); 0x1437f2410/2440/2470 = USceneComponent::SetUsingAbsolute
// NOTE:   Location/Rotation/Scale (bits 2/3/4 of +0x190, push-model rep indices 8/9/10); 0x1437ef950 = SetRelativeLocationAndRotation(FQuat);
// NOTE:   0x1437f0be0 = SetRelativeScale3D; UTickableWorldSubsystem::Tick is empty in shipping (its checkf is compiled out).
#include "UNameTagSubsystem.h"
#include "Components/SceneComponent.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UNameTagSubsystem, ParkedNameTags) == 0x40, "shipping +0x40 (0x1453f3800)");
static_assert(STRUCT_OFFSET(UNameTagSubsystem, bUnknown50) == 0x50, "shipping +0x50 (ictor 0x14532f1c0)");
static_assert(sizeof(UNameTagSubsystem) == 0x58, "shipping size 0x58");
#endif
static_assert(sizeof(FA2ParkedNameTag) == 0x10, "shipping element stride 16 (0x1453f3800)");

// 0x1453f3800
void UNameTagSubsystem::RegisterNameTag(USceneComponent* NameTag)
{
	GetWorld(); // 0x143f835a0, result unused in shipping
	if (NameTag != nullptr)
	{
		USceneComponent* OriginalParent = NameTag->GetAttachParent(); // +0xB8, read before the moves
		NameTag->SetWorldLocation(FVector::ZeroVector);                // 0x1494bc2e0, no sweep, no teleport
		NameTag->SetUsingAbsoluteLocation(true);                       // 0x1437f2410
		NameTag->SetUsingAbsoluteRotation(true);                       // 0x1437f2440
		NameTag->SetUsingAbsoluteScale(true);                          // 0x1437f2470
		NameTag->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform); // vtable +0x4C8, unk_149543BBC
		NameTag->SetVisibility(false, false);                          // SetVisibility(bool, EVisibilityPropagation) with 1 = DirtyOnly
		ParkedNameTags.Add({ NameTag, OriginalParent });               // +0x40, 0x140fb51c0 growth
	}
}

// 0x145404a80
void UNameTagSubsystem::UnregisterNameTag(USceneComponent* NameTag)
{
	GetWorld(); // 0x143f835a0, result unused in shipping
	if (NameTag != nullptr)
	{
		int32 Index = 0;
		for (; Index < ParkedNameTags.Num(); ++Index)
		{
			if (ParkedNameTags[Index].NameTag == NameTag)
			{
				NameTag->SetUsingAbsoluteLocation(false);
				NameTag->SetUsingAbsoluteRotation(false);
				NameTag->SetUsingAbsoluteScale(false);
				// vtable +0x4B8 = AttachToComponent(Parent, KeepRelativeTransform (dword_149A072B4), NAME_None); result unused.
				NameTag->AttachToComponent(ParkedNameTags[Index].OriginalParent, FAttachmentTransformRules::KeepRelativeTransform);
				NameTag->SetVisibility(true, false); // 1 = EVisibilityPropagation::DirtyOnly
				break;
			}
		}
		// Not found: Index == Num and nothing is removed. RemoveAtSwap(Index) with shrinking (memmove of the last entry, 0x140fb5620).
		if (Index < ParkedNameTags.Num())
		{
			ParkedNameTags.RemoveAtSwap(Index);
		}
	}
}

// 0x1453f95c0 (tickable sub-vtable 0x148508578 slot 0; shipping `this` is the FTickableGameObject base at +0x30). Shows at most 12
// parked name tags, nearest parent first: each one is moved 30 units above its parent along the parent's up vector, faces the viewer,
// and is scaled with distance; tags whose parent is more than 100 units behind the view plane are hidden and detached.
void UNameTagSubsystem::Tick(float DeltaTime)
{
	GetWorld(); // 0x143f835a0, result unused in shipping
	Super::Tick(DeltaTime);
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController(); // 0x14403b600
	if (PlayerController == nullptr)
	{
		return;
	}
	APawn* Pawn = PlayerController->GetPawn(); // +0x2D8
	if (Pawn == nullptr)
	{
		return;
	}
	if (!bUnknown50)
	{
		for (FA2ParkedNameTag& Parked : ParkedNameTags)
		{
			Parked.NameTag->SetVisibility(false); // no null check in shipping; 1 = EVisibilityPropagation::DirtyOnly
		}
		return;
	}

	FVector ViewForward;
	if (AVRPawn* VRPawn = Cast<AVRPawn>(Pawn))
	{
		// vrController +0x1C30 -> vrCamera +0x890 (the camera itself is not null-checked)
		ViewForward = VRPawn->vrController != nullptr ? VRPawn->vrController->vrCamera->GetForwardVector() : FVector::ZeroVector;
	}
	else
	{
		ViewForward = Pawn->GetActorForwardVector(); // RootComponent ? GetForwardVector() : FVector::ForwardVector
	}
	const FVector ViewLocation = Pawn->GetActorLocation();

	// TArray::Sort -> IntroSort 0x1453D20C0; predicate 0x1453DA440 captures ViewLocation by value and reads each parent's
	// ComponentToWorld translation without a null check.
	ParkedNameTags.Sort([ViewLocation](const FA2ParkedNameTag& A, const FA2ParkedNameTag& B)
	{
		return FVector::DistSquared(B.OriginalParent->GetComponentLocation(), ViewLocation)
			> FVector::DistSquared(A.OriginalParent->GetComponentLocation(), ViewLocation);
	});

	int32 Index = 0;
	int32 NumShown = 0;
	for (; Index < ParkedNameTags.Num(); ++Index)
	{
		if (NumShown >= 12)
		{
			break;
		}
		USceneComponent* NameTag = ParkedNameTags[Index].NameTag;
		if (NameTag == nullptr)
		{
			continue;
		}
		USceneComponent* Parent = ParkedNameTags[Index].OriginalParent;
		// Both reads happen before the parent null test below, as in shipping.
		const FVector ParentLocation = Parent->GetComponentLocation();
		const FVector ParentUp = Parent->GetUpVector();
		if (Parent != nullptr && FVector::DotProduct(ViewForward, ParentLocation - ViewLocation) < -100.0)
		{
			NameTag->SetVisibility(false);
			NameTag->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform); // vtable +0x4C8, unk_149543BBC
		}
		else
		{
			++NumShown;
			NameTag->SetVisibility(true);
			const FVector TagLocation = NameTag->GetComponentLocation();
			const FRotator FacingRotation = Parent != nullptr
				? FRotationMatrix::MakeFromXZ(ViewLocation - TagLocation, Parent->GetUpVector()).Rotator()
				: FRotationMatrix::MakeFromX(ViewLocation - TagLocation).Rotator();
			const FVector NewLocation = ParentLocation + ParentUp * 30.0;
			const float Scale = FMath::Clamp((float)FVector::Dist(ViewLocation, TagLocation) * 0.00033333333f + 0.75f, 0.75f, 4.0f);
			const FQuat FacingQuat = FacingRotation.Quaternion(); // built before the location write
			NameTag->SetRelativeLocation(NewLocation);    // inline: SetRelativeLocationAndRotation 0x1437ef950 with the cached relative quat
			NameTag->SetWorldRotation(FacingQuat.Rotator());
			NameTag->SetRelativeScale3D(FVector(Scale));  // 0x1437f0be0
		}
	}
	for (; Index < ParkedNameTags.Num(); ++Index)
	{
		if (USceneComponent* NameTag = ParkedNameTags[Index].NameTag)
		{
			NameTag->SetVisibility(false);
		}
	}
}

// 0x140fb5b60 (tickable sub-vtable slot 4): `mov rax, rdx; ret`, the empty TStatId a shipping (STATS=0) build returns.
TStatId UNameTagSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UNameTagSubsystem, STATGROUP_Tickables);
}
