// @reconstructed
// NOTE: Init 0x1446e1af0 (the "Gamemodes" store instance, its ready delegate, "loadedGamemodes" on the authority, the project net events),
// NOTE:   OnGamemodesReady 0x1446c5ed0, the "loadedGamemodes" child handlers 0x1446eee90 (added) / 0x1446ec3b0 (removed), AddSlot 0x1446c9580,
// NOTE:   the default gamemode load 0x1446d3c40 + continuation 0x1446c8870, the attach 0x1446ebe70, GetGamemode 0x1446dbec0,
// NOTE:   GetModuleSlotFromID 0x1446dd9c0, BeginDestroy 0x1446caf10.
// NOTE: The gamemode entry is the level file's "value" object ({objects, settings, project, moduleState, running}) under
// NOTE:   loadedGamemodes.<SlotID>: published by the authority, replicated by NetVars, and turned into a ULoadedGameMode on every peer.
// NOTE: slots are also indexed by root location (TMap<FVector,...> at +0xD0); hash is GetTypeHash(FVector) = FCrc::MemCrc_DEPRECATED (0x1410EA140).
#include "UGamemodesManager.h"
#include "AModuleSlot.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Engine/World.h"
#include "NetVarJsonEncoder.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "NetVarSubscriptionRegistry.h"
#include "UNetEventsManager.h"
#include "UNetVarSystem.h"
#include "ULoadedGameMode.h"
#include "UModuleState.h"
#include "UModuleStateExternalLuaAPI.h"
#include "USandboxEngine.h"
#include "USandboxProjectManager.h"
#include "UObject/Package.h"
#include "NetworkedObjectPrefab.h"
#include "ULuauBehavior.h"
#include "ULuauBlueprintComponent.h"
#include "UObjectPrefabDefinition.h"
#include "UObjectPrefabDefinitionSettings.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Engine/SimpleConstructionScript.h"
#include "Engine/SCS_Node.h"

DEFINE_LOG_CATEGORY_STATIC(LogGamemodes, Log, All);

namespace
{
	const TCHAR* const LoadedGamemodesKey = TEXT("loadedGamemodes");

	FNetworkedVariable* GamemodesNodeOf(const FNetVarRef& Ref)
	{
		if (Ref.Id.Store == nullptr)
		{
			return nullptr;
		}
		FNetVarRecord* Record = (Ref.Id.Local.PoolSelect != 0 ? Ref.Id.StoreData->Records1 : Ref.Id.StoreData->Records0).GetData()[Ref.Id.Local.Index];
		return Record != nullptr ? Record->Node : nullptr;
	}
}

// 0x1446e1af0
void UGamemodesManager::Init(USandboxEngine* InSandboxEngine, UNetVarSystem* InNetVarSystem)
{
	SandboxEngine = InSandboxEngine; // +0x60
	NetVarSystem = InNetVarSystem;   // +0x3C8
	if (NetVarSystem == nullptr)
	{
		return;
	}

	GamemodesInstance = new FNetVarStoreInstance(); // Malloc 0x98 + 0x14464b7d0
	GamemodesInstance->Name = TEXT("Gamemodes");
	GamemodesInstance->Id = 1;
	GamemodesInstance->Store->Data.bUnknown5C2 = 0; // store +0x5CA
	GamemodesInstance->Store->Unknown00 = 10;       // store +0x00 (ordering key of the instance's ops)
	NetVarSystem->AddStoreInstance(GamemodesInstance); // 0x1446537d0

	TWeakObjectPtr<UGamemodesManager> WeakThis(this);
	GamemodesInstance->OnReady.AddLambda([WeakThis]() // lambda 0x14804f638 -> 0x1446c5ed0
	{
		if (UGamemodesManager* Self = WeakThis.Get())
		{
			Self->OnGamemodesReady();
		}
	});

	UWorld* MyWorld = GetWorld();
	if (NetVarSystem->bIsServer || MyWorld == nullptr || MyWorld->GetNetMode() != NM_Client) // U_Interface +0x38 (set by the endpoint; standalone has none)
	{
		FNetVarRef Root = NetVarSystem->MakeStoreRootRef(GamemodesInstance->Store); // 0x144667030
		// "loadedGamemodes" queued as a new child of the store root, then committed (the instance-store add path of 0x14466a540)
		FNetVarNodePtr Loaded(new FNetworkedObject(FName(LoadedGamemodesKey))); // 0x14464b970
		NetVarTrackObjectAllocation(Loaded.Get());                             // 0x144648020
		const FNetVarIndex Pending = Root.Id.StoreData->AddPendingNode(Loaded); // 0x144672d60
		Root.Id.StoreData->QueuePendingAdd(Root.Id.Local.Index, Pending.Value); // 0x14467cca0
		NetVarSystem->Commit();                                                // 0x1446716c0
		UE_LOG(LogGamemodes, Log, TEXT("Gamemodes store: loadedGamemodes %s after the commit (ready %d, server %d)"), Root.FindChild(FName(LoadedGamemodesKey)).IsSet() ? TEXT("present") : TEXT("MISSING"), NetVarSystem->bIsReady, NetVarSystem->bIsServer);
		GamemodesInstance->MarkReady();                                             // 0x144663d40
	}

	if (UNetEventsManager* NetEvents = GetWorld() != nullptr ? GetWorld()->GetSubsystem<UNetEventsManager>() : nullptr) // 0x1446b2e20
	{
		NetEvents->AddServerListener<FString>(this, &UGamemodesManager::HandleRequestUploadProject, FString(TEXT("LevelEditor_GamemodesManager_RequestUploadProject")));
		NetEvents->AddListener<FString, FString>(this, &UGamemodesManager::HandleLoadProject, FString(TEXT("SandboxEngine_LoadProject")));
	}
}

