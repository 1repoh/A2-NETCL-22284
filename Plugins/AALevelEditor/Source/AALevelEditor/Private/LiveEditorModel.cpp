#include "LiveEditorModel.h"

#include "USandboxEngine.h"
#include "ULoadedGameMode.h"
#include "UGamemodesManager.h"
#include "Engine/World.h"
#include "UPrefabComponent.h"
#include "UObjectPrefabDefinition.h"
#include "ULuauScriptComponent.h"
#include "ULuauBehavior.h"
#include "UObject/Package.h"
#include "NetworkedObjectPrefab.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "UNetVarSystem.h"
#include "NetVarJsonEncoder.h"
#include "GameFramework/Actor.h"
#include "Misc/Paths.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

#include <map>

namespace
{
	std::string ToStd(const FString& S) { return std::string(TCHAR_TO_UTF8(*S)); }
	FString ToUE(const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); }
	FVector ToVector(const EditorVec3& V) { return FVector(V.X, V.Y, V.Z); }
}

FLiveEditorModel::FLiveEditorModel(USandboxEngine* InEngine)
	: JsonEditorModel(ToStd(FPaths::ConvertRelativePathToFull(FPaths::ProjectContentDir())))
	, Engine(InEngine)
{
	RefreshGamemodes();
	ResolveLiveAssets();
}

void FLiveEditorModel::ResolveLiveAssets()
{
	USandboxEngine* E = Engine.Get();
	if (E == nullptr || E->prefabTypes.IsEmpty())
	{
		return;
	}
	TMap<FString, FName> ByPackage; // definition / blueprint package -> UniqueID
	TMap<FString, FName> ByName;    // definition / blueprint name (lower) -> UniqueID
	for (const TPair<FName, TObjectPtr<UObjectPrefabDefinition>>& Pair : E->prefabTypes)
	{
		const UObjectPrefabDefinition* Definition = Pair.Value.Get();
		if (Definition == nullptr)
		{
			continue;
		}
		ByPackage.Add(Definition->GetOutermost()->GetName(), Pair.Key);
		ByName.Add(Definition->GetName().ToLower(), Pair.Key);
		if (const UClass* Blueprint = Definition->Blueprint.Get())
		{
			FString Name = Blueprint->GetName();
			Name.RemoveFromEnd(TEXT("_C"));
			ByName.Add(Name.ToLower(), Pair.Key);
			ByPackage.Add(Blueprint->GetOutermost()->GetName(), Pair.Key);
		}
	}
	std::vector<EditorAsset> Resolved;
	TSet<FName> Covered;
	int32 Renamed = 0, Dropped = 0, Added = 0;
	for (EditorAsset Asset : Assets)
	{
		if (Asset.Category != "Prefabs" && Asset.Category != "Meshes")
		{
			Resolved.push_back(Asset);
			continue;
		}
		FName Key(UTF8_TO_TCHAR(Asset.Name.c_str()));
		if (!E->prefabTypes.Contains(Key))
		{
			const FName* Found = ByPackage.Find(ToUE(Asset.AssetPath));
			if (Found == nullptr)
			{
				Found = ByName.Find(ToUE(Asset.Name).ToLower());
			}
			if (Found == nullptr)
			{
				++Dropped;
				continue;
			}
			Key = *Found;
			Asset.Name = ToStd(Key.ToString());
			++Renamed;
		}
		if (Covered.Contains(Key))
		{
			continue;
		}
		Covered.Add(Key);
		Resolved.push_back(Asset);
	}
	for (const TPair<FName, TObjectPtr<UObjectPrefabDefinition>>& Pair : E->prefabTypes)
	{
		if (Covered.Contains(Pair.Key))
		{
			continue;
		}
		EditorAsset Asset;
		Asset.Name = ToStd(Pair.Key.ToString());
		Asset.Category = "Prefabs";
		Asset.Path = { "Other" };
		Asset.ThumbColor = 0xFF60D060;
		Asset.AssetPath = Pair.Value != nullptr ? ToStd(Pair.Value->GetOutermost()->GetName()) : std::string();
		Resolved.push_back(Asset);
		++Added;
	}
	Assets = std::move(Resolved);
	Log("Assets resolved against the game's " + std::to_string(E->prefabTypes.Num()) + " prefab types: " + std::to_string(Renamed) + " renamed to their UniqueID, "
		+ std::to_string(Dropped) + " without a prefab type hidden, " + std::to_string(Added) + " added under Other");
}

