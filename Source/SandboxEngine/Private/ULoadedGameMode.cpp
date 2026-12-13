// @reconstructed
// NOTE: done: EnterImportanceVolume, ExitImportanceVolume, GetSlotID (all inlined into their exec thunks).
// NOTE: runtime: Init 0x1446e6a00, AttachToSlot 0x1446ee2e0, the objects child handlers 0x1446ef420 / 0x1446efa50, PushNetVars (CommitRef 0x1446720f0).
// NOTE: finding: importance volume toggles a per-prefab flag in USandboxEngine::LODSystem's native LOD table (entry +0x19).
// NOTE: finding: the NetVarsManager lookup has a global override (byte_149C08590 / qword_149C08598) used before GetSubsystem.
#include "ULoadedGameMode.h"
#include "AModuleSlot.h"
#include "USandboxEngine.h"
#include "UPrefabLODSystem.h"
#include "UPrefabComponent.h"
#include "ULuauBehavior.h"
#include "UNetVarsManager.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "NetworkedObjectPrefab.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "UNetVarSystem.h"
#include "UModuleState.h"
#include "UModuleStateLuaAPI.h"
#include "GameFramework/Actor.h"

// native thunk 0x1446acb90
void ULoadedGameMode::EnterImportanceVolume()
{
	UPrefabLODSystem* LODSystem = ObjectPrefabManagerSystem->LODSystem;
	for (UPrefabComponent* Prefab : loadedPrefabs)
	{
		if (Prefab->LODIndex != INDEX_NONE)
		{
			LODSystem->LODEntries[Prefab->LODIndex].bInImportanceVolume = true;
		}
	}
}

// native thunk 0x1446acbb0
void ULoadedGameMode::ExitImportanceVolume()
{
	UPrefabLODSystem* LODSystem = ObjectPrefabManagerSystem->LODSystem;
	for (UPrefabComponent* Prefab : loadedPrefabs)
	{
		if (Prefab->LODIndex != INDEX_NONE)
		{
			LODSystem->LODEntries[Prefab->LODIndex].bInImportanceVolume = false;
		}
	}
}

// native thunk 0x1446acc90
FString ULoadedGameMode::GetSlotID()
{
	return AttachedSlot->SlotID;
}

// native thunk 0x1446ad350
void ULoadedGameMode::PushNetVars()
{
	// Binary: GetWorld() (vtable +0x188), then a global override instance if set (byte_149C08590 / qword_149C08598),
	// otherwise World->OwningGameInstance->GetSubsystem<UNetVarsManager>().
	UNetVarsManager* NetVarsManager = GetWorld()->GetGameInstance()->GetSubsystem<UNetVarsManager>();
	UNetVarSystem* NetVarSystem = NetVarsManager->netVarSystem;
	if (NetVarSystem != nullptr && RootRef.Holder != nullptr)
	{
		NetVarSystem->CommitRef(RootRef); // 0x1446720f0 with the gamemode entry (+0x218)
	}
}

// ---- runtime ----
namespace
{
	FNetworkedVariable* LoadedGameModeNodeOf(const FNetVarRef& Ref)
	{
		if (Ref.Id.Store == nullptr)
		{
			return nullptr;
		}
		FNetVarRecord* Record = (Ref.Id.Local.PoolSelect != 0 ? Ref.Id.StoreData->Records1 : Ref.Id.StoreData->Records0).GetData()[Ref.Id.Local.Index];
		return Record != nullptr ? Record->Node : nullptr;
	}

	FString ChildString(const FNetVarRef& Parent, const TCHAR* Key)
	{
		TOptional<FNetVarRef> Child = Parent.FindLeaf(FName(Key));
		FNetworkedVariable* Node = Child.IsSet() ? LoadedGameModeNodeOf(Child.GetValue()) : nullptr;
		return Node != nullptr && Node->Type == GNetVarTypeId_String ? static_cast<FNetworkedString*>(Node)->Value : FString();
	}

	bool ChildBool(const FNetVarRef& Parent, const TCHAR* Key)
	{
		TOptional<FNetVarRef> Child = Parent.FindLeaf(FName(Key));
		FNetworkedVariable* Node = Child.IsSet() ? LoadedGameModeNodeOf(Child.GetValue()) : nullptr;
		return Node != nullptr && Node->Type == GNetVarTypeId_Bool && static_cast<FNetworkedBool*>(Node)->Value;
	}

