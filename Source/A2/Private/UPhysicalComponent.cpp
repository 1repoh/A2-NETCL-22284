// @reconstructed
// NOTE: bin0 helper #2 (2026-12-05): all 12 UFUNCTIONs written; no ctor body or virtual overrides in shipping (no virtuals file).
// NOTE: done fully: DisableCollisionLua/SetDefaultCollision/SetTriggerCollision ("NoCollision"/"BlockAll"/"OverlapAll" -> 0x1453be1f0),
// NOTE: HideLuaClientside, ShowLuaClientside, OnHit, OverlapBegin (except the net-event send), OverlapEnd.
// NOTE: The Luau property bag is the behavior's gameData (+0x288) / serverData (+0x2D0) through the ULuauBehavior helpers.
// NOTE: (3) GetLocalPosition: shared thunk 0x14531e4f0 = ObjectPrefabComponent's ISelectableTransform (+0x230) slot 9 (impl 0x1446dc890), unnamed.
// NOTE: Identified: 0x1437F2740 = USceneComponent::SetVisibility(bool, EVisibilityPropagation) (2 = Propagate), USceneComponent slot 162 = IsVisible,
// NOTE: APawn slot 251 = IsLocallyControlled, AVRPawn +0x1C22 = PlayerIndex.
#include "UPhysicalComponent.h"
#include "AModuleSlot.h"
#include "UPrefabComponent.h"
#include "ULoadedGameMode.h"
#include "NetVarStore.h"
#include "NetVarRef.h"
#include "NetworkedObjectPrefab.h"
#include "UNetEventsManager.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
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
	// 0x1446dc890 (ISelectableTransform slot 9 of the prefab): the actor's location in its gamemode slot's space
	if (ObjectPrefabComponent == nullptr || ObjectPrefabComponent->actor == nullptr)
	{
		return FVector::ZeroVector;
	}
	const FVector World = ObjectPrefabComponent->actor->GetActorLocation();
	AActor* Slot = ObjectPrefabComponent->Gamemode != nullptr ? ObjectPrefabComponent->Gamemode->AttachedSlot.Get() : nullptr;
	return Slot != nullptr && Slot->GetRootComponent() != nullptr ? Slot->GetRootComponent()->GetComponentTransform().InverseTransformPosition(World) : World;
}

// native thunk 0x145330a00, impl 0x1453a2c20
void UPhysicalComponent::HideLua()
{
	if (!LoadedGameMode->bUnknown_0x11D) // LoadedGameMode (+0x440) dereferenced unchecked in shipping
	{
		meshComponent->SetVisibility(false, true);
		return;
	}
	SetGameDataBool(FName("isVisible"), false); // +0x288, 0x14463FE20 + 0x1446443B0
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
				// 0x145380280(RootRef) = GetPrefabNode(RootRef.Id)->GetData() (data +0x10 Idx); SendEvent<int32> 0x145383720
				// Clone safety (deviation): shipping has no check; its prefab refs are always bound. Unbound level-placed components skip the send.
				if (IsNetworkReady())
				{
					NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + FString("_PhysicalComponent_OnServer"), (int32)Pawn->PlayerIndex);
				}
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
	SetGameDataBool(FName("isVisible"), true); // +0x288, 0x14463FE20 + 0x1446443B0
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
	if (GameDataRef.Holder != nullptr) // +0x2C0
	{
		SetGameDataString(FName("collisionProfile"), ProfileName); // +0x288, 0x14463fe20 + 0x144644120
	}
	if (bAlsoSetDefault && ServerDataRef.Holder != nullptr) // +0x2D0
	{
		const FName DefaultKey("default__collisionProfile");
		if (TOptional<FNetVarRef> Leaf = ServerDataRef.FindLeaf(DefaultKey, false))
		{
			NetVarSetString(Leaf.GetValue(), ProfileName);
		}
		else
		{
			// added as a new string property (0x14463bd40), then set
			const FNetVarRef Added = FNetVarRef::AddChild(ServerDataRef, NetVarMakeStringNode(DefaultKey));
			NetVarSetString(Added, ProfileName);
		}
	}
}

// 0x1453b0bb0
void UPhysicalComponent::HandleOverlapOnServer(int32 PlayerIndex)
{
	OnOverlapByPlayerServer.Broadcast(PlayerIndex); // +0x4E0
}

