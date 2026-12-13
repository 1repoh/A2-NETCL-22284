// @reconstructed
// NOTE: Done: GetDataFilePath (slot 87), SaveProjectFile (slot 88) and GetDataFolderPath (slot 89). No native UFUNCTIONs.
// NOTE: finding: GetDataFilePath / GetDataFolderPath append "_a2quests..." to the absolute FullPath without a separator, while
// NOTE:   SaveProjectFile writes <FullPath + "_a2quests">/project.json from the raw FullPath.
#include "USandboxQuestFile.h"
#include "USandboxProjectQuestData.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Dom/JsonObject.h"
#include "JsonObjectConverter.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

// 0x144723670: UtcNow round-tripped through ToString ("%Y.%m.%d-%H.%M.%S", 0x1410f4290) and FDateTime::Parse (0x1410eb720), i.e.
// truncated to whole seconds.
static FDateTime SandboxUtcNowSeconds()
{
	FDateTime Result(0);
	FDateTime::Parse(FDateTime::UtcNow().ToString(), Result);
	return Result;
}

// slot 87, 0x1446dbbb0
FString USandboxQuestFile::GetDataFilePath()
{
	FString Path = FullPath; // +0x30
	Path = IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*Path);
	Path += "_a2quests/quests.json";
	return Path;
}

// slot 88, 0x144702010: stamps and writes the project settings (project.json). The quest table itself is written by
// USandboxProjectQuestData::SaveToFolder (quests.json).
bool USandboxQuestFile::SaveProjectFile()
{
	if (ProjectData == nullptr) // +0x50
	{
		return false;
	}
	ProjectData->Settings.SaveTime = SandboxUtcNowSeconds(); // +0x90 (Settings +0x50, SaveTime +0x40)
	const FString Path = FPaths::Combine(FullPath + FString("_a2quests"), FString("project.json")); // 0x141101310

	TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
	if (!FJsonObjectConverter::UStructToJsonObject(FProjectDataInstance::StaticStruct(), &ProjectData->Settings, JsonObject, 0, 0)) // 0x141fac120
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to convert project settings to json object %s"), *Path); // record 0x14804c0a0
		return false;
	}
	FString JsonString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&JsonString, 0); // 0x141172830
	if (!FJsonSerializer::Serialize(JsonObject, Writer, true))                        // 0x141180370
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to convert json string to JSON Project settings %s"), *Path); // record 0x14804c180
		return false;
	}
	if (!FFileHelper::SaveStringToFile(JsonString, *Path, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0)) // 0x1410f1a60
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to write to path %s"), *Path); // record 0x14804c218
		return false;
	}
	return true;
}

// slot 89, 0x1446dbd90
FString USandboxQuestFile::GetDataFolderPath()
{
	FString Path = FullPath;
	Path = IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*Path);
	return Path + FString("_a2quests");
}
