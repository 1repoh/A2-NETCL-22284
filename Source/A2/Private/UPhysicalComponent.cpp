// @reconstructed
// NOTE: bin0 helper #2 (2026-12-05): all 12 UFUNCTIONs written; no ctor body or virtual overrides in shipping (no virtuals file).
// NOTE: done fully: DisableCollisionLua/SetDefaultCollision/SetTriggerCollision ("NoCollision"/"BlockAll"/"OverlapAll" -> 0x1453be1f0),
// NOTE: HideLuaClientside, ShowLuaClientside, OnHit, OverlapBegin (except the net-event send), OverlapEnd.
// NOTE: left: (1) Luau property-bag writes (0x14463FE20 lookup + 0x144644120 string set / 0x1446443B0 bool set, same open TODO as
// NOTE: AScoreboard/AA2ProgressionButtonActor): SetCollisionProfileProperty body, and HideLua/ShowLua's "isVisible" branch, which is taken when
// NOTE: ULoadedGameMode::bUnknown_0x11D (+0x11D) is set; that branch is still a TODO.
// NOTE: (2) OverlapBegin's server net event (0x145383720, name = 0x145380280(this+0x240) + "_PhysicalComponent_OnServer"), same TODO as UEventComponent.
// NOTE: (3) GetLocalPosition: shared thunk 0x14531e4f0 = ObjectPrefabComponent's ISelectableTransform (+0x230) slot 9 (impl 0x1446dc890), unnamed.
// NOTE: Identified: 0x1437F2740 = USceneComponent::SetVisibility(bool, EVisibilityPropagation) (2 = Propagate), USceneComponent slot 162 = IsVisible,
// NOTE: APawn slot 251 = IsLocallyControlled, AVRPawn +0x1C22 = PlayerIndex.
#include "UPhysicalComponent.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "UNetEventsManager.h"
#include "ULoadedGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

// native thunk 0x145330660, impl 0x14539af50
void UPhysicalComponent::DisableCollisionLua()
{
	SetCollisionProfileProperty(FString("NoCollision"), false);
}

// native thunk 0x14531e4f0 (shared with UEventComponent)
FVector UPhysicalComponent::GetLocalPosition()
{
	// TODO(ida 0x1446dc890): returns ObjectPrefabComponent's ISelectableTransform (+0x230) virtual slot 9 (an FVector); the interface
	// declares no natives yet.
	return FVector::ZeroVector;
}

// native thunk 0x145330a00, impl 0x1453a2c20
void UPhysicalComponent::HideLua()
{
	if (!LoadedGameMode->bUnknown_0x11D) // LoadedGameMode (+0x440) dereferenced unchecked in shipping
	{
		meshComponent->SetVisibility(false, true);
		return;
	}
	// TODO(ida 0x14463FE20 lookup + 0x1446443B0 bool set): write the Luau property "isVisible" = false (property bag at this+0x288).
}

// native thunk 0x145330a20, impl 0x1453a2ce0
void UPhysicalComponent::HideLuaClientside()
{
	if (meshComponent && meshComponent->IsVisible())
	{
		meshComponent->SetVisibility(false, true);
	}
	bClientsideOverride = false;
}

// native thunk 0x1453310b0, impl 0x1453afa60
void UPhysicalComponent::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, const FVector& NormalImpulse, const FHitResult& Hit)
{
	if (ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor))
	{
		OnHitByDisc.Broadcast(Disc);
	}
}

// native thunk 0x145331d10, impl 0x1453b2b20
void UPhysicalComponent::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!LuauComp)
	{
		return;
	}

	if (Disc)
	{
		OnOverlapByDisc.Broadcast(Disc);
		OnTwoWayOverlapByDisc.Broadcast(Disc);
		OnOverlapByDiscSimple.Broadcast();
	}

	if (AVRPawn* Pawn = Cast<AVRPawn>(OtherActor))
	{
		OnOverlapByPlayerSimple.Broadcast();

		AActor* Owner = GetOwner();
		if (Owner && Owner->GetLocalRole() == ROLE_Authority)
		{
			if (Pawn->IsLocallyControlled())
			{
				UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
				// TODO(ida 0x145383720): NetEventsManager-><send int>(<net-event name 0x145380280(this+0x240)> + "_PhysicalComponent_OnServer", Pawn->PlayerIndex);
				(void)NetEventsManager;
			}
		}

		if (Pawn->IsLocallyControlled())
		{
			OnOverlapByPlayerClientside.Broadcast();
		}
		OnOverlapByPlayer.Broadcast(Pawn->PlayerIndex);
	}
}

// native thunk 0x1453320d0, impl 0x1453b2dc0
void UPhysicalComponent::OverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor))
	{
		OnTwoWayOverlapByDisc.Broadcast(Disc);
		OnOverlapEndByDiscSimple.Broadcast();
	}
}

// native thunk 0x145332780, impl 0x1453be880
void UPhysicalComponent::SetDefaultCollision()
{
	SetCollisionProfileProperty(FString("BlockAll"), false);
}

// native thunk 0x1453327a0, impl 0x1453c0c80
void UPhysicalComponent::SetTriggerCollision()
{
	SetCollisionProfileProperty(FString("OverlapAll"), false);
}

// native thunk 0x1453327c0, impl 0x1453c1580
void UPhysicalComponent::ShowLua()
{
	if (!LoadedGameMode->bUnknown_0x11D) // LoadedGameMode (+0x440) dereferenced unchecked in shipping
	{
		meshComponent->SetVisibility(true, true);
		return;
	}
	// TODO(ida 0x14463FE20 lookup + 0x1446443B0 bool set): write the Luau property "isVisible" = true (property bag at this+0x288).
}

// native thunk 0x1453327e0, impl 0x1453c1640
void UPhysicalComponent::ShowLuaClientside()
{
	bClientsideOverride = true;
	if (meshComponent && !meshComponent->IsVisible())
	{
		meshComponent->SetVisibility(true, true);
	}
}

// 0x1453be1f0
void UPhysicalComponent::SetCollisionProfileProperty(FString ProfileName, bool bAlsoSetDefault)
{
	// TODO(ida 0x1453be1f0, 0x14463FE20/0x144644120/0x14463BD40): Luau property bag writes:
	//   if (this+0x2C0 != null) bag(this+0x288)["collisionProfile"] = ProfileName;
	//   if (bAlsoSetDefault) bag(this+0x2D0)["default__collisionProfile"] = ProfileName (added as a new string property, flags 512, if missing).
}
