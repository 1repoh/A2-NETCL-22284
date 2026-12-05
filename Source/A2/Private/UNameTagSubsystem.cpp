// NOTE: (mc helper #46) The earlier "no game code" NOTE was wrong, so the @reconstructed marker is removed. The vtable 0x148508280 /
// NOTE:   tickable sub-vtable 0x148508578 override slot 0 with Tick 0x1453f95c0 (0x7DE+ bytes, walks ParkedNameTags; GetFirstPlayerController
// NOTE:   0x14403b600) and two more slots (0x14532f464, 0x14532f880); the ictor 0x14532f1c0 also stores byte +0x50 = 1 (bUnknown50).
// NOTE: Done: RegisterNameTag 0x1453f3800, UnregisterNameTag 0x145404a80, layout +0x40/+0x50 (asserted).
// NOTE: Left: TODO(ida 0x1453f95c0) Tick and the overridden slots 0x14532f464 / 0x14532f880 (not declared yet). Initialize/Deinitialize
// NOTE:   (slots 88/89) are the shared empty USubsystem bodies 0x1414129a0 / 0x143f7bc00.
// NOTE: Findings: 0x143f835a0 = UWorldSubsystem::GetWorld (Outer IsA UWorld); 0x1437f2410/2440/2470 = USceneComponent::SetUsingAbsolute
// NOTE:   Location/Rotation/Scale (bits 2/3/4 of +0x190, push-model rep indices 8/9/10).
#include "UNameTagSubsystem.h"
#include "Components/SceneComponent.h"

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