TOptional<FNetVarRef> UGamemodesManager::GetLoadedGamemodesRef() const
{
	if (NetVarSystem == nullptr || GamemodesInstance == nullptr)
	{
		return {};
	}
	FNetVarRef Root = NetVarSystem->MakeStoreRootRef(GamemodesInstance->Store);
	return Root.FindChild(FName(LoadedGamemodesKey));
}

// 0x1446c5ed0
void UGamemodesManager::OnGamemodesReady()
{
	bGamemodesInitialized = true; // +0xB9
	if (TOptional<FNetVarRef> Loaded = GetLoadedGamemodesRef())
	{
		TWeakObjectPtr<UGamemodesManager> WeakThis(this);
		Loaded.GetValue().Holder->SubscriptionManager->SubscribeChildren(Loaded.GetValue(), this, // 0x144718ca0
			[WeakThis](const FNetVarRef& Entry) { if (UGamemodesManager* Self = WeakThis.Get()) { Self->OnGamemodeAdded(Entry); } },
			[WeakThis](const FNetVarRef& Entry) { if (UGamemodesManager* Self = WeakThis.Get()) { Self->OnGamemodeRemoved(Entry); } },
			GNetVarTypeId_Object, false);
	}
	const TArray<TObjectPtr<AModuleSlot>> Queued = GamemodeSlotsToInitializeImmediately; // +0x300
	GamemodeSlotsToInitializeImmediately.Empty();
	for (AModuleSlot* Slot : Queued)
	{
		AddSlot(Slot);
	}
}

// 0x1446eee90
void UGamemodesManager::OnGamemodeAdded(const FNetVarRef& Entry)
{
	FNetworkedVariable* Node = GamemodesNodeOf(Entry);
	if (Node == nullptr)
	{
		return;
	}
	UE_LOG(LogGamemodes, Log, TEXT("Gamemode entry added: %s"), *Node->NameString);
	const FString SlotID = Node->NameString;
	ULoadedGameMode* Gamemode = NewObject<ULoadedGameMode>(GetTransientPackage()); // 0x1446b4570
	Gamemode->World = GetWorld(); // +0x60
	Gamemode->Init(Entry);         // 0x1446e6a00
	if (const FString* Folder = ProjectFoldersBySlot.Find(SlotID))
	{
		Gamemode->ProjectFolder = *Folder;
	}
	loadedGamemodes.Add(Gamemode);
	loadedGamemodesMap.Add(SlotID, Gamemode); // +0x378

	if (const TObjectPtr<AModuleSlot>* Slot = loadedSlots.Find(SlotID)) // +0x310
	{
		AttachGamemode(*Slot, Gamemode); // 0x1446ebe70
	}
	else
	{
		gamemodesWaitingForSlots.Add(SlotID, Gamemode); // +0x2B0
	}
}

// 0x1446ec3b0
void UGamemodesManager::OnGamemodeRemoved(const FNetVarRef& Entry)
{
	FNetworkedVariable* Node = GamemodesNodeOf(Entry);
	if (Node == nullptr)
	{
		return;
	}
	const FString SlotID = Node->NameString;
	ULoadedGameMode* Gamemode = nullptr;
	if (const TObjectPtr<ULoadedGameMode>* Found = loadedGamemodesMap.Find(SlotID))
	{
		Gamemode = *Found;
	}
	else if (const TObjectPtr<ULoadedGameMode>* Waiting = gamemodesWaitingForSlots.Find(SlotID))
	{
		Gamemode = *Waiting;
	}
	if (Gamemode != nullptr)
	{
		Gamemode->Unload(); // releases its refs (+0x168 / +0x1B0 / +0x250 holders in shipping) and prefabs
		if (Gamemode->AttachedSlot != nullptr && Gamemode->AttachedSlot->LoadedGameMode == Gamemode)
		{
			Gamemode->AttachedSlot->LoadedGameMode = nullptr;
		}
		loadedGamemodes.Remove(Gamemode);
	}
	loadedGamemodesMap.Remove(SlotID);
	gamemodesWaitingForSlots.Remove(SlotID);
}