std::string FLiveEditorModel::GamemodeLabel(const ULoadedGameMode* Loaded)
{
	// several slots run the same project (e.g. the TackleballTraining_* slots), so the slot id leads
	const FString Folder = FPaths::GetCleanFilename(Loaded->ProjectFolder); // e.g. club_golf_a2level
	return ToStd(Loaded->SlotIDString.IsEmpty() ? Folder : FString::Printf(TEXT("%s  (%s)"), *Loaded->SlotIDString, *Folder));
}

void FLiveEditorModel::RefreshGamemodes()
{
	std::vector<std::string> Names;
	std::vector<TWeakObjectPtr<ULoadedGameMode>> Modes;
	UGamemodesManager* Manager = Engine.IsValid() && Engine->GetWorld() != nullptr ? Engine->GetWorld()->GetSubsystem<UGamemodesManager>() : nullptr;
	if (Manager != nullptr)
	{
		for (ULoadedGameMode* Loaded : Manager->loadedGamemodes) // UGamemodesManager +0x368
		{
			if (Loaded != nullptr && !Loaded->ProjectFolder.IsEmpty() && Loaded->AttachedSlot != nullptr)
			{
				Modes.push_back(Loaded);
			}
		}
	}
	std::stable_sort(Modes.begin(), Modes.end(), [](const TWeakObjectPtr<ULoadedGameMode>& A, const TWeakObjectPtr<ULoadedGameMode>& B)
	{
		return GamemodeLabel(A.Get()) < GamemodeLabel(B.Get());
	});
	for (const TWeakObjectPtr<ULoadedGameMode>& Mode : Modes)
	{
		Names.push_back(GamemodeLabel(Mode.Get()));
	}
	LiveGamemodeNames = MoveTemp(Names);
	LiveGamemodes = MoveTemp(Modes);
}

// positions in the data are relative to the gamemode's parent actor (its slot): USandboxEngine::SpawnPrefab attaches with KeepRelative
void FLiveEditorModel::LocalToWorld(const EditorVec3& Local, double OutWorld[3]) const
{
	const ULoadedGameMode* G = Gamemode.Get();
	const AActor* Parent = G != nullptr ? G->parentActor.Get() : nullptr;
	const FVector World = Parent != nullptr ? Parent->GetActorTransform().TransformPosition(ToVector(Local)) : ToVector(Local);
	OutWorld[0] = World.X; OutWorld[1] = World.Y; OutWorld[2] = World.Z;
}

EditorVec3 FLiveEditorModel::WorldToLocal(const double World[3]) const
{
	const ULoadedGameMode* G = Gamemode.Get();
	const AActor* Parent = G != nullptr ? G->parentActor.Get() : nullptr;
	const FVector W(World[0], World[1], World[2]);
	const FVector Local = Parent != nullptr ? Parent->GetActorTransform().InverseTransformPosition(W) : W;
	return EditorVec3{ Local.X, Local.Y, Local.Z };
}

void FLiveEditorModel::Log(const std::string& Line)
{
	JsonEditorModel::Log(Line);
	UE_LOG(LogTemp, Log, TEXT("LevelEditor: %s"), UTF8_TO_TCHAR(Line.c_str()));
}

bool FLiveEditorModel::OpenGamemode(ULoadedGameMode* InGamemode)
{
	if (InGamemode == nullptr)
	{
		return false;
	}
	const FString LevelFile = FPaths::Combine(InGamemode->ProjectFolder, TEXT("level.json"));
	std::string Error;
	if (!Load(ToStd(LevelFile), Error))
	{
		Log(Error);
		return false;
	}
	Gamemode = InGamemode;
	CurrentGamemodeName = GamemodeLabel(InGamemode);
	Log("Editing live gamemode " + ToStd(InGamemode->GamemodeName) + " (" + ToStd(FPaths::GetCleanFilename(InGamemode->ProjectFolder)) + ")");
	return true;
}

void FLiveEditorModel::SelectGamemode(const std::string& Name)
{
	for (size_t Index = 0; Index < LiveGamemodeNames.size(); ++Index)
	{
		if (LiveGamemodeNames[Index] == Name)
		{
			OpenGamemode(LiveGamemodes[Index].Get());
			return;
		}
	}
}

