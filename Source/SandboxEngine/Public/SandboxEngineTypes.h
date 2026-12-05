// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "SandboxEngineTypes.generated.h"

class ULuauScriptComponent;
class UObject;

UENUM()
enum class EPerforceStatus : int32
{
	Unknown = 0,
	NotCheckedOut = 1,
	Edited = 2,
	Added = 3,
	Deleted = 4,
};

UENUM()
enum class EProjectSource : int32
{
	BakedFile = 0,
	LiveFile = 1,
	Cloud = 2,
};

UENUM()
enum class EProjectType : int32
{
	Unknown = 0,
	Gamemode = 1,
	Quests = 2,
	Plugin = 3,
};

UENUM(BlueprintType)
enum class ESandboxEngineNetMode : uint8
{
	Standalone = 0,
	DedicatedServer = 1,
	ListenServer = 2,
	Client = 3,
	Count = 4,
};

// size 0x18
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FBindableEventDef
{
	GENERATED_BODY()

	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> scriptComp; // 0x0000
};

// size 0x30
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FBoundEvent
{
	GENERATED_BODY()

};

// size 0xC
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FCloudReleaseIdentifier
{
	GENERATED_BODY()

	UPROPERTY()
	int32 Major = 0; // 0x0000
	UPROPERTY()
	int32 Minor = 0; // 0x0004
	UPROPERTY()
	int32 Patch = 0; // 0x0008

	// TODO(reconstruct): original key semantics unknown; bytewise placeholder
	bool operator==(const FCloudReleaseIdentifier& O) const { return FMemory::Memcmp(this, &O, sizeof(FCloudReleaseIdentifier)) == 0; }
	friend uint32 GetTypeHash(const FCloudReleaseIdentifier& V) { return FCrc::MemCrc32(&V, sizeof(FCloudReleaseIdentifier)); }
};

// size 0x18
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FProjectVersionIdentifier
{
	GENERATED_BODY()

	UPROPERTY()
	int32 VersionNumber = 0; // 0x0000
	UPROPERTY()
	FString DigestString; // 0x0008

	// TODO(reconstruct): original key semantics unknown; bytewise placeholder
	bool operator==(const FProjectVersionIdentifier& O) const { return FMemory::Memcmp(this, &O, sizeof(FProjectVersionIdentifier)) == 0; }
	friend uint32 GetTypeHash(const FProjectVersionIdentifier& V) { return FCrc::MemCrc32(&V, sizeof(FProjectVersionIdentifier)); }
};

// size 0x50
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FCloudProjectVersion
{
	GENERATED_BODY()

	UPROPERTY()
	FProjectVersionIdentifier Version; // 0x0000
	UPROPERTY()
	FCloudReleaseIdentifier ReleaseIdentifier; // 0x0018
	UPROPERTY()
	FDateTime FileTimestamp; // 0x0028
	UPROPERTY()
	FString Description; // 0x0030
	UPROPERTY()
	TArray<FString> Tags; // 0x0040
};

// size 0x130
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FCloudProjectInfo
{
	GENERATED_BODY()

	UPROPERTY()
	EProjectType Type; // 0x0000
	UPROPERTY()
	FProjectVersionIdentifier LatestVersion; // 0x0008
	UPROPERTY()
	TMap<FProjectVersionIdentifier, FCloudProjectVersion> VersionsTable; // 0x0020
	UPROPERTY()
	TArray<FProjectVersionIdentifier> VersionsList; // 0x0070
	UPROPERTY()
	TMap<FCloudReleaseIdentifier, FProjectVersionIdentifier> IdentifierTable; // 0x0080
	UPROPERTY()
	TArray<FCloudReleaseIdentifier> Releases; // 0x00D0
	UPROPERTY()
	TMap<FString, FProjectVersionIdentifier> VersionTags; // 0x00E0
};

// size 0x30
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FCodeSenseLuaDefinition
{
	GENERATED_BODY()

};

// size 0xA0
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FCodeSenseLuaFunctionDefinition : public FCodeSenseLuaDefinition
{
	GENERATED_BODY()

};

// size 0x80
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FCodeSenseLuaTypeDefinition : public FCodeSenseLuaDefinition
{
	GENERATED_BODY()

};

// size 0x40
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FCodeSenseLuaVaraibleDefinition : public FCodeSenseLuaDefinition
{
	GENERATED_BODY()

};

// size 0x28
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FComponentMethod
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UObject> Object; // 0x0000
};

// size 0x38
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FGamemodeInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString slotID; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString slotIDPrefix; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString VisibleName; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	uint8 maxPlayers = 0; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	uint8 currentPlayers = 0; // 0x0031
};

// size 0x80
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FGamemodeSubGamemodeProjectSettings
{
	GENERATED_BODY()

	UPROPERTY()
	int32 SourceID = 0; // 0x0000
	UPROPERTY()
	bool UseLiveLoadedSlot = false; // 0x0004
	UPROPERTY()
	FString TargetModuleSlot; // 0x0008
	UPROPERTY()
	FTransform LiveLoadedRelativeSlotTransform; // 0x0020
};

// size 0x4
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FQuestSubProjectSettings
{
	GENERATED_BODY()

	UPROPERTY()
	int32 SourceID = 0; // 0x0000
};

// size 0x20
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FGamemodeSubProjectSettings
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FGamemodeSubGamemodeProjectSettings> SubModuleProjects; // 0x0000
	UPROPERTY()
	TArray<FQuestSubProjectSettings> SubQuestProjects; // 0x0010
};

// size 0x58
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FLuaBlueprintMigrationState
{
	GENERATED_BODY()

	UPROPERTY()
	uint16 LatestVersion = 0; // 0x0000
};

