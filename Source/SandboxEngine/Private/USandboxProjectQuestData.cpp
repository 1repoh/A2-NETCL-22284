// @reconstructed
// NOTE: Done: SerializeProjectData (slot 87, 0x1446d23d0) and SaveToFolder (slot 88, 0x1447033c0): <FolderPath>_a2quests/quests.json
// NOTE:   (the quest table, pretty printed) and project.json (the settings). Log records (LogTemp): 0x14804eb28, 0x14804ebf8 (quests.json),
// NOTE:   0x14804ec18 / 0x14804ec38 / 0x14804ec58 (project.json).
#include "USandboxProjectQuestData.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Dom/JsonObject.h"
#include "JsonObjectConverter.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

// slot 87, 0x1446d23d0
void USandboxProjectQuestData::SerializeProjectData(FArchive& Ar)
{
	Super::SerializeProjectData(Ar); // 0x1446d2120
	FAAQuestFullTable::StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)&QuestData, FAAQuestFullTable::StaticStruct(), nullptr); // 0x1446808b0, 0x1411fb2a0
}

// slot 88, 0x1447033c0
bool USandboxProjectQuestData::SaveToFolder(const FString& FolderPath)
{
	Super::SaveToFolder(FolderPath); // 0x1447023c0 (result ignored)

	const FString QuestsPath = FPaths::Combine(FolderPath + FString("_a2quests"), FString("quests.json")); // 0x141101310
	FString QuestsJson;
	if (!FJsonObjectConverter::UStructToJsonObjectString(FAAQuestFullTable::StaticStruct(), &QuestData, QuestsJson, 0, 0, 0, nullptr, true)) // 0x141fac1b0
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to convert quest data to json %s"), *QuestsPath);
		return false;
	}
	if (!FFileHelper::SaveStringToFile(QuestsJson, *QuestsPath, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0)) // 0x1410f1a60
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to write to path %s"), *QuestsPath);
		return false;
	}

	const FString ProjectPath = FPaths::Combine(FolderPath + FString("_a2quests"), FString("project.json"));
	TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
	if (!FJsonObjectConverter::UStructToJsonObject(FProjectDataInstance::StaticStruct(), &Settings, JsonObject, 0, 0)) // 0x141fac120
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to convert project settings to json object %s"), *ProjectPath);
		return false;
	}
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
	return true;
}