	void AssignRef(FNetVarRef& Target, const FNetVarRef& Source)
	{
		Target = FNetVarRef(Source);
	}
}

// 0x1446e6a00
void ULoadedGameMode::Init(const FNetVarRef& Entry)
{
	AssignRef(RootRef, Entry);
	bRunning = ChildBool(RootRef, TEXT("running")); // +0x70
	if (TOptional<FNetVarRef> Settings = RootRef.FindChild(FName(TEXT("settings"))))
	{
		AssignRef(SettingsRef, Settings.GetValue());
	}
	GamemodeId = FCString::Atoi(*ChildString(SettingsRef, TEXT("id"))); // +0x118
	GamemodeName = ChildString(SettingsRef, TEXT("name"));             // +0x78
	if (TOptional<FNetVarRef> Scripts = RootRef.FindChild(FName(TEXT("scripts"))))
	{
		AssignRef(ScriptsRef, Scripts.GetValue());
	}
}

// 0x1446ee2e0
void ULoadedGameMode::AttachToSlot(USandboxEngine* Engine, AModuleSlot* Slot)
{
	ObjectPrefabManagerSystem = Engine; // +0x120
	parentActor = Slot;                 // +0x128
	AttachedSlot = Slot;                // +0x320
	World = GetWorld() != nullptr ? GetWorld() : (Slot != nullptr ? Slot->GetWorld() : nullptr);
	if (Slot == nullptr || RootRef.Holder == nullptr)
	{
		return;
	}
	Slot->LoadingState = 6; // slot +0x298

	FNetVarSubscriptionManager* Subscriptions = RootRef.Holder->SubscriptionManager;
	if (SettingsRef.Holder != nullptr)
	{
		Subscriptions->Subscribe(SettingsRef, this, &ULoadedGameMode::OnSettingsChanged); // 0x1447190a0 + immediate call
	}
	OnSettingsChanged();
	if (TOptional<FNetVarRef> Project = RootRef.FindChild(FName(TEXT("project"))))
	{
		Subscriptions->Subscribe(Project.GetValue(), this, &ULoadedGameMode::OnProjectChanged);
	}
	OnProjectChanged();
	if (TOptional<FNetVarRef> Running = RootRef.FindLeaf(FName(TEXT("running"))))
	{
		Subscriptions->Subscribe(Running.GetValue(), this, &ULoadedGameMode::OnRunningChanged); // 0x1447193d0
	}

	SlotIDString = Slot->SlotID; // +0x88
	ModuleState = Slot->ModuleState; // +0x28C (weak)
	ModuleStateLuaAPI = NewObject<UModuleStateLuaAPI>(this); // +0x298, API +0x28 = this
	ModuleStateLuaAPI->TargetGamemode = this;
	if (UModuleState* State = ModuleState.Get())
	{
		State->SlotID = FName(*SlotIDString); // module state +0x208
		State->Slot = Slot;                   // module state +0x210
		if (TOptional<FNetVarRef> ModuleStateRef = RootRef.FindChild(FName(TEXT("moduleState"))))
		{
			State->InitNetVars(FNetVarRef(ModuleStateRef.GetValue())); // 0x1446e89b0
		}
		State->LuaAPI = ModuleStateLuaAPI; // module state +0x90
	}

	if (ScriptsRef.Holder != nullptr)
	{
		Subscriptions->Subscribe(ScriptsRef, this, &ULoadedGameMode::OnScriptsChanged);
	}
	OnScriptsChanged();

	IsLoaded = true; // +0x11C: prefabs spawned from now on are activated right away
	// "objects": every ObjectPrefab child is a prefab of this gamemode (added 0x1446ef420 / removed 0x1446efa50; existing children spawned now)
	if (TOptional<FNetVarRef> Objects = RootRef.FindChild(FName(TEXT("objects"))))
	{
		AssignRef(ObjectsRef, Objects.GetValue());
		TWeakObjectPtr<ULoadedGameMode> WeakThis(this);
		Subscriptions->SubscribeChildren(ObjectsRef, this,
			[WeakThis](const FNetVarRef& Child) { if (ULoadedGameMode* Self = WeakThis.Get()) { Self->OnObjectAdded(Child); } },
			[WeakThis](const FNetVarRef& Child) { if (ULoadedGameMode* Self = WeakThis.Get()) { Self->OnObjectRemoved(Child); } },
			GNetVarTypeId_ObjectPrefab, false);
	}
	// every existing object is spawned: slot 201 on each behavior, then the server-data bind (state 1 -> 2)
	const TArray<TObjectPtr<UPrefabComponent>> Spawned = loadedPrefabs;
	for (UPrefabComponent* Prefab : Spawned)
	{
		if (Prefab != nullptr)
		{
			Prefab->Gamemode = this; // +0x440
			Prefab->ForEachBehavior([](ULuauBehavior* Behavior) { Behavior->LuauSlot201_OnGamemodeObjectsBound(); });
		}
	}
	for (UPrefabComponent* Prefab : Spawned)
	{
		if (Prefab != nullptr)
		{
			Prefab->ActivatePrefab();
		}
	}
	// the "running" subscription fires with the current value: a running gamemode starts its prefabs now (0x1446cb2c0)
	bUnknown_0x11D = false;
	OnRunningChanged();
	bAttachedToSlot = true; // +0x328 (0x1446eea54)
	UE_LOG(LogTemp, Log, TEXT("Gamemode %s attached to slot %s: %d prefabs"), *GamemodeName, *SlotIDString, loadedPrefabs.Num());
	Slot->LoadingState = 7;
}