// native thunk 0x14469e530
// impl 0x1446c9580
void UGamemodesManager::AddSlot(AModuleSlot* gamemodeSlot)
{
	if (gamemodeSlot == nullptr)
	{
		return;
	}
	UWorld* MyWorld = GetWorld();
	const bool bIsServer = MyWorld == nullptr || MyWorld->GetNetMode() != NM_Client;

	if (!bGamemodesInitialized) // +0xB9
	{
		GamemodeSlotsToInitializeImmediately.Add(gamemodeSlot);
		return;
	}

	if (!knownSlots.Contains(gamemodeSlot->SlotID))
	{
		knownSlots.Add(gamemodeSlot->SlotID, gamemodeSlot);
	}
	else if (knownSlots.FindRef(gamemodeSlot->SlotID) != gamemodeSlot)
	{
		return;
	}

	const FVector SlotLocation = gamemodeSlot->GetRootComponent() ? gamemodeSlot->GetRootComponent()->GetComponentLocation() : FVector::ZeroVector;
	SlotsByLocation.FindOrAdd(SlotLocation).AddUnique(gamemodeSlot); // 0x1410f61e0 (AddUnique on the bucket)

	// The slot's module state (+0x300, read without a null check in shipping; created by AModuleSlot::BeginPlay before AddSlot) relays its
	// started / stopped events as this manager's per-slot events.
	if (UModuleState* State = gamemodeSlot->ModuleState)
	{
		State->OnGameStartedNative.AddLambda([this, gamemodeSlot]() // functor vtable 0x14804f6a0, Execute 0x1446d2e90
		{
			OnGamemodeStarted.Broadcast(gamemodeSlot); // +0x3E8
		});
		State->OnGameStoppedNative.AddLambda([this, gamemodeSlot]() // functor vtable 0x14804f708, Execute 0x1446d2ee0
		{
			OnGamemodeStopped.Broadcast(gamemodeSlot); // +0x400
		});
	}

	if (gamemodeSlot->DefaultGamemodePath.Len() > 0 && bIsServer)
	{
		// 0x1446d3c40 is asynchronous in shipping (continued by 0x1446c8870): the load runs from Tick, one slot per frame
		gamemodeSlot->LoadingState = 2;
		PendingDefaultLoads.Add(gamemodeSlot);
		return;
	}

	loadedSlots.Add(gamemodeSlot->SlotID, gamemodeSlot);
	if (loadedGamemodesMap.Contains(gamemodeSlot->SlotID))
	{
		gamemodeSlot->LoadedGameMode = loadedGamemodesMap.FindRef(gamemodeSlot->SlotID);
	}
	if (gamemodesWaitingForSlots.Contains(gamemodeSlot->SlotID))
	{
		ULoadedGameMode* WaitingGamemode = gamemodesWaitingForSlots.FindRef(gamemodeSlot->SlotID);
		gamemodesWaitingForSlots.Remove(gamemodeSlot->SlotID);
		AttachGamemode(gamemodeSlot, WaitingGamemode); // 0x1446ebe70
	}
}

// 0x1446d3c40 + 0x1446c8870
void UGamemodesManager::LoadDefaultGamemode(AModuleSlot* Slot)
{
	Slot->LoadingState = 2; // +0x298
	USandboxProjectManager* Projects = GetWorld()->GetSubsystem<USandboxProjectManager>(); // 0x1446b2fa0
	TSharedPtr<FJsonObject> Level;
	FString ProjectFolder;
	if (Projects == nullptr || !Projects->LoadLevelDefinition(Slot->DefaultGamemodePath, Level, ProjectFolder))
	{
		UE_LOG(LogGamemodes, Warning, TEXT("Slot %s: default gamemode \"%s\" could not be loaded"), *Slot->SlotID, *Slot->DefaultGamemodePath);
		Slot->LoadingState = 0;
		return;
	}

	// continuation 0x1446c8870: the slot becomes known; a gamemode already published for it attaches now
	loadedSlots.Add(Slot->SlotID, Slot);
	// The project loader 0x1446e2080 writes "running" from its argument, not from the file; the default-gamemode path (0x1446c74c0) passes 1.
	if (TSharedPtr<FJsonObject> Value = Level->GetObjectField(TEXT("value")))
	{
		Value->SetBoolField(TEXT("running"), true);
	}
	PublishGamemode(Slot->SlotID, Level, ProjectFolder);
	if (loadedGamemodesMap.Contains(Slot->SlotID))
	{
		Slot->LoadedGameMode = loadedGamemodesMap.FindRef(Slot->SlotID);
	}
	if (gamemodesWaitingForSlots.Contains(Slot->SlotID))
	{
		ULoadedGameMode* Waiting = gamemodesWaitingForSlots.FindRef(Slot->SlotID);
		gamemodesWaitingForSlots.Remove(Slot->SlotID);
		AttachGamemode(Slot, Waiting);
	}
}

