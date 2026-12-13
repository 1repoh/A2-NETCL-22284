// NOTE: mc helper #3 (2026-12-05): all 9 UFUNCTION bodies, the ctor (0x145499de0) and the own virtual overrides
// NOTE:   (BeginPlay 0x1454a2370, Multicast_DropOnSocket_Implementation slot 349 0x1454b5bb0) reconstructed from IDA/disasm.
// NOTE: Impl EAs: DropOnSocket 0x1454a97c0 (IDA had it named DoThingLater), DoThingLater 0x1454a8210, HighlightZone 0x1454b0fb0,
// NOTE:   IsInRange 0x1454b3240, OnSocketedGrabbableGrabbed 0x1454ba6a0, OnZoneBeginOverlap 0x1454bab90, UnhighlightZone 0x1454d1bf0.
// NOTE: OnZoneEndOverlap is empty in shipping (exec thunk 0x1453276d0 calls the COMDAT-folded empty function).
// NOTE: Layout: no non-reflected members (SMC ends 0x5E0, HighlightTimer ends 0x638, size 0x640); asserted below.
// NOTE: Findings: the DropOnSocket debug print is GEngine->AddOnScreenDebugMessage (0x140f9a450, empty in shipping, no GEngine null check).
// NOTE: BeginPlay's last call is UA2AnimationSubsystem::AttachToSocket 0x1453623c0 (guarded against a missing renderer / instance id, see there).
#include "UGrabbableSocketComponent.h"
#include "AVRPawn.h"
#include "APlayerRenderer.h"
#include "UA2AnimationSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "TimerManager.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, SocketName) == 0x5E0, "UGrabbableSocketComponent::SocketName +0x5E0");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, FullSocketBehavior) == 0x5E8, "UGrabbableSocketComponent::FullSocketBehavior +0x5E8");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, EmptyHighlightColor) == 0x5EC, "UGrabbableSocketComponent::EmptyHighlightColor +0x5EC");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, FullHighlightColor) == 0x5FC, "UGrabbableSocketComponent::FullHighlightColor +0x5FC");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, GrabbableHighlightColor) == 0x60C, "UGrabbableSocketComponent::GrabbableHighlightColor +0x60C");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, SocketedGrabbable) == 0x620, "UGrabbableSocketComponent::SocketedGrabbable +0x620");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, ZoneMaterial) == 0x628, "UGrabbableSocketComponent::ZoneMaterial +0x628");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, HighlightTimer) == 0x630, "UGrabbableSocketComponent::HighlightTimer +0x630");
static_assert(sizeof(UGrabbableSocketComponent) == 0x640, "UGrabbableSocketComponent size 0x640");
#endif

// ctor 0x145499de0 (ictor 0x145325a50 tail-jumps here). Starts with FObjectInitializer::Get() -> default ctor.
UGrabbableSocketComponent::UGrabbableSocketComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // +0x42 &= ~2
	FullSocketBehavior = FullSocketDropNew;
	EmptyHighlightColor = FLinearColor(0.2f, 1.0f, 0.2f, 1.0f);
	FullHighlightColor = FLinearColor(1.0f, 0.2f, 0.2f, 1.0f);
	GrabbableHighlightColor = FLinearColor(0.2f, 1.0f, 0.2f, 1.0f);
	SetCollisionProfileName(FName("OverlapOnlyProp")); // 0x143837590, bUpdateOverlaps = true
	SetSimulatePhysics(false);       // 0x143d8ef40 (devirtualized in the ctor): BodyInstance.SetInstanceSimulatePhysics(false, false, false)
	SetGenerateOverlapEvents(true);  // 0x1437a72b0
}

// vslot 118 0x1454a2370
void UGrabbableSocketComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x143813010
	ZoneMaterial = UMaterialInstanceDynamic::Create(GetMaterial(0), GetOwner());
	SetMaterial(0, ZoneMaterial);
	SetVisibility(false); // 0x1437f2740(false, DirtyOnly)
	SetVisibility(true);  // 0x1437f2740(true, DirtyOnly)
	OnComponentBeginOverlap.AddDynamic(this, &UGrabbableSocketComponent::OnZoneBeginOverlap); // 0x145361c20
	if (AVRPawn* Pawn = Cast<AVRPawn>(GetOwner()))
	{
		// 0x1453cfff0 world subsystem, renderer 0x1454ebf90 (+0x944 instance id). Deviation: shipping passes these unchecked; a missing renderer or an
		// instance id of -1 (before the chassis is applied) would crash the editor build's range checks, so the attach is skipped then.
		UA2AnimationSubsystem* AnimationSubsystem = GetWorld()->GetSubsystem<UA2AnimationSubsystem>();
		const APlayerRenderer* Renderer = Pawn->GetRenderer();
		if (AnimationSubsystem != nullptr && Renderer != nullptr && Renderer->AnimationInstanceId != -1)
		{
			AnimationSubsystem->AttachToSocket(Renderer->AnimationInstanceId, SocketName, FMatrix::Identity, this); // 0x1453623c0
		}
	}
}

