// @reconstructed
// NOTE: Done: ctor 0x1452f3b50 (zeroes +0x30/+0x38/+0x40 = LoadSucceededHandle/LoadFailedHandle/bPersistentReadPending), Initialize,
// NOTE:   OnWorldBeginPlay 0x145471fb0 (quest table load + binding), OnQuestProgressionUpdated (impl 0x145470c70),
// NOTE:   ApplyQuestProgression 0x14545e970 (ClientWritePersistentData), ClientReadPersistentData 0x14545e8b0 and its two handlers
// NOTE:   0x14545e580 / 0x14545e7c0. Persistence key "player_quests" (qword_149C5CCF0).
#include "UA2ProgressionBinderSystem.h"
#include "UClientProgression.h"
#include "UServerProgression.h"
#include "UQuestAssets.h"
#include "UA2DataAssetSubsystem.h"
#include "UA2PersistenceSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "JsonObjectConverter.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/MemoryReader.h"

// qword_149C5CCF0, initialised by the static ctor at 0x140f0a130
static const FString QuestsPersistenceKey(TEXT("player_quests"));

UA2ProgressionBinderSystem::UA2ProgressionBinderSystem()
{
}

void UA2ProgressionBinderSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UClientProgression::StaticClass());
	Collection.InitializeDependency(UServerProgression::StaticClass());
}

// 0x145471fb0
void UA2ProgressionBinderSystem::OnWorldBeginPlay(UWorld& InWorld)
{
	// 0x1411131a0 = FPaths::ProjectDir() + "Content/"; 0x141101310 = FPaths::Combine of the three parts.
	const FString QuestTablePath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("LevelDefinitions"), TEXT("Quests.quests"));
	UQuestAssets* QuestAssets = UA2DataAssetSubsystem::GetQuestAssets(this);

	FAAQuestBundle Bundle;
	Bundle.UniqueID = TEXT("CoreQuestBundle");
	{
		TArray<uint8> Bytes;
		FFileHelper::LoadFileToArray(Bytes, *QuestTablePath, 0); // 0x1410e7c10
		FMemoryReader Reader(Bytes); // ctor 0x141121be0 + vtable 0x147357ea8, SetIsLoading(true), SetIsPersistent(false)
		int32 Version = 1;
		Reader << Version; // read and ignored
		// struct vtable +0x2E8 = SerializeTaggedProperties(FStructuredArchiveFromArchive(Reader).GetSlot(), &Bundle.Table, ...)
		FAAQuestFullTable::StaticStruct()->SerializeTaggedProperties(Reader, (uint8*)&Bundle.Table, FAAQuestFullTable::StaticStruct(), nullptr);
	}

	for (FAAQuestEntry& Entry : Bundle.Table.Entries)
	{
		// shipping dereferences QuestAssets without a null check
		const TObjectPtr<UTexture2D>* Glyph = QuestAssets ? QuestAssets->TextureIcons.Find(Entry.GlyphID) : nullptr;
		if (Glyph)
		{
			Entry.Runtime_Glyph = *Glyph;
		}
		else
		{
			// log record 0x148569280, verbosity Warning
			UE_LOG(LogA2Progression, Warning, TEXT("UA2ProgressionBinderSystem::Initialize: Unable to find the glyph with the GlyphID '%s' for title %s ID %s."),
				*Entry.GlyphID.ToString(), *Entry.Title, *Entry.ID.ToString());
		}
	}

	if (UClientProgression* Client = GetWorld()->GetSubsystem<UClientProgression>())
	{
		Client->QuestAssets = QuestAssets; // +0x88
		Client->SetCoreQuestBundle(Bundle); // 0x14468de20
		Client->OnQuestProgressionUpdated.AddDynamic(this, &UA2ProgressionBinderSystem::OnQuestProgressionUpdated);
	}
	else
	{
		// log record 0x1485693D0
		UE_LOG(LogA2Progression, Error, TEXT("UA2ProgressionBinderSystem::Initialize: Unable to get client progression."));
	}

	if (UServerProgression* Server = GetWorld()->GetSubsystem<UServerProgression>())
	{
		Server->AddQuestBundle(Bundle, false); // 0x144691880 on the interface subobject
	}
	else if (InWorld.GetNetMode() != NM_Client)
	{
		// log record 0x148569488
		UE_LOG(LogA2Progression, Error, TEXT("UA2ProgressionBinderSystem::Initialize: Unable to get server progression."));
	}
}

