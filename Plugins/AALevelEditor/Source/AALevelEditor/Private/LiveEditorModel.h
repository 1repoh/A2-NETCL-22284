// The in-game editor model: the level.json model of the edited gamemode (JsonEditorModel: undo/redo, duplicate, save) kept in step
// with the live game. After every edit the change set (objects added / removed / moved / renamed / re-flagged) is pushed into the
// gamemode's NetVars "objects" node (SandboxEngine spawns / despawns prefabs from it) and the prefabs' editor setters
// (UPrefabComponent::SetEditorRelative*, which write the prefab data and move the actor). Save writes the gamemode's level.json.
#pragma once

#include "CoreMinimal.h"
#include "UObject/WeakObjectPtr.h"
#include "JsonEditorModel.h"

class USandboxEngine;
class ULoadedGameMode;
class UPrefabComponent;

class FLiveEditorModel : public JsonEditorModel
{
public:
	explicit FLiveEditorModel(USandboxEngine* InEngine);

	// loaded gamemodes (the Gamemodes panel), refreshed by the subsystem while the editor is open (gamemodes keep attaching after it opens)
	void RefreshGamemodes();
	// the asset browser's prefab tiles resolved against USandboxEngine::prefabTypes (keyed by settings UniqueID): tiles named after the
	// asset / blueprint get the UniqueID, unresolvable ones are dropped, prefab types the file scan missed are added under "Other"
	void ResolveLiveAssets();
	bool OpenGamemode(ULoadedGameMode* InGamemode);
	ULoadedGameMode* GetGamemode() const { return Gamemode.Get(); }
	USandboxEngine* GetEngine() const { return Engine.Get(); }

	// the spawned prefab of an editor object (USandboxEngine::objectMap is keyed by the object's idx)
	UPrefabComponent* FindPrefab(const std::string& Id);
	// the editor object whose prefab owns Actor (directly or as an attached / owned actor), "" when none
	std::string FindObjectIdForActor(const AActor* Actor);

	// IEditorModel
	const std::vector<std::string>& GetGamemodes() const override { return LiveGamemodeNames; }
	void SelectGamemode(const std::string& Name) override;
	void SetTransform(const std::string& Id, const EditorVec3& Position, const EditorVec3& Rotation, const EditorVec3& Scale, const char* What) override;
	void Rename(const std::string& Id, const std::string& Name) override;
	void SetInteractable(const std::string& Id, bool bInteractable) override;
	void DeleteObjects(const std::vector<std::string>& Ids) override;
	std::vector<std::string> DuplicateObjects(const std::vector<std::string>& Ids) override;
	void ResetToDefault(const std::vector<std::string>& Ids) override;
	std::string SpawnAsset(const EditorAsset& Asset, const EditorVec3& Position) override;
	void Undo() override;
	void Redo() override;
	void JumpToHistory(int Index) override;
	void StartGamemode() override;
	bool IsGamemodeRunning() const override;
	std::string GetCurrentGamemode() const override { return CurrentGamemodeName; }
	void LocalToWorld(const EditorVec3& Local, double OutWorld[3]) const override;
	EditorVec3 WorldToLocal(const double World[3]) const override;
	void PreviewTransform(const EditorObject& Object) override { ApplyTransformLive(Object); }
	void Log(const std::string& Line) override;
	void SetObjectData(const std::string& Id, const std::string& Field, const std::string& Json, const std::string& What) override;
	void SetFolder(const std::vector<std::string>& Ids, const std::string& Folder) override;
	std::vector<std::string> SpawnTemplate(const EditorAsset& Template, const EditorVec3& Position) override;
	void RecompileScripts(const std::vector<std::string>& Ids) override;
	void RecompileAllScripts() override;
	std::vector<std::string> GetNativeComponents(const std::string& Id) override;
	std::vector<std::string> GetNativeProperties(const std::string& Id) override;

	// the gamemodes panel entry of a loaded gamemode ("slot (project folder)"); the list is refreshed by the subsystem while open
	static std::string GamemodeLabel(const ULoadedGameMode* Loaded);

private:
	// pushes the difference between Before and the current objects into the live gamemode, then commits the net var system
	void SyncLive(const std::vector<EditorObject>& Before);
	bool AddLive(const EditorObject& Object);
	bool RemoveLive(const EditorObject& Object);
	void ApplyTransformLive(const EditorObject& Object);
	void ApplyFieldsLive(const EditorObject& Object);
	void CommitLive();
	// a prefab with user scripts whose blueprint has no ULuauScriptComponent gets one (FolderLocation = <project>/Scripts)
	void EnsureScripts(UPrefabComponent* Prefab);
	// UnloadScripts, LoadPrefabScripts, then bind + BeginPlay when playing (USandboxEngine::HandleRecompileScript for one prefab)
	void ReloadScripts(UPrefabComponent* Prefab);

	TWeakObjectPtr<USandboxEngine> Engine;
	TWeakObjectPtr<ULoadedGameMode> Gamemode;
	std::vector<std::string> LiveGamemodeNames;
	std::vector<TWeakObjectPtr<ULoadedGameMode>> LiveGamemodes;
	std::string CurrentGamemodeName;
};