// The running branch of the project loader 0x1446e2080: for every object of the entry, every behavior class of its prefab type
// (Settings->prefabComponents; for ULuauBlueprintComponent itself, the blueprint's ULuauBlueprintComponent templates 0x1446d50f0) gets slot 202
// on its CDO / template with the object's serverData (+0x228) and gameData (+0x230): "default__X" values become gameData X.
void UGamemodesManager::ApplyPrefabDefaults(FNetworkedVariable* EntryNode)
{
	USandboxEngine* Engine = GetWorld() != nullptr ? GetWorld()->GetSubsystem<USandboxEngine>() : nullptr;
	if (Engine == nullptr || EntryNode == nullptr || !GNetVarTypeHasChildren[EntryNode->Type - 1])
	{
		return;
	}
	auto ChildOf = [](FNetworkedVariable* Node, const TCHAR* Name) -> FNetworkedObject*
	{
		FNetworkedObject* Object = static_cast<FNetworkedObject*>(Node);
		const int32* Index = Object->ChildIndices.Find(FName(Name));
		if (Index == nullptr || !Object->Children.IsValidIndex(*Index) || !Object->Children[*Index].IsValid())
		{
			return nullptr;
		}
		FNetworkedVariable* Child = Object->Children[*Index].Get();
		return Child->Type == GNetVarTypeId_Object ? static_cast<FNetworkedObject*>(Child) : nullptr;
	};
	FNetworkedObject* Root = static_cast<FNetworkedObject*>(EntryNode);
	if (FNetworkedObject* Value = ChildOf(Root, TEXT("value")))
	{
		Root = Value;
	}
	FNetworkedObject* Objects = ChildOf(Root, TEXT("objects"));
	if (Objects == nullptr)
	{
		return;
	}
	for (const FNetVarNodePtr& Child : Objects->Children)
	{
		if (!Child.IsValid() || Child->Type != GNetVarTypeId_ObjectPrefab)
		{
			continue;
		}
		FNetworkedObjectPrefab* Prefab = static_cast<FNetworkedObjectPrefab*>(Child.Get());
		const FNetworkedObjectPrefabData* Data = Prefab->GetData();
		if (Data == nullptr || Prefab->ServerDataChild == nullptr || Prefab->GameDataChild == nullptr)
		{
			continue;
		}
		const TObjectPtr<UObjectPrefabDefinition>* Definition = Engine->prefabTypes.Find(Data->PrefabType);
		if (Definition == nullptr || *Definition == nullptr || (*Definition)->Settings == nullptr)
		{
			continue;
		}
		for (const TSubclassOf<ULuauBehavior>& Class : (*Definition)->Settings->prefabComponents)
		{
			if (Class == nullptr)
			{
				continue;
			}
			if (Class.Get() != ULuauBlueprintComponent::StaticClass())
			{
				Class->GetDefaultObject<ULuauBehavior>()->LuauSlot202_ApplyDefaults(Prefab->ServerDataChild, Prefab->GameDataChild);
				continue;
			}
			UBlueprintGeneratedClass::ForEachGeneratedClassInHierarchy((*Definition)->Blueprint.Get(), [Prefab](const UBlueprintGeneratedClass* Generated)
			{
				if (Generated->SimpleConstructionScript != nullptr)
				{
					for (const USCS_Node* Node : Generated->SimpleConstructionScript->GetAllNodes())
					{
						if (ULuauBlueprintComponent* Template = Node != nullptr ? Cast<ULuauBlueprintComponent>(Node->ComponentTemplate) : nullptr)
						{
							Template->LuauSlot202_ApplyDefaults(Prefab->ServerDataChild, Prefab->GameDataChild);
						}
					}
				}
				return true;
			});
		}
	}
}

