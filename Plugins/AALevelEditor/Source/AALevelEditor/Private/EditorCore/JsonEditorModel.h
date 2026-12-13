// IEditorModel over a level.json file (Content/LevelDefinitions/<level>/level.json). Edits are kept in memory with snapshot undo and
// written back by Save().
#pragma once

#include "EditorModel.h"
#ifndef JSON_NOEXCEPTION
#define JSON_NOEXCEPTION 1 // Unreal builds without exceptions; parse errors are checked through is_discarded()
#endif
#include "ThirdParty/nlohmann/json.hpp"

class JsonEditorModel : public IEditorModel
{
public:
	explicit JsonEditorModel(const std::string& ContentDir);

	const std::string& GetLevelPath() const override { return LevelPath; }
	const std::string& GetLevelTitle() const override { return LevelTitle; }
	bool IsLive() const override { return true; }

	std::vector<EditorObject>& GetObjects() override { return Objects; }
	const std::vector<EditorAsset>& GetAssets() const override { return Assets; }
	const std::vector<EditorCollection>& GetCollections() const override { return Collections; }
	const std::vector<std::string>& GetGamemodes() const override { return Gamemodes; }
	const std::vector<EditorHistoryEntry>& GetHistory() const override { return History; }
	int GetHistoryCursor() const override { return HistoryCursor; }

	void SetTransform(const std::string& Id, const EditorVec3& Position, const EditorVec3& Rotation, const EditorVec3& Scale, const char* What) override;
	void Rename(const std::string& Id, const std::string& Name) override;
	void SetInteractable(const std::string& Id, bool bInteractable) override;
	void SetComponentField(const std::string& Id, const std::string& Field, const std::string& Value) override;
	void DeleteObjects(const std::vector<std::string>& Ids) override;
	std::vector<std::string> DuplicateObjects(const std::vector<std::string>& Ids) override;
	void ResetToDefault(const std::vector<std::string>& Ids) override;
	std::string SpawnAsset(const EditorAsset& Asset, const EditorVec3& Position) override;
	void Undo() override;
	void Redo() override;
	void JumpToHistory(int Index) override;

	bool Save(std::string& OutError) override;
	bool Load(const std::string& Path, std::string& OutError) override;

	void SetObjectData(const std::string& Id, const std::string& Field, const std::string& Json, const std::string& What) override;
	void SetFolder(const std::vector<std::string>& Ids, const std::string& Folder) override;
	std::string GetScriptsFolder() const override;
	std::vector<std::string> ListScriptFiles() const override;
	bool ReadScript(const std::string& File, std::string& Out) const override;
	bool WriteScript(const std::string& File, const std::string& Text) override;
	bool CreateTemplate(const std::vector<std::string>& Ids, const std::string& Name, std::string& OutError) override;
	std::vector<std::string> SpawnTemplate(const EditorAsset& Template, const EditorVec3& Position) override;

	void StartGamemode() override;
	bool IsGamemodeRunning() const override { return bRunning; }

	void Log(const std::string& Line) override { LogLines.push_back(Line); }
	const std::vector<std::string>& GetLog() const override { return LogLines; }

	// The object's level.json entry ({"type": "ObjectPrefab", "value": {...}}), built from the source entry (its own, or the object it was
	// duplicated from) with the edited fields written over it. Used by Save and by the in-game host to add objects live.
	std::string BuildEntryJson(const EditorObject& Object) const;

protected:
	nlohmann::ordered_json BuildEntry(const EditorObject& Object) const;
	EditorObject* Find(const std::string& Id);
	void Commit(const std::string& Description); // records the state after an edit
	virtual void ScanAssets();
	void ScanTemplates();
	static std::vector<std::string> ScriptsOf(const std::string& ComponentsJson);
	static std::string NewGuid();
	static std::string IdxFromKey(const std::string& Key); // "00000000" + key[8..], the form level.json idx values take

	std::string ContentDir;
	std::string LevelPath;
	std::string LevelTitle;
	nlohmann::ordered_json Document;
	std::vector<EditorObject> Objects;
	std::vector<EditorObject> Defaults; // the objects as loaded (Reset To Default)
	std::vector<EditorAsset> Assets;
	std::vector<EditorCollection> Collections;
	std::vector<std::string> Gamemodes;
	std::vector<EditorHistoryEntry> History;
	std::vector<std::vector<EditorObject>> Snapshots; // Snapshots[i] = state after History[i]
	int HistoryCursor = -1;
	std::vector<std::string> LogLines;
	bool bRunning = false;
};
