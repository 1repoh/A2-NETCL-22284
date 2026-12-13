// @reconstructed
// NOTE: Done (bin1 #13): SetAnimationAttachment 0x1453dc280, ClearAnimationAttachment 0x1453e7ac0 (+ members +0x5F8/+0x5FC).
// NOTE: Done (mc #37): ctor 0x1453d74a0 (ictor 0x1452db440 passes the initializer through to UStaticMeshComponent ctor 0x14380adf0),
// NOTE:   GetCosmeticLoadout: exec thunk 0x14484ce80 calls IA2CosmeticInterface slot 2; this class's I-vtable 0x148470530 (+0x5E0)
// NOTE:   slot 2 = 0x141019a50 `mov rax,[rcx+8]` -> +0x5E8 = CosmeticLoadout. Layout asserted below.
#include "UA2BatchableStaticMeshComponent.h"
#include "UA2AnimationSubsystem.h"
#include "UA2CosmeticLoadout.h"
#include "Engine/World.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2BatchableStaticMeshComponent, CosmeticLoadout) == 0x5E8, "shipping +0x5E8");
static_assert(STRUCT_OFFSET(UA2BatchableStaticMeshComponent, AnimationSubsystem) == 0x5F0, "shipping +0x5F0");
static_assert(STRUCT_OFFSET(UA2BatchableStaticMeshComponent, AnimationInstanceId) == 0x5F8, "shipping +0x5F8");
static_assert(STRUCT_OFFSET(UA2BatchableStaticMeshComponent, AnimationSocketName) == 0x5FC, "shipping +0x5FC");
#endif

// 0x1453d74a0. Member defaults (+0x5E8/+0x5F0 null, +0x5F8 -1, +0x5FC NAME_None) are the header initializers.
UA2BatchableStaticMeshComponent::UA2BatchableStaticMeshComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	CosmeticLoadout = CreateDefaultSubobject<UA2CosmeticLoadout>("A2CosmeticLoadout"); // ANSI name 0x14855ce68, 0x1412cb380
}

// native thunk 0x14484ce80 (IA2CosmeticInterface slot 2 = 0x141019a50)
UA2CosmeticLoadout* UA2BatchableStaticMeshComponent::GetCosmeticLoadout()
{
	return CosmeticLoadout;
}

// 0x1453dc280. GetWorld() is the inlined UActorComponent::GetWorld (WorldPrivate +0xA0, else GetWorld_Uncached);
// 0x1453cfff0 = UWorld::GetSubsystem<UA2AnimationSubsystem> (World +0x838, no null check on the world).
void UA2BatchableStaticMeshComponent::SetAnimationAttachment(int32 InInstanceId, FName InSocketName)
{
	if (AnimationSubsystem == nullptr)
	{
		AnimationSubsystem = GetWorld()->GetSubsystem<UA2AnimationSubsystem>();
	}
	AnimationInstanceId = InInstanceId; // +0x5F8
	AnimationSocketName = InSocketName; // +0x5FC
}

// 0x1453e7ac0
void UA2BatchableStaticMeshComponent::ClearAnimationAttachment()
{
	AnimationInstanceId = -1;
	AnimationSocketName = NAME_None;
}