// native thunk 0x1452f69f0
void UA2ProgressionBinderSystem::OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression)
{
	if (QuestProgression.bIsInitialized)
	{
		ApplyQuestProgression(QuestProgression);
	}
}

// 0x14545e970
void UA2ProgressionBinderSystem::ApplyQuestProgression(const FAAPlayerQuestInstance& QuestProgression)
{
	if (!QuestProgression.bIsInitialized)
	{
		// log record 0x148569CF8 through the fatal path (0x1410df4e0, no verbosity test)
		UE_LOG(LogA2Progression, Fatal, TEXT("UA2ProgressionBinderSystem::ClientWritePersistentData: Progression is not initialized yet. We are trying to write bad data... This would be disasterious and clear out all progress. We should never reach this point. Only safe thing to do is exit to avoid future resets"));
		return;
	}
	UWorld* World = GetWorld();
	if (!World || !World->GetGameInstance()) // World +0x1D8
	{
		// log record 0x148569F38
		UE_LOG(LogA2Progression, Warning, TEXT("UA2ProgressionBinderSystem::ClientWritePersistentData: Failed to write, invalid world, or game instance."));
		return;
	}
	UA2PersistenceSubsystem* Persistence = World->GetGameInstance()->GetSubsystem<UA2PersistenceSubsystem>(); // 0x145450bc0
	if (!Persistence)
	{
		// log record 0x14856A038
		UE_LOG(LogA2Progression, Warning, TEXT("UA2ProgressionBinderSystem::ClientWritePersistentData: Failed to write, unable to get persistence subsystem."));
		return;
	}

	FA2QuestProgression Progression;
	Progression.LastUpdate = QuestProgression.LastUpdate;
	Progression.SavedQuestProgressionVersion = 3;
	for (const TPair<FGuid, FA2QuestStorage>& Pair : QuestProgression.QuestProgression)
	{
		Progression.Quests.Add(Pair.Value);
	}

	FString JsonData;
	if (FJsonObjectConverter::UStructToJsonObjectString(FA2QuestProgression::StaticStruct(), &Progression, JsonData, 0, 0, 0, nullptr, true)) // 0x141fac1b0
	{
		Persistence->SaveData(0, QuestsPersistenceKey, JsonData); // 0x14543d5a0
	}
	else
	{
		// log record 0x14856A140
		UE_LOG(LogA2Progression, Warning, TEXT("UA2ProgressionBinderSystem::ClientWritePersistentData: Failed to write, unable to convert UStruct to JSON."));
	}
}

// 0x14545e8b0
void UA2ProgressionBinderSystem::ClientReadPersistentData()
{
	if (bPersistentReadPending)
	{
		return;
	}
	UGameInstance* GameInstance = GetWorld()->GetGameInstance(); // World +0x1D8
	UA2PersistenceSubsystem* Persistence = GameInstance ? GameInstance->GetSubsystem<UA2PersistenceSubsystem>() : nullptr; // 0x145450bc0
	if (!Persistence)
	{
		// log record 0x148569C00
		UE_LOG(LogA2Progression, Warning, TEXT("UA2ProgressionBinderSystem::ClientReadPersistentData: Failed to read, unable to get persistence subsystem."));
		return;
	}
	bPersistentReadPending = true;
	LoadSucceededHandle = Persistence->OnLoadSucceeded.AddUObject(this, &UA2ProgressionBinderSystem::OnClientReadPersistentDataLoaded); // 0x14544f190
	LoadFailedHandle = Persistence->OnLoadFailed.AddUObject(this, &UA2ProgressionBinderSystem::ClientPersistenceSubsystemOnLoadProgressionFailed); // 0x1453ce270
	Persistence->LoadData(0, QuestsPersistenceKey); // 0x145431940
}

