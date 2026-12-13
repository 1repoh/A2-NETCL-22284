// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "USandboxProjectManager.generated.h"

class UObject;
class USandboxProject;
class USandboxProjectFile;
class FJsonObject;
class USandboxProjectDataBundle;
class USandboxProjectManager;

// Shared state created by USandboxProjectManager::Initialize 0x1446e0ed0 (MakeShared 0x1446b3fc0: controller vtable 0x14804ef50, payload
// 0x238 bytes, ctor 0x1446bfea0). Only the manager back-pointer (+0x00) is written by the reconstructed code; the rest of the payload
// (two SRW locks at +0x08 / +0x170 and six 0x50-byte maps) belongs to the async project loading, which is not modelled. Name INFERRED.
struct FSandboxProjectLoadContext
{
	TWeakObjectPtr<USandboxProjectManager> Manager; // +0x00
};

// shipping size 0x4E0
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectManager : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1446e0ed0 (no Super call in shipping)
	virtual void Deinitialize() override;                                   // slot 89, 0x1446d1280 (no Super call in shipping)

	// Non-reflected members (shipping offsets). Names INFERRED (from the SandboxFileSystem log texts).
	TWeakObjectPtr<USandboxProjectManager> WeakThis; // +0x50 (Initialize: = this; copied into LoadContext)
	FProjectMapping BakedProjectMapping;              // +0x58  read from ProjectMappingLocation (sources = BakedFile)
	FProjectMapping RuntimeProjectMapping;            // +0x1E8 read from / saved to RuntimeProjectMappingLocation (sources = LiveFile)
	TSharedPtr<FSandboxProjectLoadContext> LoadContext; // +0x468

	// 0x149C09E20 (static init 0x140ea30f0): <ProjectContentDir>/LevelDefinitions/ProjectMapping.json
	static const FString& GetProjectMappingLocation();
	// 0x149C09E40 (static init 0x140ea3380): <UserDir>/Another-Axiom/A2/SandboxProjects/ProjectMapping.json
	static const FString& GetRuntimeProjectMappingLocation();
	// 0x1446f68d0 (Deinitialize): writes RuntimeProjectMapping to the runtime location. Name INFERRED.
	void SaveRuntimeProjectMapping();
	// 0x1446ff480: clears the async flags of a bundle, its ProjectData and (recursively) its SubProjects. Name INFERRED.
	static void ClearBundleAsyncFlags(USandboxProjectDataBundle* Bundle);

public:
	UPROPERTY()
	TMap<FGuid, TObjectPtr<USandboxProject>> Cache_Projects; // 0x0378
	UPROPERTY()
	TMap<FProjectSource, TObjectPtr<USandboxProjectFile>> ProjectFiles; // 0x03C8
	// shipping +0x418 (non-reflected): project settings by source, filled by USandboxProjectData::SaveToFolder 0x1447023c0
	// (Add 0x1446AF210; pair stride 0xD0). Name INFERRED.
	TMap<FProjectSource, FProjectDataInstance> ProjectDataBySource;
	UPROPERTY()
	TMap<FString, FGuid> CloudLinksToIDs; // 0x0478
	UPROPERTY()
	TArray<TObjectPtr<UObject>> AsyncCreatedObjects; // 0x04D0

	// 0x140ea2fa0 (static init of 0x149C09E10): <ProjectContentDir>/LevelDefinitions, the root of the built-in projects.
	static FString GetLevelDefinitionsDir();

	// 0x1446e8190 (file form of the project load, bBuiltIn = true): Path loses a ".json" / ".a2project" / ".a2level" suffix and a leading "/",
	// then resolves under the LevelDefinitions root: a project folder (<Path>/level.json, scripts under <Path>/Scripts) or a single
	// <Path>.json level. OutLevel is the parsed level ({"value": {...}, "key": ...}); OutProjectFolder the folder scripts resolve against.
	bool LoadLevelDefinition(const FString& Path, TSharedPtr<FJsonObject>& OutLevel, FString& OutProjectFolder) const;
};