// 0x1446d50f0: every component of ComponentClass on ActorClass's default actor: the CDO's own components (AActor::GetComponents 0x1434ea340 /
// 0x1434ea660), then for each blueprint class up to AActor the construction-script nodes whose component class is a ComponentClass, as their
// actual template for ActorClass (USCS_Node::GetActualComponentTemplate 0x143e1c3a0). Empty for a non-actor or garbage class. Name INFERRED.
static TArray<UActorComponent*> GetPrefabDefaultComponents(UClass* ActorClass, UClass* ComponentClass)
{
	TArray<UActorComponent*> Components;
	if (ActorClass == nullptr || !ActorClass->IsChildOf(AActor::StaticClass()) || !IsValid(ActorClass))
	{
		return Components;
	}
	ActorClass->GetDefaultObject<AActor>()->GetComponents(ComponentClass, Components);
	UBlueprintGeneratedClass* ActorBlueprintClass = Cast<UBlueprintGeneratedClass>(ActorClass);
	if (ActorBlueprintClass == nullptr)
	{
		return Components;
	}
	for (UClass* Class = ActorClass; Class != nullptr && Class != AActor::StaticClass(); Class = Class->GetSuperClass())
	{
		UBlueprintGeneratedClass* Generated = Cast<UBlueprintGeneratedClass>(Class);
		if (Generated == nullptr)
		{
			break;
		}
		if (Generated->SimpleConstructionScript == nullptr) // +0x268, not null-checked in shipping
		{
			continue;
		}
		for (USCS_Node* Node : Generated->SimpleConstructionScript->GetAllNodes())
		{
			if (Node != nullptr && Node->ComponentClass != nullptr && Node->ComponentClass->IsChildOf(ComponentClass))
			{
				Components.Add(Node->GetActualComponentTemplate(ActorBlueprintClass));
			}
		}
	}
	return Components;
}

// 0x144700210, file-version loop (0x1447003a0..0x144700c40): from the file's version to the current one (global 0x14b5e0e24 = 9). For each
// step every "objects" entry's prefab definition is looked up (missing: "Object '%s' uses prefab type '%s' which does not exist" into the
// load messages) and slot 192 of every ULuauBehavior template of its blueprint runs with (NewVersion, the entry's server data +0x228).
// NOTE: the step-specific conversions of that loop (step 3: settings.DefaultLODSettings; step 4: the TicketManagerSpawner team settings
// into moduleState.Config / DefaultConfig) and the pre-7 conversion 0x144729e50 are not reconstructed; every level file in the project
// is at version 8 or 9.
void UGamemodesManager::ApplyObjectUpgrades(FNetworkedVariable* EntryNode, int32 FileVersion)
{
	constexpr int32 CurrentFileVersion = 9; // 0x14b5e0e24
	if (SandboxEngine == nullptr || EntryNode == nullptr || FileVersion >= CurrentFileVersion || !GNetVarTypeHasChildren[EntryNode->Type - 1])
	{
		return;
	}
	FNetworkedObject* Root = static_cast<FNetworkedObject*>(EntryNode);
	auto ChildObjectOf = [](FNetworkedObject* Node, const TCHAR* Name) -> FNetworkedObject*
	{
		const int32* Index = Node->ChildIndices.Find(FName(Name));
		if (Index == nullptr || !Node->Children.IsValidIndex(*Index) || !Node->Children[*Index].IsValid())
		{
			return nullptr;
		}
		FNetworkedVariable* Child = Node->Children[*Index].Get();
		return GNetVarTypeHasChildren[Child->Type - 1] ? static_cast<FNetworkedObject*>(Child) : nullptr;
	};
	if (FNetworkedObject* Value = ChildObjectOf(Root, TEXT("value")))
	{
		Root = Value;
	}
	FNetworkedObject* Objects = ChildObjectOf(Root, TEXT("objects"));
	if (Objects == nullptr)
	{
		return;
	}
	for (int32 Step = FileVersion; Step < CurrentFileVersion; ++Step)
	{
		const int32 NewVersion = Step + 1;
		for (const FNetVarNodePtr& Child : Objects->Children)
		{
			if (!Child.IsValid() || Child->Type != GNetVarTypeId_ObjectPrefab)
			{
				continue;
			}
			FNetworkedObjectPrefab* Prefab = static_cast<FNetworkedObjectPrefab*>(Child.Get());
			const FNetworkedObjectPrefabData* Data = Prefab->GetData();
			const TObjectPtr<UObjectPrefabDefinition>* Definition = Data != nullptr ? SandboxEngine->prefabTypes.Find(Data->PrefabType) : nullptr;
			if (Definition == nullptr || *Definition == nullptr)
			{
				UE_LOG(LogGamemodes, Warning, TEXT("Object '%s' uses prefab type '%s' which does not exist"), *Child->NameString,
					Data != nullptr ? *Data->PrefabType.ToString() : TEXT("?"));
				continue;
			}
			for (UActorComponent* Component : GetPrefabDefaultComponents((*Definition)->Blueprint.Get(), ULuauBehavior::StaticClass()))
			{
				if (ULuauBehavior* Behavior = Cast<ULuauBehavior>(Component))
				{
					Behavior->LuauSlot192_UpgradeObjectData(NewVersion, Prefab->ServerDataChild); // vslot 0x600
				}
			}
		}
	}
}