// 0x14545e580
void UA2ProgressionBinderSystem::OnClientReadPersistentDataLoaded(FString UserId, FString KeyName, FString JsonData)
{
	if (KeyName != QuestsPersistenceKey) // case-insensitive, as in shipping
	{
		return;
	}
	UGameInstance* GameInstance = GetWorld()->GetGameInstance();
	UA2PersistenceSubsystem* Persistence = GameInstance ? GameInstance->GetSubsystem<UA2PersistenceSubsystem>() : nullptr;
	if (!Persistence)
	{
		// log record 0x1485695E0
		UE_LOG(LogA2Progression, Warning, TEXT("A2ProgressionBinderSystem::OnClientReadPersistentDataLoaded: Failed to load data, unable to get persistence subsystem."));
		return;
	}
	if (LoadSucceededHandle.IsValid())
	{
		Persistence->OnLoadSucceeded.Remove(LoadSucceededHandle); // 0x14104d760
	}
	if (LoadFailedHandle.IsValid())
	{
		Persistence->OnLoadFailed.Remove(LoadFailedHandle);
	}
	bPersistentReadPending = false;

	UClientProgression* Client = GetWorld()->GetSubsystem<UClientProgression>();
	if (!Client)
	{
		// log record 0x1485696F0
		UE_LOG(LogA2Progression, Warning, TEXT("A2ProgressionBinderSystem::OnClientReadPersistentDataLoaded: Failed to load data, unable to get client progression."));
		return;
	}

	FA2QuestProgression Progression;
	if (FJsonObjectConverter::JsonObjectStringToUStruct(JsonData, &Progression, 0, 0)) // 0x145450d40
	{
		if (Progression.SavedQuestProgressionVersion == 3)
		{
			Client->SetPersistedQuestProgression(Progression); // 0x144692cc0
			return;
		}
		// log record 0x1485697F8
		UE_LOG(LogA2Progression, Warning, TEXT("A2ProgressionBinderSystem::OnClientReadPersistentDataLoaded: quest progression is in a bad format, Using defaults"));
	}
	else
	{
		// log record 0x148569908
		UE_LOG(LogA2Progression, Warning, TEXT("A2ProgressionBinderSystem::OnClientReadPersistentDataLoaded: Unable to parse quest progression; setting default values."));
	}
	FA2QuestProgression Defaults;
	Defaults.SavedQuestProgressionVersion = 3;
	Client->SetPersistedQuestProgression(Defaults);
}

// 0x14545e7c0
void UA2ProgressionBinderSystem::ClientPersistenceSubsystemOnLoadProgressionFailed(uint8 Code, const FString& KeyName)
{
	if (KeyName != QuestsPersistenceKey)
	{
		return;
	}
	UGameInstance* GameInstance = GetWorld()->GetGameInstance();
	UA2PersistenceSubsystem* Persistence = GameInstance ? GameInstance->GetSubsystem<UA2PersistenceSubsystem>() : nullptr;
	if (!Persistence)
	{
		// log record 0x148569A20
		UE_LOG(LogA2Progression, Warning, TEXT("UA2ProgressionBinderSystem::ClientPersistenceSubsystemOnLoadProgressionFailed: Unable to get persistence subsystem."));
		return;
	}
	if (LoadSucceededHandle.IsValid())
	{
		Persistence->OnLoadSucceeded.Remove(LoadSucceededHandle);
	}
	if (LoadFailedHandle.IsValid())
	{
		Persistence->OnLoadFailed.Remove(LoadFailedHandle);
	}
	bPersistentReadPending = false;
	// log record 0x148569B28
	UE_LOG(LogA2Progression, Warning, TEXT("UA2ProgressionBinderSystem::ClientPersistenceSubsystemOnLoadProgressionFailed: Code %d."), (int32)Code);
}