// 0x1446f0660
void ULoadedGameMode::OnSettingsChanged()
{
	GamemodeId = FCString::Atoi(*ChildString(SettingsRef, TEXT("id")));
	GamemodeName = ChildString(SettingsRef, TEXT("name"));
}

// 0x1446efce0
void ULoadedGameMode::OnProjectChanged()
{
	if (TOptional<FNetVarRef> Project = RootRef.FindChild(FName(TEXT("project"))))
	{
		ProjectID = ChildString(Project.GetValue(), TEXT("projectID")); // +0x98 (Guid parse 0x14314b9a0 into +0x98)
	}
}

// 0x1446eff30
void ULoadedGameMode::OnRunningChanged()
{
	bRunning = ChildBool(RootRef, TEXT("running"));
	if (!IsLoaded || bUnknown_0x11D == bRunning) // +0x11D is the running state the prefabs were last moved to
	{
		return;
	}
	const TArray<TObjectPtr<UPrefabComponent>> Prefabs = loadedPrefabs;
	if (bRunning)
	{
		// 0x1446cb2c0 (the TicketManagerSettings / MaxTeamSizes push to the module state is done by UModuleState::InitNetVars here)
		// all prefabs' data first (+0x290 pass, +0x2A8 pass), then every script's BeginPlay
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr)
			{
				Prefab->StartPrefabData();
			}
		}
		bUnknown_0x11D = true;
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr)
			{
				Prefab->RunPrefabScripts();
			}
		}
	}
	else
	{
		bUnknown_0x11D = false;
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr)
			{
				Prefab->StopPrefabPlay();
			}
		}
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr)
			{
				Prefab->ActivatePrefab();
			}
		}
	}
}

// 0x1446f01f0
void ULoadedGameMode::OnScriptsChanged()
{
	// The scripts object only signals a reload of the gamemode's script components (live editing); nothing to do until one is attached.
}

// 0x1446ef420
void ULoadedGameMode::OnObjectAdded(const FNetVarRef& Child)
{
	FNetworkedVariable* Node = LoadedGameModeNodeOf(Child);
	if (Node == nullptr || Node->Type != GNetVarTypeId_ObjectPrefab || ObjectPrefabManagerSystem == nullptr)
	{
		return;
	}
	const FNetworkedObjectPrefabData Data = *static_cast<FNetworkedObjectPrefab*>(Node)->GetData(); // copy 0x14471ebc0
	AActor* Actor = ObjectPrefabManagerSystem->SpawnPrefab(Data, Child, this); // 0x14472a980
	UWorld* MyWorld = GetWorld();
	if (Actor == nullptr || (MyWorld != nullptr && MyWorld->bIsTearingDown))
	{
		return;
	}
	if (parentActor != nullptr)
	{
		Actor->AttachToActor(parentActor, FAttachmentTransformRules::KeepRelativeTransform); // rules 0x14BA672B4
	}
	UPrefabComponent* Prefab = Actor->FindComponentByClass<UPrefabComponent>(); // vtable +0x6F0
	if (Prefab == nullptr)
	{
		return;
	}
	if (IsLoaded) // +0x11C
	{
		Prefab->Gamemode = this; // +0x440
		Prefab->ActivatePrefab(); // state 1 -> 2 (+0x28C), LOD +0xCA = 1, 0x144759220 / 0x1446e32a0
	}
	if (bUnknown_0x11D) // +0x11D
	{
		Prefab->BeginPrefabPlay(); // state 2 -> 3 (+0x290 / +0x2A8 broadcasts), then "BeginPlay" on the script component
	}
}