UPrefabComponent* FLiveEditorModel::FindPrefab(const std::string& Id)
{
	USandboxEngine* E = Engine.Get();
	const EditorObject* Object = Find(Id);
	if (E == nullptr || Object == nullptr)
	{
		return nullptr;
	}
	const TObjectPtr<UPrefabComponent>* Found = E->objectMap.Find(ToUE(Object->Idx)); // +0x2A0, keyed by the data idx
	return Found != nullptr ? Found->Get() : nullptr;
}

std::string FLiveEditorModel::FindObjectIdForActor(const AActor* Actor)
{
	USandboxEngine* E = Engine.Get();
	if (E == nullptr || Actor == nullptr)
	{
		return std::string();
	}
	for (const TPair<FString, TObjectPtr<UPrefabComponent>>& Pair : E->objectMap)
	{
		const UPrefabComponent* Prefab = Pair.Value.Get();
		if (Prefab == nullptr || Prefab->actor == nullptr || Prefab->Gamemode != Gamemode.Get())
		{
			continue;
		}
		const AActor* PrefabActor = Prefab->actor;
		if (Actor == PrefabActor || Actor->IsAttachedTo(PrefabActor) || Actor->GetOwner() == PrefabActor || Prefab->subActors.Contains(Actor))
		{
			const std::string Idx = ToStd(Pair.Key);
			for (const EditorObject& Object : GetObjects())
			{
				if (Object.Idx == Idx)
				{
					return Object.Id;
				}
			}
		}
	}
	return std::string();
}

// ---------------------------------------------------------------- live sync
void FLiveEditorModel::CommitLive()
{
	if (ULoadedGameMode* G = Gamemode.Get())
	{
		if (UNetVarSystem* System = static_cast<UNetVarSystem*>(G->ObjectsRef.Holder))
		{
			System->Commit(); // 0x1446716c0
		}
	}
}

bool FLiveEditorModel::AddLive(const EditorObject& Object)
{
	ULoadedGameMode* G = Gamemode.Get();
	if (G == nullptr)
	{
		return false;
	}
	// the object's level.json entry -> ObjectPrefab node (the registered "ObjectPrefab" decoder), added under the gamemode's "objects":
	// ULoadedGameMode::OnObjectAdded spawns it once the system applies the add
	TSharedPtr<FJsonValue> Entry;
	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(ToUE(BuildEntryJson(Object))), Entry) || !Entry.IsValid())
	{
		Log("Could not build the net var entry of " + Object.Name);
		return false;
	}
	FNetVarJsonContext Context(Entry, ToUE(Object.Id));
	FNetVarNodePtr Node = NetVarJsonDecodeNode(Context, FName(*ToUE(Object.Id)));
	if (!Node.IsValid())
	{
		Log("Could not decode " + Object.Name);
		return false;
	}
	// queued as a pending add of "objects" (as UNetVarSystem::LoadJsonFileIntoRef 0x14466a540 does): the commit collects it, applies it and
	// the children subscription calls ULoadedGameMode::OnObjectAdded -> USandboxEngine::SpawnPrefab. (FNetVarRef::AddChild links the node
	// directly, so no commit or subscription ever sees it.)
	const FNetVarId& Parent = G->ObjectsRef.Id;
	if (Parent.StoreData == nullptr)
	{
		Log("The gamemode has no objects node");
		return false;
	}
	const FNetVarIndex PendingIndex = Parent.StoreData->AddPendingNode(Node);
	Parent.StoreData->QueuePendingAdd(Parent.Local.Index, PendingIndex.Value);
	return true;
}

bool FLiveEditorModel::RemoveLive(const EditorObject& Object)
{
	ULoadedGameMode* G = Gamemode.Get();
	if (G == nullptr)
	{
		return false;
	}
	const FNetVarId& Parent = G->ObjectsRef.Id;
	const TOptional<FNetVarId> Child = Parent.FindChildId(FName(*ToUE(Object.Id)));
	if (!Child.IsSet() || Parent.StoreData == nullptr)
	{
		return false;
	}
	if (Child->Local.PoolSelect != 0)
	{
		// a linked object: queued for removal (0x14467ce40); ULoadedGameMode::OnObjectRemoved despawns it when applied
		Parent.StoreData->QueuePendingRemove(Parent.Local.Index, Child->Local.Index);
	}
	else
	{
		// still a pending add (spawned in this editor session and not applied yet): dropped from the queue (0x1446744b0)
		Parent.StoreData->UnqueuePendingAdd(Parent.Local.Index, Child->Local.Index);
	}
	return true;
}

