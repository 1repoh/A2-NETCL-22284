// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "UObject/NoExportTypes.h"
#include "AAProgressionTypes.generated.h"

// Shipping log category global 0x149C08A98 ("LogA2Progression"), shared by AAProgression and A2 (AVRPawn).
AAPROGRESSION_API DECLARE_LOG_CATEGORY_EXTERN(LogA2Progression, Log, All);

class UTexture2D;

UENUM(BlueprintType)
enum class EA2QuestRepetition : uint8
{
	Once = 0,
	Daily = 1,
	Weekly = 2,
	Monthly = 3,
};

UENUM(BlueprintType)
enum class EA2QuestState : uint8
{
	Locked = 0,
	Inactive = 1,
	Active = 2,
	Completed = 3,
	Archived = 4,
};

UENUM(BlueprintType)
enum class EAANetMode : uint8
{
	Standalone = 0,
	DedicatedServer = 1,
	ListenServer = 2,
	Client = 3,
	Count = 4,
};

UENUM(BlueprintType)
enum class EQuestDelegateEndReason : uint8
{
	Canceled = 0,
	Succeeded = 1,
	Failed = 2,
};

// size 0x50
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FA2GlyphColors
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor ActiveColor = FLinearColor(ForceInit); // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor ArchivedColor = FLinearColor(ForceInit); // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor CompletedColor = FLinearColor(ForceInit); // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor InactiveColor = FLinearColor(ForceInit); // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor LockedColor = FLinearColor(ForceInit); // 0x0040
};

// size 0x20
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FA2QuestStorage
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid ID; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Progress = 0; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 CompletedVersion = 0; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FDateTime CompletedTime; // 0x0018
};

// size 0x20
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FA2QuestProgression
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	FDateTime LastUpdate; // 0x0000
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	TArray<FA2QuestStorage> Quests; // 0x0008
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	int32 SavedQuestProgressionVersion = 0; // 0x0018
};

// size 0x140
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FA2QuestRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGameplayTagContainer QuestType; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FDateTime StartDate; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FDateTime EndDate; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2QuestRepetition Repetition = static_cast<EA2QuestRepetition>(0); // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSet<FName> PrerequisiteQuests; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGameplayTagContainer PrerequisiteTags; // 0x0090
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGameplayTagContainer Rewards; // 0x00B0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TMap<FName, uint8> MasterQuestProgress; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UTexture2D> Glyph; // 0x0120
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Description; // 0x0128
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bTestQuest = false; // 0x0138
};

// size 0x18
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FAARuntimeQuestState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid ID; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Progress = 0; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2QuestState State = static_cast<EA2QuestState>(0); // 0x0011
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 CompletedVersion = 0; // 0x0014
};

// size 0x170
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FAAPlayerQuestInstance
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	TMap<FGuid, FA2QuestStorage> QuestProgression; // 0x0000

	// shipping +0x50 (non-reflected): bound by UServerProgression::InitializePlayerQuests 0x14468be60 to the lambda 0x144682f70
	// (Component->ProgressionTags.AppendTags(QuestEntries[QuestID].Rewards)); no executor found in AAProgression. Name INFERRED.
	TDelegate<void(const FGuid&)> OnGrantQuestRewards;
	// shipping +0x60 (non-reflected): executed at the end of ISharedProgression::UpdateQuestInstance 0x14468dd20; the server binds it to
	// 0x1446877a0 (rebuilds the component's replicated QuestProgression from this instance). Name INFERRED.
	TDelegate<void()> OnQuestProgressionChanged;

	UPROPERTY()
	TMap<FGuid, FAARuntimeQuestState> CalculatedState; // 0x0070
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FDateTime LastUpdate; // 0x00C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TSet<FGuid> CompletedQuests; // 0x00C8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TSet<FGuid> ActiveQuests; // 0x0118
	UPROPERTY()
	bool IsDirty = false; // 0x0168
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsInitialized = false; // 0x0169
};

// size 0x14
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FAAQuestRelationship
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid ID; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float Weight = 0.f; // 0x0010
};

// size 0x120
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FAAQuestEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid ID; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGameplayTagContainer QuestType; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 VersionNumber = 0; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FDateTime StartDate; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FDateTime EndDate; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2QuestRepetition Repetition = static_cast<EA2QuestRepetition>(0); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 ValidLengthSeconds = 0; // 0x004C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FGuid> PrerequisiteQuests; // 0x0050
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGameplayTagContainer PrerequisiteTags; // 0x0060
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGameplayTagContainer Rewards; // 0x0080
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FAAQuestRelationship> ChildQuests; // 0x00A0

	// shipping +0xB0/+0xC0/+0xD0 (non-reflected): back links rebuilt by ISharedProgression::AddQuestBundle 0x144691880. Names INFERRED.
	TArray<FGuid> ParentQuests;    // +0xB0: quests that list this one in ChildQuests (empty = root quest)
	TArray<FGuid> ParentFolders;   // +0xC0: folders that list this one in SubQuests (never reset in shipping)
	TArray<FGuid> DependentQuests; // +0xD0: quests that list this one in PrerequisiteQuests

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UTexture2D> Runtime_Glyph; // 0x00E0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float OptionalRequiredProgress = 0.f; // 0x00E8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Title; // 0x00F0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName GlyphID; // 0x0100
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Description; // 0x0108
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bTestQuest = false; // 0x0118
};

// size 0x68
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FAAQuestFolder
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid ID; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid ParentQuest; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Title; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName GlyphID; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Description; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FGuid> SubQuests; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FGuid> SubFolders; // 0x0058
};

// size 0x20
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FAAQuestFullTable
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FAAQuestEntry> Entries; // 0x0000
	UPROPERTY()
	TArray<FAAQuestFolder> Folders; // 0x0010
};

// size 0x40
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FAAQuestBundle
{
	GENERATED_BODY()

	UPROPERTY()
	FString UniqueID; // 0x0000
	UPROPERTY()
	TArray<FString> Dependencies; // 0x0010
	UPROPERTY()
	FAAQuestFullTable Table; // 0x0020
};

// size 0x38
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FQuestDelegates
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FSandboxStatsStorage_Entry
{
	GENERATED_BODY()

	UPROPERTY()
	int32 EventID = 0; // 0x0000
	UPROPERTY()
	FDateTime DateTime; // 0x0008
	UPROPERTY()
	int32 Value = 0; // 0x0010
};

// size 0x60
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FSandboxStatsStorage
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<int32, FString> EventsLookupTable; // 0x0000
	UPROPERTY()
	TArray<FSandboxStatsStorage_Entry> Entries; // 0x0050
};

// size 0x20
USTRUCT(BlueprintType)
struct AAPROGRESSION_API FStatEvent
{
	GENERATED_BODY()

	UPROPERTY()
	FDateTime Timestamp; // 0x0000
	UPROPERTY()
	FString EventID; // 0x0008
	UPROPERTY()
	int32 Number = 0; // 0x0018
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnClientQuestProgressionUpdated, const FAAPlayerQuestInstance&, QuestProgression);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnLocalQuestUpdated, const FAARuntimeQuestState&, Quest);