// 0x1446efa50
void ULoadedGameMode::OnObjectRemoved(const FNetVarRef& Child)
{
	FNetworkedVariable* Node = LoadedGameModeNodeOf(Child);
	if (Node == nullptr || Node->Type != GNetVarTypeId_ObjectPrefab || ObjectPrefabManagerSystem == nullptr)
	{
		return;
	}
	const FString Idx = static_cast<FNetworkedObjectPrefab*>(Node)->GetData()->Idx;
	ObjectPrefabManagerSystem->DespawnPrefab(Idx, this);
}

void ULoadedGameMode::Unload()
{
	if (RootRef.Holder != nullptr && RootRef.Holder->SubscriptionManager != nullptr)
	{
		RootRef.Holder->SubscriptionManager->Context->SubscriptionRegistry->UnregisterAll(this); // 0x14467be90
	}
	if (ObjectPrefabManagerSystem != nullptr)
	{
		const TArray<TObjectPtr<UPrefabComponent>> Prefabs = loadedPrefabs;
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr)
			{
				ObjectPrefabManagerSystem->DespawnPrefab(Prefab->NetworkGUId, this);
			}
		}
	}
	loadedPrefabs.Empty();
	IsLoaded = false;
}

// slot 22, 0x1446cb180
void ULoadedGameMode::BeginDestroy()
{
	if (IsLoaded) // +0x11C
	{
		UnloadGamemode(); // 0x1446f1500
	}
	if (ModuleStateLuaAPI != nullptr) // +0x298
	{
		ModuleStateLuaAPI->ConditionalBeginDestroy(); // 0x1412cb070
	}
	Super::BeginDestroy(); // UObject::BeginDestroy 0x1412ca8e0
}

// 0x1446f1500
void ULoadedGameMode::UnloadGamemode()
{
	if (AttachedSlot != nullptr) // +0x320
	{
		AttachedSlot->LoadingState = 8; // slot +0x298
	}
	// (shipping also builds an FActorSpawnParameters named after GamemodeName (0x1440299f0) that is never used)
	IsLoaded = false;        // word +0x11C = 0
	bUnknown_0x11D = false;
	// Deviation: shipping first runs the module state's own teardown 0x1446ff2f0 (UModuleState: unregisters its subscriptions, releases
	// its four handles +0x240..+0x258 and its two delegate holders +0x6D8 / +0x6E0); that UModuleState function is not reconstructed,
	// only the LuaAPI clear that follows it. Shipping does not null-check the weak pointer.
	if (UModuleState* State = ModuleState.Get()) // +0x28C
	{
		State->LuaAPI = nullptr; // +0x90
	}

	UNetVarsManager* Manager = UNetVarsManager::Get(GetWorld()); // 0x144664960
	if (Manager == nullptr || Manager->netVarSystem == nullptr)  // +0x58
	{
		return;
	}
	if (TOptional<FNetVarRef> Objects = RootRef.FindLeaf(FName(TEXT("objects")), false)) // +0x218, 0x1446b1ee0
	{
		for (const FNetVarId& ChildId : Objects->Id.GetChildIds()) // 0x1446de820
		{
			FNetVarRef Child(ChildId.GetParentId(false), ChildId, Objects->Holder, false); // 0x1446666e0 / 0x144651ef0
			OnObjectRemoved(Child); // 0x1446efa50
		}
	}
	if (bAttachedToSlot && GetWorld() != nullptr) // +0x328
	{
		if (UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem)
		{
			System->SubscriptionRegistry->UnregisterAll(this); // +0x80, 0x14467be90
		}
	}
	if (AttachedSlot != nullptr)
	{
		AttachedSlot->LoadingState = 1;
	}
}