// slot 195, 0x1453ac180 (no Super call). Unless the client-side override is active, the mesh follows "isVisible"; a non-empty
// "collisionProfile" is applied to the collider. Both leaves are IsSet-checked here.
void UPhysicalComponent::LuauSlot195_OnGameDataChanged()
{
	auto LeafNode = [](const TOptional<FNetVarRef>& Ref) -> FNetworkedVariable*
	{
		const FNetVarId& Id = Ref.GetValue().Id;
		return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	};
	if (!bClientsideOverride) // +0x501
	{
		TOptional<FNetVarRef> VisibleRef = GameDataRef.FindLeaf(FName("isVisible"), false); // +0x288
		if (meshComponent != nullptr) // +0x4F8
		{
			if (VisibleRef.IsSet())
			{
				const bool bShouldBeVisible = static_cast<FNetworkedBool*>(LeafNode(VisibleRef))->Value;
				if (meshComponent->IsVisible() != bShouldBeVisible) // USceneComponent slot 162
				{
					meshComponent->SetVisibility(bShouldBeVisible); // 0x1437f2740
				}
			}
		}
	}
	TOptional<FNetVarRef> ProfileRef = GameDataRef.FindLeaf(FName("collisionProfile"), false);
	if (collider != nullptr && ProfileRef.IsSet()) // +0x4F0
	{
		const FString& Profile = static_cast<FNetworkedString*>(LeafNode(ProfileRef))->Value;
		if (Profile.Len() > 0) // Num > 1
		{
			collider->SetCollisionProfileName(FName(*Profile), true); // vtable +0x738
		}
	}
}

// slot 199, 0x145392900: Super, then the server listener for "<prefab Idx>_PhysicalComponent_OnServer".
void UPhysicalComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	NetEventsManager->AddServerListener<int32>(this, &UPhysicalComponent::HandleOverlapOnServer,
		GetPrefabNode(RootRef.Id)->GetData()->Idx + FString("_PhysicalComponent_OnServer")); // 0x1453828c0
}

// slot 200, 0x145398290: drop this object's net-event listeners, then Super.
void UPhysicalComponent::LuauSlot200_UnbindNetVars()
{
	GetWorld()->GetSubsystem<UNetEventsManager>()->RemoveObjectListeners(this); // 0x1446dc440
	Super::LuauSlot200_UnbindNetVars();
}

// slot 203, 0x1453a7ef0: Super, then "default__isVisible" = true and "default__collisionProfile" = "".
void UPhysicalComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot203_BuildDefaults(Defaults);
	FNetworkedBool* VisibleNode = new FNetworkedBool(FName("default__isVisible"), true); // Malloc 0x40, type 2
	NetVarTrackBoolAllocation(VisibleNode);
	int32 Index = Defaults->Children.Add(FNetVarNodePtr(VisibleNode));
	Defaults->ChildIndices.Add(VisibleNode->Name, Index);
	FNetworkedString* ProfileNode = new FNetworkedString(FName("default__collisionProfile"), FString()); // Malloc 0x50, type 4, +0x48 = 0x200
	NetVarTrackStringAllocation(ProfileNode); // 0x1446a7e40
	Index = Defaults->Children.Add(FNetVarNodePtr(ProfileNode));
	Defaults->ChildIndices.Add(ProfileNode->Name, Index);
}

// slot 118, 0x145395e10: the base BeginPlay (0x1446cc040), then the collider's hit / overlap events are bound to this component.
void UPhysicalComponent::BeginPlay()
{
	Super::BeginPlay();
	if (collider != nullptr) // +0x4F0
	{
		// sparse "OnComponentHit" add by name (OnHit takes the impulse as const FVector&, so AddDynamic's signature check is bypassed)
		FScriptDelegate HitDelegate;
		HitDelegate.BindUFunction(this, FName(TEXT("OnHit")));
		collider->OnComponentHit.Add(HitDelegate);
		collider->OnComponentBeginOverlap.AddDynamic(this, &UPhysicalComponent::OverlapBegin);  // 0x145361c20
		collider->OnComponentEndOverlap.AddDynamic(this, &UPhysicalComponent::OverlapEnd);      // 0x145361cc0
	}
}

// ctor 0x14538c030 (shipping; ULuauBehavior() 0x1446c0250 first)
UPhysicalComponent::UPhysicalComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("physical"); // +0x360
}