void FLiveEditorModel::ApplyTransformLive(const EditorObject& Object)
{
	if (UPrefabComponent* Prefab = FindPrefab(Object.Id))
	{
		// positions / rotations are slot-relative, as in level.json (the prefab data)
		Prefab->SetEditorRelativePosition(ToVector(Object.Position));                                             // I-vtable slot 17
		Prefab->SetEditorRelativeRotation(FQuat(FRotator(Object.Rotation.X, Object.Rotation.Y, Object.Rotation.Z))); // slot 19
		Prefab->SetEditorRelativeScale(ToVector(Object.Scale));                                                    // slot 18
	}
}

void FLiveEditorModel::ApplyFieldsLive(const EditorObject& Object)
{
	UPrefabComponent* Prefab = FindPrefab(Object.Id);
	if (Prefab == nullptr)
	{
		return;
	}
	if (TOptional<FNetVarRef> Name = Prefab->RootRef.FindChild(FName(TEXT("name"))))
	{
		NetVarSetString(Name.GetValue(), ToUE(Object.Name));
	}
	if (TOptional<FNetVarRef> Meta = Prefab->RootRef.FindChild(FName(TEXT("__metadata"))))
	{
		if (TOptional<FNetVarRef> Interactable = Meta->FindChild(FName(TEXT("isInteractable"))))
		{
			NetVarSetBool(Interactable.GetValue(), Object.bInteractable);
		}
		if (TOptional<FNetVarRef> Folder = Meta->FindChild(FName(TEXT("folderName"))))
		{
			NetVarSetString(Folder.GetValue(), ToUE(Object.Folder));
		}
		if (TOptional<FNetVarRef> Priority = Meta->FindChild(FName(TEXT("orderPriority"))))
		{
			NetVarSetNumber(Priority.GetValue(), (float)Object.OrderPriority);
		}
	}
}

void FLiveEditorModel::SyncLive(const std::vector<EditorObject>& Before)
{
	if (!Gamemode.IsValid())
	{
		return;
	}
	std::map<std::string, const EditorObject*> Old;
	for (const EditorObject& Object : Before)
	{
		Old[Object.Id] = &Object;
	}
	bool bChanged = false;
	std::vector<std::string> Added;
	std::vector<const EditorObject*> Respawn; // whole-entry changes (server / game data, scripts, references): despawned, then spawned again
	for (const EditorObject& Object : GetObjects())
	{
		const auto Found = Old.find(Object.Id);
		if (Found == Old.end())
		{
			if (AddLive(Object))
			{
				bChanged = true;
				Added.push_back(Object.Id);
			}
			continue;
		}
		const EditorObject& Was = *Found->second;
		if (Was.ServerDataJson != Object.ServerDataJson || Was.GameDataJson != Object.GameDataJson || Was.ComponentsJson != Object.ComponentsJson
			|| Was.ReferencesJson != Object.ReferencesJson || Was.bServerOnly != Object.bServerOnly || Was.PrefabType != Object.PrefabType)
		{
			Respawn.push_back(&Object);
			Old.erase(Found);
			continue;
		}
		if (!(Was.Position == Object.Position) || !(Was.Rotation == Object.Rotation) || !(Was.Scale == Object.Scale))
		{
			ApplyTransformLive(Object);
			bChanged = true;
		}
		if (Was.Name != Object.Name || Was.bInteractable != Object.bInteractable || Was.Folder != Object.Folder || Was.OrderPriority != Object.OrderPriority)
		{
			ApplyFieldsLive(Object);
			bChanged = true;
		}
		Old.erase(Found);
	}
	for (const auto& Removed : Old)
	{
		bChanged |= RemoveLive(*Removed.second);
	}
	if (!Respawn.empty())
	{
		// the removal is applied first (its own commit): the object is added again under the same key
		for (const EditorObject* Object : Respawn)
		{
			RemoveLive(*Object);
		}
		CommitLive();
		for (const EditorObject* Object : Respawn)
		{
			if (AddLive(*Object))
			{
				Added.push_back(Object->Id);
			}
		}
		bChanged = true;
	}
	if (bChanged)
	{
		CommitLive();
	}
	for (const std::string& Id : Added)
	{
		const EditorObject* Object = Find(Id);
		UPrefabComponent* Prefab = FindPrefab(Id);
		if (Object == nullptr)
		{
			continue;
		}
		if (Prefab != nullptr && Prefab->actor != nullptr && !Object->Scripts.empty())
		{
			EnsureScripts(Prefab);
		}
		if (Prefab != nullptr && Prefab->actor != nullptr)
		{
			const FVector At = Prefab->actor->GetActorLocation();
			Log("Spawned " + Object->Name + " (" + Object->PrefabType + ") at " + ToStd(At.ToCompactString()));
		}
		else
		{
			Log("Added " + Object->Name + " (" + Object->PrefabType + ") but no prefab actor was spawned for it");
		}
	}
}