// 0x144700210 (migrations pass, 0x144701741..0x144701fd0)
void UGamemodesManager::ApplyMigrations(FNetworkedVariable* EntryNode, int32 FileMigrationVersion)
{
	if (SandboxEngine == nullptr || EntryNode == nullptr || !GNetVarTypeHasChildren[EntryNode->Type - 1])
	{
		return;
	}
	const FMigrationHistoryFullState& History = SandboxEngine->MigrationHistory; // engine +0x58
	if (FileMigrationVersion >= (int32)History.CurrentMigrationVersion) // +0xA8
	{
		return;
	}
	auto ChildObjectOf = [](FNetworkedObject* Node, const TCHAR* Name) -> FNetworkedObject*
	{
		const int32* Index = Node->ChildIndices.Find(FName(Name));
		if (Index == nullptr || !Node->Children.IsValidIndex(*Index) || !Node->Children[*Index].IsValid())
		{
			return nullptr;
		}
		FNetworkedVariable* Child = Node->Children[*Index].Get();
		return Child->Type == GNetVarTypeId_Object ? static_cast<FNetworkedObject*>(Child) : nullptr;
	};
	FNetworkedObject* Root = static_cast<FNetworkedObject*>(EntryNode);
	if (FNetworkedObject* Value = ChildObjectOf(Root, TEXT("value")))
	{
		Root = Value;
	}
	FNetworkedObject* Objects = ChildObjectOf(Root, TEXT("objects"));
	if (Objects == nullptr)
	{
		return;
	}
	for (int32 StepIndex = FileMigrationVersion + 1; StepIndex <= (int32)History.CurrentMigrationVersion; ++StepIndex)
	{
		if (!History.MigrationChanges.IsValidIndex(StepIndex)) // +0xB0 / +0xB8, stride 0x58
		{
			continue;
		}
		const TMap<FName, uint16> NewVersions = History.MigrationChanges[StepIndex].BlueprintNewVersions; // copied (0x145013590)
		for (const TPair<FName, uint16>& NewVersion : NewVersions)
		{
			const FLuaBlueprintMigrationState* State = History.LatestState.LuaBlueprintMigrationStates.Find(NewVersion.Key);
			const TFunction<void(FNetworkedObject*)>* Migration = State != nullptr ? State->Migrations.Find(NewVersion.Value) : nullptr; // 0x1446b14e0
			if (Migration == nullptr)
			{
				continue;
			}
			for (const FNetVarNodePtr& Child : Objects->Children) // node +0x88
			{
				if (!Child.IsValid() || Child->Type != GNetVarTypeId_ObjectPrefab)
				{
					continue;
				}
				FNetworkedObjectPrefab* Prefab = static_cast<FNetworkedObjectPrefab*>(Child.Get());
				const FNetworkedObjectPrefabData* Data = Prefab->GetData(); // 0x1447836c0
				if (Data == nullptr)
				{
					continue;
				}
				FNetworkedObject* ServerData = Prefab->ServerDataChild; // +0x228
				const TObjectPtr<UObjectPrefabDefinition>* Definition = SandboxEngine->prefabTypes.Find(Data->PrefabType); // engine +0x108
				if (Definition == nullptr || *Definition == nullptr)
				{
					UE_LOG(LogGamemodes, Error, TEXT("Object '%s' uses prefab type '%s' which does not exist"), *Child->NameString, *Data->PrefabType.ToString());
					continue;
				}
				for (UActorComponent* Component : GetPrefabDefaultComponents((*Definition)->Blueprint.Get(), ULuauBehavior::StaticClass())) // def +0x30
				{
					const ULuauBehavior* Behavior = Cast<ULuauBehavior>(Component);
					if (Behavior != nullptr && NewVersion.Key == FName(*Behavior->ComponentName, FNAME_Find)) // +0x360 (0x1431a13f0)
					{
						(*Migration)(ServerData);
					}
				}
			}
		}
	}
}