// native thunk 0x1453267e0, impl 0x1454a8210
void UGrabbableSocketComponent::DoThingLater()
{
	UGrabbableComponent* Grabbable = SocketedGrabbable;
	SocketedGrabbable = nullptr;
	DropOnSocket(Grabbable);
}

// native thunk 0x145326800, impl 0x1454a97c0
bool UGrabbableSocketComponent::DropOnSocket(UGrabbableComponent* Grabbable)
{
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, FString::Printf(TEXT("DROP!  DropOnSocket: %s, auth: %d"), *GetName(), GetOwner()->GetLocalRole() == ROLE_Authority));

	if (Grabbable == SocketedGrabbable)
	{
		return true;
	}

	if (SocketedGrabbable != nullptr)
	{
		if (FullSocketBehavior == FullSocketDropNew)
		{
			return false;
		}
		if (FullSocketBehavior == FullSocketDropOld)
		{
			SocketedGrabbable->GetOwner()->GetRootComponent()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform); // vslot 153
		}
		else if (FullSocketBehavior == FullSocketDestroyOld)
		{
			SocketedGrabbable->GetOwner()->Destroy(); // 0x1434fb6e0(false, true)
		}
	}

	SocketedGrabbable = Grabbable;
	// rules dword 0x01010202 built inline (not the SnapToTargetNotIncludingScale global); vslot 151, socket NAME_None
	Grabbable->GetOwner()->GetRootComponent()->AttachToComponent(this, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, true));
	SocketedGrabbable->OnGrabbed.AddDynamic(this, &UGrabbableSocketComponent::OnSocketedGrabbableGrabbed);
	return true;
}

// native thunk 0x145326ae0, impl 0x1454b0fb0
void UGrabbableSocketComponent::HighlightZone()
{
	// InternalSetTimer 0x143fcc4a0(Handle, Delegate, 2.0f, false, 2.0f): the first delay is passed explicitly.
	GetOwner()->GetWorldTimerManager().SetTimer(HighlightTimer, this, &UGrabbableSocketComponent::UnhighlightZone, 2.0f, false, 2.0f);
	ZoneMaterial->SetVectorParameterValue(FName(TEXT("BaseColor")), SocketedGrabbable != nullptr ? FullHighlightColor : EmptyHighlightColor); // 0x143b283d0
	SetVisibility(true);
}

// native thunk 0x145326b40, impl 0x1454b3240: (Location - ComponentToWorld.Translation) squared, compared with 900.0 (double)
bool UGrabbableSocketComponent::IsInRange(const FVector& Location)
{
	return FVector::DistSquared(GetComponentLocation(), Location) < 900.0;
}

// native thunk 0x145326be0 -> vslot 349 (0x1454b5bb0, tail-jumps to DropOnSocket 0x1454a97c0)
void UGrabbableSocketComponent::Multicast_DropOnSocket_Implementation(UGrabbableComponent* Grabbable)
{
	DropOnSocket(Grabbable);
}

// native thunk 0x145327180, impl 0x1454ba6a0
void UGrabbableSocketComponent::OnSocketedGrabbableGrabbed(UGrabComponent* Grabbable)
{
	if (Grabbable != nullptr)
	{
		UGrabbableComponent* Held = Grabbable->currentGrabbable; // UGrabComponent +0xC0
		if (Held != nullptr && SocketedGrabbable == Held)
		{
			SocketedGrabbable->OnGrabbed.RemoveDynamic(this, &UGrabbableSocketComponent::OnSocketedGrabbableGrabbed);
			SocketedGrabbable = nullptr;
		}
	}
}

// native thunk 0x145327470, impl 0x1454bab90
void UGrabbableSocketComponent::OnZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag(FName("Prop"))) // 0x1434f34a0, ANSI FName
	{
		if (!GetOwner()->GetWorldTimerManager().IsTimerActive(HighlightTimer)) // FindTimer 0x143fc0870, Status != Paused
		{
			HighlightZone();
		}
	}
}

// native thunk 0x1453276d0: empty in shipping
void UGrabbableSocketComponent::OnZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
}

// native thunk 0x1453281b0, impl 0x1454d1bf0
void UGrabbableSocketComponent::UnhighlightZone()
{
	FTimerManager& TimerManager = GetOwner()->GetWorldTimerManager();
	TimerManager.ClearTimer(HighlightTimer); // FindTimer 0x143fc0870 + InternalClearTimer 0x143fcbfb0, then Invalidate
	SetVisibility(false);
}