// ---------------------------------------------------------------- edits: the file model, then the live push
void FLiveEditorModel::SetTransform(const std::string& Id, const EditorVec3& Position, const EditorVec3& Rotation, const EditorVec3& Scale, const char* What)
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::SetTransform(Id, Position, Rotation, Scale, What);
	SyncLive(Before);
}

void FLiveEditorModel::Rename(const std::string& Id, const std::string& Name)
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::Rename(Id, Name);
	SyncLive(Before);
}

void FLiveEditorModel::SetInteractable(const std::string& Id, bool bInteractable)
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::SetInteractable(Id, bInteractable);
	SyncLive(Before);
}

void FLiveEditorModel::DeleteObjects(const std::vector<std::string>& Ids)
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::DeleteObjects(Ids);
	SyncLive(Before);
}

std::vector<std::string> FLiveEditorModel::DuplicateObjects(const std::vector<std::string>& Ids)
{
	const std::vector<EditorObject> Before = GetObjects();
	std::vector<std::string> NewIds = JsonEditorModel::DuplicateObjects(Ids);
	SyncLive(Before);
	return NewIds;
}

void FLiveEditorModel::ResetToDefault(const std::vector<std::string>& Ids)
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::ResetToDefault(Ids);
	SyncLive(Before);
}

std::string FLiveEditorModel::SpawnAsset(const EditorAsset& Asset, const EditorVec3& Position)
{
	USandboxEngine* E = Engine.Get();
	if (E != nullptr && !E->prefabTypes.Contains(FName(Asset.Name.c_str())))
	{
		Log("Cannot spawn " + Asset.Name + ": the game has no prefab type with that id");
		return std::string();
	}
	const std::vector<EditorObject> Before = GetObjects();
	std::string Id = JsonEditorModel::SpawnAsset(Asset, Position);
	SyncLive(Before);
	return Id;
}

void FLiveEditorModel::Undo()
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::Undo();
	SyncLive(Before);
}

void FLiveEditorModel::Redo()
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::Redo();
	SyncLive(Before);
}

void FLiveEditorModel::JumpToHistory(int Index)
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::JumpToHistory(Index);
	SyncLive(Before);
}

// Start / Stop Gamemode: the entry's "running" bool (ULoadedGameMode::OnRunningChanged runs / stops the prefabs' play)
void FLiveEditorModel::StartGamemode()
{
	ULoadedGameMode* G = Gamemode.Get();
	if (G == nullptr)
	{
		return;
	}
	if (TOptional<FNetVarRef> Running = G->RootRef.FindChild(FName(TEXT("running"))))
	{
		NetVarSetBool(Running.GetValue(), !G->bRunning);
		if (UNetVarSystem* System = static_cast<UNetVarSystem*>(G->RootRef.Holder))
		{
			System->Commit();
		}
		Log(G->bRunning ? "Stopping gamemode" : "Starting gamemode");
	}
}

bool FLiveEditorModel::IsGamemodeRunning() const
{
	const ULoadedGameMode* G = Gamemode.Get();
	return G != nullptr && G->bRunning;
}

// ---------------------------------------------------------------- whole-entry edits, templates
void FLiveEditorModel::SetObjectData(const std::string& Id, const std::string& Field, const std::string& Json, const std::string& What)
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::SetObjectData(Id, Field, Json, What);
	SyncLive(Before);
}

