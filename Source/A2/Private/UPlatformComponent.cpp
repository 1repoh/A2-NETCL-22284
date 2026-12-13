// @reconstructed
// NOTE: (mc helper #31) done: ctor 0x1453d8370, BeginPlay 0x1453df280, TickComponent 0x1453fd330; layout asserted. Nothing left.
// NOTE: Slots verified against the USceneComponent vtable: only 0 (implicit dtor 0x145333e50), 118 (BeginPlay) and 121 (TickComponent)
// NOTE:   differ (190 slots each). No UFUNCTIONs.
// NOTE: Moves the owning actor back and forth between startPos and endPos (owner-relative, converted to world space at BeginPlay):
// NOTE:   Alpha ping-pongs in [0, 1] at `speed` per second, reflecting at both ends. Non-reflected members +0x264/+0x268/+0x270/+0x288 named
// NOTE:   from that use (INFERRED).
#include "UPlatformComponent.h"
#include "GameFramework/Actor.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(USceneComponent) == 0x230, "USceneComponent shipping size 0x230");
static_assert(STRUCT_OFFSET(UPlatformComponent, startPos) == 0x230, "shipping +0x230");
static_assert(STRUCT_OFFSET(UPlatformComponent, endPos) == 0x248, "shipping +0x248");
static_assert(STRUCT_OFFSET(UPlatformComponent, speed) == 0x260, "shipping +0x260");
static_assert(STRUCT_OFFSET(UPlatformComponent, Alpha) == 0x264, "shipping +0x264");
static_assert(STRUCT_OFFSET(UPlatformComponent, bMovingForward) == 0x268, "shipping +0x268");
static_assert(STRUCT_OFFSET(UPlatformComponent, WorldStartPos) == 0x270, "shipping +0x270");
static_assert(STRUCT_OFFSET(UPlatformComponent, WorldEndPos) == 0x288, "shipping +0x288");
static_assert(sizeof(UPlatformComponent) == 0x2A0, "UPlatformComponent shipping size 0x2A0");
#endif

// 0x1453d8370: default ctor (FObjectInitializer::Get() 0x1413785e0 -> USceneComponent 0x1437c1b50). +0x42 |= 2 =
// PrimaryComponentTick.bCanEverTick; one qword store 0x3F800000 at +0x260 = speed 1.0f + Alpha 0.0f; +0x268 = 1 (bMovingForward).
UPlatformComponent::UPlatformComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	speed = 1.f;
}

// slot 118, 0x1453df280: Super (0x143709dd0); Owner = OwnerPrivate (+0x98, no null check); its transform is AActor::GetActorTransform
// inlined (RootComponent +0x1A8 ? ComponentToWorld +0x1D0 : FTransform::Identity), resolved once and read through the reference
// for both points; FTransform::TransformPosition inlined (scale, quat rotate, translate).
void UPlatformComponent::BeginPlay()
{
	Super::BeginPlay();
	const FTransform& OwnerTransform = GetOwner()->GetActorTransform();
	WorldStartPos = OwnerTransform.TransformPosition(startPos);
	WorldEndPos = OwnerTransform.TransformPosition(endPos);
}

// slot 121, 0x1453fd330: Super (0x14372c3c0); Alpha += (bMovingForward ? DeltaTime : -DeltaTime) * speed (sign flip = xor 0x80000000
// mask 0x147350060). Alpha > 1.0f (0x14733d7ec) -> Alpha = 2.0f (0x147366f50) - Alpha; else Alpha < 0 (comiss/jae: also taken for NaN)
// -> Alpha = -Alpha; both reflections toggle bMovingForward. Then AActor::SetActorLocation (0x14351a8c0) on OwnerPrivate with
// Lerp(WorldStartPos, WorldEndPos, (double)Alpha) = Start + (End - Start) * Alpha, bSweep false, no hit result, ETeleportType::None.
void UPlatformComponent::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	const float Step = bMovingForward ? DeltaTime : -DeltaTime;
	Alpha += Step * speed;
	if (Alpha > 1.f)
	{
		Alpha = 2.f - Alpha;
		bMovingForward = !bMovingForward;
	}
	else if (!(Alpha >= 0.f))
	{
		Alpha = -Alpha;
		bMovingForward = !bMovingForward;
	}
	GetOwner()->SetActorLocation(FMath::Lerp(WorldStartPos, WorldEndPos, Alpha), false, nullptr, ETeleportType::None);
}