bool UGamemodesManager::PublishGamemode(const FString& SlotID, const TSharedPtr<FJsonObject>& Level, const FString& ProjectFolder)
{
	TOptional<FNetVarRef> Loaded = GetLoadedGamemodesRef();
	if (!Loaded.IsSet() || !Level.IsValid())
	{
		UE_LOG(LogGamemodes, Warning, TEXT("Slot %s: cannot publish (loadedGamemodes %s, level %s)"), *SlotID, Loaded.IsSet() ? TEXT("ok") : TEXT("missing"), Level.IsValid() ? TEXT("ok") : TEXT("missing"));
		return false;
	}
	ProjectFoldersBySlot.Add(SlotID, ProjectFolder);

	bool bSuccess = true; // the read result (NetVarReadJsonFile), which NetVarJsonObjectToNode expects set
	FString Message;
	FNetVarNodePtr Entry = NetVarJsonObjectToNode(Level, bSuccess, Message, SlotID); // 0x14466ade0, entry named after the slot
	if (!Entry.IsValid())
	{
		UE_LOG(LogGamemodes, Error, TEXT("Slot %s: the gamemode level could not be decoded (%s)"), *SlotID, *Message);
		return false;
	}
	if (TOptional<FNetVarRef> Existing = Loaded.GetValue().FindChild(FName(*SlotID)))
	{
		UE_LOG(LogGamemodes, Log, TEXT("Slot %s already has a gamemode"), *SlotID);
		return false;
	}
	// the project's migration version: value.project.SandboxMigrationVersion (shipping reads it from the loaded project data, +0x38)
	int32 FileMigrationVersion = 0;
	const TSharedPtr<FJsonObject>* LevelValue = nullptr;
	const TSharedPtr<FJsonObject>* ProjectObject = nullptr;
	if (Level->TryGetObjectField(TEXT("value"), LevelValue) && (*LevelValue)->TryGetObjectField(TEXT("project"), ProjectObject))
	{
		(*ProjectObject)->TryGetNumberField(TEXT("SandboxMigrationVersion"), FileMigrationVersion);
	}
	// the file format version: value.project.MetaProjectVersion (shipping: the loaded project's +0x34)
	int32 FileVersion = 9;
	if (ProjectObject != nullptr)
	{
		(*ProjectObject)->TryGetNumberField(TEXT("MetaProjectVersion"), FileVersion);
	}
	ApplyObjectUpgrades(Entry.Get(), FileVersion);
	ApplyMigrations(Entry.Get(), FileMigrationVersion);
	ApplyPrefabDefaults(Entry.Get());
	const FNetVarIndex Pending = Loaded.GetValue().Id.StoreData->AddPendingNode(Entry); // 0x144672d60
	Loaded.GetValue().Id.StoreData->QueuePendingAdd(Loaded.GetValue().Id.Local.Index, Pending.Value); // 0x14467cca0
	NetVarSystem->Commit(); // 0x1446716c0
	UE_LOG(LogGamemodes, Log, TEXT("Slot %s: gamemode published (entry %s after the commit)"), *SlotID, Loaded.GetValue().FindChild(FName(*SlotID)).IsSet() ? TEXT("present") : TEXT("MISSING"));
	return true;
}

// 0x1446ebe70
void UGamemodesManager::AttachGamemode(AModuleSlot* Slot, ULoadedGameMode* Gamemode)
{
	if (Slot == nullptr || Gamemode == nullptr)
	{
		return;
	}
	if (Gamemode->ProjectFolder.IsEmpty())
	{
		if (const FString* Folder = ProjectFoldersBySlot.Find(Slot->SlotID))
		{
			Gamemode->ProjectFolder = *Folder;
		}
	}
	Slot->LoadedGameMode = Gamemode; // +0x440
	Gamemode->AttachToSlot(SandboxEngine, Slot); // 0x1446ee2e0
}

// native thunk 0x14469e880
// impl 0x1446dbec0
UModuleStateExternalLuaAPI* UGamemodesManager::GetGamemode(UWorld* World, const FString& SlotID)
{
	UGamemodesManager* Manager = World->GetSubsystem<UGamemodesManager>();
	if (!Manager->loadedGamemodesMap.Contains(SlotID))
	{
		return nullptr;
	}

	ULoadedGameMode* Gamemode = Manager->loadedGamemodesMap.FindRef(SlotID);
	UModuleState* State = Gamemode->ModuleState.Get();
	if (State == nullptr)
	{
		return nullptr;
	}
	if (State->ReadonlyExternalState)
	{
		return State->ReadonlyExternalState;
	}

	UModuleStateExternalLuaAPI* ExternalState = NewObject<UModuleStateExternalLuaAPI>(Gamemode); // NewObject 0x1412cf6a0 with the gamemode as outer
	ExternalState->bReadonly = true; // +0x28
	ExternalState->TargetGamemode = Gamemode;
	State->ReadonlyExternalState = ExternalState;
	return ExternalState;
}

