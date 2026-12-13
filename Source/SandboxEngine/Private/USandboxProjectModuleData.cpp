// @reconstructed
// NOTE: Done: BeginDestroy (slot 22, 0x1446cb270), SerializeProjectData (slot 87, 0x1446d22c0), SaveToFolder (slot 88, 0x1447024a0).
// NOTE: Non-reflected members +0x150 LevelNode, +0x158 Scripts, +0x1A8 SubProjectSettings (see the header).
// NOTE: SaveToFolder writes <FolderPath>_a2level/{level.json, Scripts/*, project.json, subprojects.json}. Log records: LogTemp
// NOTE:   0x14804e738 / 0x14804e7b8 / 0x14804e7d8 (project.json), 0x14804e7f8 / 0x14804e818 / 0x14804e838 (subprojects.json).
#include "USandboxProjectModuleData.h"
#include "NetVarStore.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Dom/JsonObject.h"
#include "JsonObjectConverter.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "NetVarJsonEncoder.h"

// 0x144677a40 (NetVars NetVarWriteJsonFile): writes Node as {"value": <encoded node>, "key": <name>} through the per-type JSON encoder
// table 0x14957D5D0 (NetVarJsonEncoder.cpp; SandboxEngine pushes the "ObjectPrefab" / "ObjectMetaData" entries).
static bool SandboxWriteLevelNodeJson(FString JsonFilePath, FNetworkedVariable* Node)
{
	return NetVarWriteJsonFile(MoveTemp(JsonFilePath), Node);
}

// slot 22, 0x1446cb270
void USandboxProjectModuleData::BeginDestroy()
{
	LevelNode.Reset(); // `if (Node) NetVarReleaseNode(Node)` (0x14465c730), then cleared
	Super::BeginDestroy(); // UObject::BeginDestroy 0x1412ca8e0
}

// slot 87, 0x1446d22c0
void USandboxProjectModuleData::SerializeProjectData(FArchive& Ar)
{
	Super::SerializeProjectData(Ar); // 0x1446d2120
	if (SerializedVersion > 1)       // +0x30
	{
		FGamemodeSubProjectSettings::StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)&SubProjectSettings, FGamemodeSubProjectSettings::StaticStruct(), nullptr); // 0x1411fb2a0
	}
	Ar << Scripts; // 0x1410373e0
	if (!Ar.IsLoading())
	{
		NetVarSerializeNode(Ar, LevelNode.Get()); // 0x1446628d0
	}
	else
	{
		FNetVarNodePtr Loaded = NetVarDeserializeNode(Ar); // 0x14465b360
		if (!Ar.IsError()) // FArchiveState +0x29 bit 1; on error the read node is dropped and LevelNode is kept
		{
			LevelNode = MoveTemp(Loaded);
		}
	}
}

// slot 88, 0x1447024a0
bool USandboxProjectModuleData::SaveToFolder(const FString& FolderPath)
{
	Super::SaveToFolder(FolderPath); // 0x1447023c0 (result ignored)

	const FString LevelPath = FPaths::Combine(FolderPath + FString("_a2level"), FString("level.json")); // 0x141101310
	if (!SandboxWriteLevelNodeJson(LevelPath, LevelNode.Get()))
	{
		return false;
	}

	// Replace the scripts: delete every *.luau FindFiles reports (it returns bare file names, which shipping deletes as given), then
	// write each script as <Scripts>/<name>.
	const FString ScriptsDir = FPaths::Combine(FolderPath + FString("_a2level"), FString("Scripts"));
	TArray<FString> ExistingScripts;
	IFileManager::Get().FindFiles(ExistingScripts, *ScriptsDir, TEXT(".luau")); // vslot +0x70
	for (const FString& File : ExistingScripts)
	{
		IFileManager::Get().Delete(*FString(File), false, false, false); // vslot +0x30
	}
	for (const TPair<FName, FString>& Script : Scripts)
	{
		FFileHelper::SaveStringToFile(Script.Value, *FPaths::Combine(ScriptsDir, Script.Key.ToString()), FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0); // 0x1410f1a60
	}

	// project.json: the settings without the two migration fields.
	{
		const FString ProjectPath = FPaths::Combine(FolderPath + FString("_a2level"), FString("project.json"));
		TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
		if (!FJsonObjectConverter::UStructToJsonObject(FProjectDataInstance::StaticStruct(), &Settings, JsonObject, 0, 0)) // 0x141fac120
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to convert project settings to json object %s"), *ProjectPath);
			return false;
		}
		JsonObject->RemoveField(TEXT("MetaProjectVersion"));      // 0x14117a430
		JsonObject->RemoveField(TEXT("SandboxMigrationVersion"));
		FString JsonString;
		TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&JsonString, 0); // 0x141172830
		if (!FJsonSerializer::Serialize(JsonObject, Writer, true))                        // 0x141180370
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to convert json string to JSON Project settings %s"), *ProjectPath);
			return false;
		}
		if (!FFileHelper::SaveStringToFile(JsonString, *ProjectPath, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0))
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to write to path %s"), *ProjectPath);
			return false;
		}
	}

	// subprojects.json
	const FString SubProjectsPath = FPaths::Combine(FolderPath + FString("_a2level"), FString("subprojects.json"));
	TSharedRef<FJsonObject> SubJsonObject = MakeShared<FJsonObject>();
	if (!FJsonObjectConverter::UStructToJsonObject(FGamemodeSubProjectSettings::StaticStruct(), &SubProjectSettings, SubJsonObject, 0, 0))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to convert project settings to json object %s"), *SubProjectsPath);
		return false;
	}
	FString SubJsonString;
	TSharedRef<TJsonWriter<>> SubWriter = TJsonWriterFactory<>::Create(&SubJsonString, 0);
	if (!FJsonSerializer::Serialize(SubJsonObject, SubWriter, true))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to convert json string to JSON Project settings %s"), *SubProjectsPath);
		return false;
	}
	if (!FFileHelper::SaveStringToFile(SubJsonString, *SubProjectsPath, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to write to path %s"), *SubProjectsPath);
		return false;
	}
	return true;
}

// ctor 0x1446a9ce0 (shipping; USandboxProjectData() 0x1446aa300 first)
USandboxProjectModuleData::USandboxProjectModuleData()
{
	// LevelNode (+0x150) = an empty object node named "" (Malloc 0xA0 + FNetworkedObject ctor 0x14464b970, tracked 0x144648020).
	FNetworkedObject* Root = new FNetworkedObject(FName(TEXT("")));
	NetVarTrackObjectAllocation(Root);
	LevelNode = FNetVarNodePtr(Root);
}