void FLiveEditorModel::SetFolder(const std::vector<std::string>& Ids, const std::string& Folder)
{
	const std::vector<EditorObject> Before = GetObjects();
	JsonEditorModel::SetFolder(Ids, Folder);
	SyncLive(Before);
}

std::vector<std::string> FLiveEditorModel::SpawnTemplate(const EditorAsset& Template, const EditorVec3& Position)
{
	const std::vector<EditorObject> Before = GetObjects();
	std::vector<std::string> Ids = JsonEditorModel::SpawnTemplate(Template, Position);
	SyncLive(Before);
	return Ids;
}

// ---------------------------------------------------------------- scripts
void FLiveEditorModel::EnsureScripts(UPrefabComponent* Prefab)
{
	if (Prefab == nullptr || Prefab->actor == nullptr || Prefab->scriptComponent != nullptr)
	{
		return;
	}
	ULuauScriptComponent* Script = NewObject<ULuauScriptComponent>(Prefab->actor, NAME_None, RF_Transient);
	Script->RegisterComponent();
	Prefab->actor->AddInstanceComponent(Script);
	ULoadedGameMode* G = Prefab->Gamemode;
	Script->FolderLocation = G != nullptr ? FPaths::Combine(G->ProjectFolder, TEXT("Scripts")) : FString();
	Prefab->scriptComponent = Script;
	ReloadScripts(Prefab);
}

void FLiveEditorModel::ReloadScripts(UPrefabComponent* Prefab)
{
	if (Prefab == nullptr || Prefab->scriptComponent == nullptr)
	{
		return;
	}
	ULuauScriptComponent* Script = Prefab->scriptComponent;
	Script->UnloadScripts();
	Script->LoadPrefabScripts(Prefab);
	if (Prefab->PrefabState == 3) // playing
	{
		Script->BindExternalReferences(Prefab);
		Script->CallScriptFunction("BeginPlay");
	}
}

void FLiveEditorModel::RecompileScripts(const std::vector<std::string>& Ids)
{
	int Count = 0;
	for (const std::string& Id : Ids)
	{
		UPrefabComponent* Prefab = FindPrefab(Id);
		const EditorObject* Object = Find(Id);
		if (Prefab == nullptr || Object == nullptr)
		{
			continue;
		}
		if (Prefab->scriptComponent == nullptr && !Object->Scripts.empty())
		{
			EnsureScripts(Prefab);
		}
		else
		{
			ReloadScripts(Prefab);
		}
		++Count;
	}
	Log("Recompiled the scripts of " + std::to_string(Count) + " object(s)");
}

void FLiveEditorModel::RecompileAllScripts()
{
	if (USandboxEngine* E = Engine.Get())
	{
		E->HandleRecompileScript(); // the "Recompile_Script" net event handler: every prefab's scripts
		Log("Recompiled all scripts");
	}
}

std::vector<std::string> FLiveEditorModel::GetNativeComponents(const std::string& Id)
{
	std::vector<std::string> Names;
	if (UPrefabComponent* Prefab = FindPrefab(Id))
	{
		for (const TPair<FString, TObjectPtr<ULuauBehavior>>& Pair : Prefab->CComponentsIDTable)
		{
			Names.push_back(ToStd(Pair.Key) + " (" + ToStd(GetNameSafe(Pair.Value ? Pair.Value->GetClass() : nullptr)) + ")");
		}
	}
	std::sort(Names.begin(), Names.end());
	return Names;
}

std::vector<std::string> FLiveEditorModel::GetNativeProperties(const std::string& Id)
{
	std::vector<std::string> Names;
	if (UPrefabComponent* Prefab = FindPrefab(Id))
	{
		for (const TPair<FString, TObjectPtr<ULuauBehavior>>& Pair : Prefab->CComponentsIDTable)
		{
			if (const ULuauBehavior* Behavior = Pair.Value.Get())
			{
				for (const FName& Name : Behavior->DefaultNetVarNames) // "default__*" net vars, set from serverData
				{
					const std::string Key = ToStd(Name.ToString());
					if (std::find(Names.begin(), Names.end(), Key) == Names.end())
					{
						Names.push_back(Key);
					}
				}
			}
		}
	}
	std::sort(Names.begin(), Names.end());
	return Names;
}