// native thunk 0x14469ec80
// impl 0x1446dd9c0
AModuleSlot* UGamemodesManager::GetModuleSlotFromID(const UObject* WorldContextObject, const FString& ID)
{
	UGamemodesManager* Manager = WorldContextObject->GetWorld()->GetSubsystem<UGamemodesManager>();
	if (!Manager->loadedSlots.Contains(ID))
	{
		return nullptr;
	}
	return Manager->loadedSlots.FindRef(ID);
}

// 0x144700000: the level editor asks the server to upload a slot's project. Without the cloud backend the request only re-publishes the
// slot's current entry.
void UGamemodesManager::HandleRequestUploadProject(FString SlotID)
{
	if (ULoadedGameMode* Gamemode = loadedGamemodesMap.FindRef(SlotID))
	{
		Gamemode->PushNetVars();
	}
}

// 0x1446eb860: load ProjectPath into SlotID (replacing the current gamemode).
void UGamemodesManager::HandleLoadProject(FString SlotID, FString ProjectPath)
{
	if (NetVarSystem == nullptr || (GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_Client))
	{
		return;
	}
	USandboxProjectManager* Projects = GetWorld() != nullptr ? GetWorld()->GetSubsystem<USandboxProjectManager>() : nullptr;
	TSharedPtr<FJsonObject> Level;
	FString ProjectFolder;
	if (Projects == nullptr || !Projects->LoadLevelDefinition(ProjectPath, Level, ProjectFolder))
	{
		return;
	}
	if (TOptional<FNetVarRef> Loaded = GetLoadedGamemodesRef())
	{
		if (TOptional<FNetVarRef> Existing = Loaded.GetValue().FindChild(FName(*SlotID)))
		{
			Existing.GetValue().Id.StoreData->QueuePendingRemove(Loaded.GetValue().Id.Local.Index, Existing.GetValue().Id.Local.Index); // queued removal, applied by the commit
			NetVarSystem->Commit();
		}
	}
	PublishGamemode(SlotID, Level, ProjectFolder);
}

// 0x1446fafd0
void UGamemodesManager::ApplyCustomGamemodes(TMap<FString, FString> CustomGamemodes)
{
	if (bPlayersInLevelEditor) // +0xC8
	{
		return;
	}
	// a set of the requested slot ids is built first and each slot is dropped from it as it is visited (the set is never read otherwise)
	TSet<FString> UnvisitedSlots;
	for (const TPair<FString, FString>& Pair : CustomGamemodes)
	{
		UnvisitedSlots.Add(Pair.Key);
	}
	for (const TPair<FString, FString>& Pair : CustomGamemodes)
	{
		const FString SlotID = Pair.Key;
		const FString CloudIdentifier = Pair.Value;
		UnvisitedSlots.Remove(SlotID);

		// TODO(mothership 0x1446d5690 / 0x1446e9920 / 0x1446da080): shipping parses CloudIdentifier (";"-separated project source string,
		// 0x1446d5690) into a TOptional<FProjectSource> that is only set for a Cloud source (0x1446e9920); unset -> Warning "Recieved mangled
		// Cloud Identifier string \"%s\"" and the whole pass returns. A slot is then skipped when the project recorded for it (+0x210) is the
		// same version, when it is not in loadedSlots (+0x310), or when its loadedGamemodesMap (+0x378) gamemode's project source (+0xA8) is
		// equal; otherwise the cloud project is fetched through USandboxProjectManager (0x1446da080, futures continued by 0x1446bad60 with
		// [WeakThis, SlotID, WeakProjectManager]) and loaded into the slot. The fetch is the Mothership project service.
		if (!loadedSlots.Contains(SlotID))
		{
			continue;
		}
		UE_LOG(LogGamemodes, Warning, TEXT("Slot %s: custom gamemode \"%s\" needs the cloud project service"), *SlotID, *CloudIdentifier);
	}
}

// slot 22, 0x1446caf10
void UGamemodesManager::BeginDestroy()
{
	Super::BeginDestroy();
	for (ULoadedGameMode* Gamemode : loadedGamemodes)
	{
		if (Gamemode != nullptr)
		{
			Gamemode->Unload();
		}
	}
	ProjectFoldersBySlot.Empty();
}

void UGamemodesManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	while (PendingDefaultLoads.Num() > 0)
	{
		AModuleSlot* Slot = PendingDefaultLoads[0].Get();
		PendingDefaultLoads.RemoveAt(0);
		if (Slot != nullptr)
		{
			LoadDefaultGamemode(Slot);
			break;
		}
	}
}