// size 0x58
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FMigrationChanges
{
	GENERATED_BODY()

	UPROPERTY()
	uint32 Version = 0; // 0x0000
	UPROPERTY()
	TMap<FName, uint16> BlueprintNewVersions; // 0x0008
};

// size 0x50
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FMigrationFullState
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<FName, FLuaBlueprintMigrationState> LuaBlueprintMigrationStates; // 0x0000
};

// size 0x68
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FMigrationHistoryFullState
{
	GENERATED_BODY()

	UPROPERTY()
	FMigrationFullState LatestState; // 0x0000
	UPROPERTY()
	uint32 CurrentMigrationVersion = 0; // 0x0050
	UPROPERTY()
	TArray<FMigrationChanges> MigrationChanges; // 0x0058
};

// size 0x2C
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FPrefabLODOverrideSettings
{
	GENERATED_BODY()

};

// size 0x1C
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FPrefabLODSettings
{
	GENERATED_BODY()

	UPROPERTY()
	bool VisibleNever = false; // 0x0000
	UPROPERTY()
	bool VisibleAlways = false; // 0x0001
	UPROPERTY(EditAnywhere, Category="A2")
	float MaxDrawDistance = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, Category="A2")
	float MinDrawDistance = 0.f; // 0x0008
	UPROPERTY()
	bool VisibleWhenPlaying = false; // 0x000C
	UPROPERTY()
	float ShowDistanceToGamemode = 0.f; // 0x0010
	UPROPERTY()
	float HideDistanceToGamemode = 0.f; // 0x0014
	UPROPERTY()
	bool ShowImportanceVolume = false; // 0x0018
	UPROPERTY()
	bool HideOutsideImportanceVolume = false; // 0x0019
};

// size 0x10
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FProgressionQuestReference
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid Guid; // 0x0000
};

// size 0x28
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FReleaseVersionRange
{
	GENERATED_BODY()

};

// size 0x70
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FProjectSource
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 ProjectLinkVersion = 0; // 0x0000
	UPROPERTY()
	FGuid ProjectID; // 0x0004
	UPROPERTY()
	EProjectSource DataSource; // 0x0014
	UPROPERTY()
	EProjectType Type; // 0x0018
	UPROPERTY()
	FProjectVersionIdentifier VersionIdentifier; // 0x0020
	UPROPERTY()
	FDateTime SaveTime; // 0x0038
	UPROPERTY()
	TOptional<FReleaseVersionRange> VersionRange; // 0x0040

	// TODO(reconstruct): original key semantics unknown; bytewise placeholder
	bool operator==(const FProjectSource& O) const { return FMemory::Memcmp(this, &O, sizeof(FProjectSource)) == 0; }
	friend uint32 GetTypeHash(const FProjectSource& V) { return FCrc::MemCrc32(&V, sizeof(FProjectSource)); }
};

// size 0x40
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FProjectSettingsInstance
{
	GENERATED_BODY()

	UPROPERTY()
	FString DisplayName; // 0x0000
	UPROPERTY()
	FString Description; // 0x0010
	UPROPERTY()
	FString IconName; // 0x0020
	UPROPERTY()
	TArray<FProjectSource> SubProjects; // 0x0030
};

// size 0x58
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FProjectDataInstance
{
	GENERATED_BODY()

	UPROPERTY()
	FProjectSettingsInstance Settings; // 0x0000
	UPROPERTY()
	FDateTime SaveTime; // 0x0040
	UPROPERTY()
	FGuid ProjectID; // 0x0048
};

// size 0x190
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FProjectMapping
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<FGuid, EProjectType> RegisteredProjects; // 0x0000
	UPROPERTY()
	TMap<FName, FGuid> LocationsToProject; // 0x0050
	UPROPERTY()
	TMap<FGuid, FString> InverseLocationsToProjects; // 0x00A0
	UPROPERTY()
	TMap<FGuid, FProjectDataInstance> Cached_ProjectSettings; // 0x00F0
	UPROPERTY()
	TMap<FGuid, FProjectVersionIdentifier> LastFetchedCloudVersion; // 0x0140
};

// size 0x70
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FSandboxProjectCloudIdentifier
{
	GENERATED_BODY()

};

// size 0x1C
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FTeamColor
{
	GENERATED_BODY()

	// Member defaults (bin1 #13): the 5-arg ctor 0x14469a890 is FTeamColor's own code and applies them before its body
	// (dword 0xFF61697F, dword 0xFF050506, 0, FName("NoPreference") via FName::FName_Ansi/FNAME_Add, NAME_None).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FColor Primary = FColor(0xFF61697F); // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FColor Secondary = FColor(0xFF050506); // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamLogoIndex = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FName TeamName = FName("NoPreference"); // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FName TeamRowId; // 0x0014

	// Default ctor: TCppStructOps<FTeamColor>::Construct 0x14469a120 (StructOps vtable 0x148035888 slot 2, created by 0x14469a0e0)
	// calls the 5-arg ctor with exactly these arguments, so the default ctor delegates to it.
	FTeamColor()
		: FTeamColor(FColor(0xFF61697F), FColor(0xFF050506), 0, FName("NoPreference"), NAME_None)
	{
	}

	// 0x14469a890 (out of line in shipping; SANDBOXENGINE_API exports this inline definition). The member defaults above are
	// stored first, then the body assigns the arguments (no mem-initializer list).
	FTeamColor(FColor InPrimary, FColor InSecondary, int32 InTeamLogoIndex, FName InTeamName, FName InTeamRowId)
	{
		Primary = InPrimary;
		Secondary = InSecondary;
		TeamLogoIndex = InTeamLogoIndex;
		TeamName = InTeamName;
		TeamRowId = InTeamRowId;
	}
};

// size 0x8
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FVariableHelper
{
	GENERATED_BODY()

};

