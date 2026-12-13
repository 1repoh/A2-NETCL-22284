// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "SandboxEngineTypes.generated.h"

class ULuauScriptComponent;
class FNetworkedObject;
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

	// Map key of FCloudProjectVersionTable::IdentifierTable. Equality is field-wise (the three int32 have no padding, so the byte compare
	// is the same thing). NOTE: the shipping key hash for this struct was not located; a CRC of the 12 bytes is used, which only affects
	// bucket placement, not lookups.
	bool operator==(const FCloudReleaseIdentifier& O) const { return Major == O.Major && Minor == O.Minor && Patch == O.Patch; }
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

	// 0x1446A4E90: HashCombine(VersionNumber, GetTypeHash(DigestString)) (case-insensitive string hash 0x140FBCF20). Equality as the
	// FProjectSource comparer 0x1446C3EB0 uses it: VersionNumber, then DigestString case-insensitively.
	bool operator==(const FProjectVersionIdentifier& O) const { return VersionNumber == O.VersionNumber && DigestString.Equals(O.DigestString, ESearchCase::IgnoreCase); }
	friend uint32 GetTypeHash(const FProjectVersionIdentifier& V) { return HashCombine((uint32)V.VersionNumber, GetTypeHash(V.DigestString)); }

	// text form "%08d-%s" (VersionNumber, DigestString), e.g. "00000000-" in ProjectMapping.json; the JSON converter needs these
	// struct ops to import that string (it rejects strings into structs without ImportTextItem).
	// 0x14472b980 ToString
	FString ToString() const { return FString::Printf(TEXT("%08d-%s"), VersionNumber, *DigestString); }
	// 0x14471fba0 (struct ops thunk 0x1446a1a60)
	bool ExportTextItem(FString& ValueStr, const FProjectVersionIdentifier& DefaultValue, UObject* Parent, int32 PortFlags, UObject* ExportRootScope) const
	{
		ValueStr += ToString();
		return true;
	}
	// 0x1447243b0 (struct ops thunk 0x1446a1b50): the whole remaining buffer split at the first '-'; left -> _wtoi, right -> digest.
	// Shipping does not advance Buffer.
	bool ImportTextItem(const TCHAR*& Buffer, int32 PortFlags, UObject* Parent, FOutputDevice* ErrorText)
	{
		const FString Text(Buffer);
		FString Left;
		FString Right;
		Text.Split(TEXT("-"), &Left, &Right);
		VersionNumber = FCString::Atoi(*Left);
		DigestString = MoveTemp(Right);
		return true;
	}
};

template<>
struct TStructOpsTypeTraits<FProjectVersionIdentifier> : public TStructOpsTypeTraitsBase2<FProjectVersionIdentifier>
{
	enum
	{
		WithExportTextItem = true,
		WithImportTextItem = true,
	};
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
	EProjectType Type = EProjectType::Unknown; // 0x0000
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
	// shipping +0x08 (non-reflected, so the JSON round trip of SandboxMigrations.json skips it): the per-version upgrade steps of the component,
	// copied from its CDO by the migrations pass 0x14472c6f0 (TMap copy 0x1446fc140); run on object server data by the project loader
	// 0x144700210 (UGamemodesManager::ApplyMigrations). Element stride 0x60 (uint16 key, TFunction at +0x10).
	TMap<uint16, TFunction<void(FNetworkedObject*)>> Migrations;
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

// A semver-style release version (12 bytes, non-reflected). Names INFERRED.
struct FReleaseVersion
{
	int32 Major = 0; // +0x0
	int32 Minor = 0; // +0x4
	int32 Patch = 0; // +0x8

	// 0x14472b950: "%d.%d.%d"
	FString ToString() const { return FString::Printf(TEXT("%d.%d.%d"), Major, Minor, Patch); }
	// 0x14471fe30: exactly three '.'-separated parts (empty parts culled), each _wtoi'd; anything else fails.
	static TOptional<FReleaseVersion> ParseFull(const FString& Text)
	{
		TArray<FString> Parts;
		Text.ParseIntoArray(Parts, TEXT("."), true);
		if (Parts.Num() != 3)
		{
			return TOptional<FReleaseVersion>();
		}
		FReleaseVersion Out;
		Out.Major = FCString::Atoi(*Parts[0]);
		Out.Minor = FCString::Atoi(*Parts[1]);
		Out.Patch = FCString::Atoi(*Parts[2]);
		return Out;
	}
	// 0x1446f64c0 (and the inlined copy in 0x1446f1c00): "A.B.C" through ParseFull, "A.B" -> {A, B (+1 with bIncrement), 0},
	// "A" -> {A (+1 with bIncrement), 0, 0}. Every shipping caller passes bIncrement = false.
	static TOptional<FReleaseVersion> ParsePartial(const FString& Text, bool bIncrement = false)
	{
		FString First;
		FString Rest;
		if (!Text.Split(TEXT("."), &First, &Rest))
		{
			FReleaseVersion Out;
			Out.Major = FCString::Atoi(*Text) + (bIncrement ? 1 : 0);
			return Out;
		}
		FString Second;
		FString Third;
		if (Rest.Split(TEXT("."), &Second, &Third))
		{
			return ParseFull(Text);
		}
		FReleaseVersion Out;
		Out.Major = FCString::Atoi(*First);
		Out.Minor = FCString::Atoi(*Rest) + (bIncrement ? 1 : 0);
		return Out;
	}
};

// One comparator of a version interval (16 bytes): the operator, then the version. Names INFERRED.
struct FReleaseVersionComparator
{
	// 0 "^", 1 "~", 2 ">", 3 "<", 4 ">=", 5 "<=", 6 "=" (also no operator)
	int32 Op = 6;            // +0x0
	FReleaseVersion Version; // +0x4

	// 0x1446fde30
	FString ToString() const
	{
		static const TCHAR* const Ops[] = { TEXT("^"), TEXT("~"), TEXT(">"), TEXT("<"), TEXT(">="), TEXT("<="), TEXT("=") };
		return FString(Op >= 0 && Op < 7 ? Ops[Op] : TEXT("")) + Version.ToString();
	}
	// 0x1446f1c00: the operator prefix is removed in the order "=", "<=", "<", ">=", ">", "^", "~" (none = "="), the rest is a partial
	// version (without increment).
	static TOptional<FReleaseVersionComparator> Parse(const FString& Text)
	{
		FString Rest = Text;
		FReleaseVersionComparator Out;
		if (Rest.RemoveFromStart(TEXT("="))) { Out.Op = 6; }
		else if (Rest.RemoveFromStart(TEXT("<="))) { Out.Op = 5; }
		else if (Rest.RemoveFromStart(TEXT("<"))) { Out.Op = 3; }
		else if (Rest.RemoveFromStart(TEXT(">="))) { Out.Op = 4; }
		else if (Rest.RemoveFromStart(TEXT(">"))) { Out.Op = 2; }
		else if (Rest.RemoveFromStart(TEXT("^"))) { Out.Op = 0; }
		else if (Rest.RemoveFromStart(TEXT("~"))) { Out.Op = 1; }
		else { Out.Op = 6; }
		TOptional<FReleaseVersion> Version = FReleaseVersion::ParsePartial(Rest, false);
		if (!Version.IsSet())
		{
			return TOptional<FReleaseVersionComparator>();
		}
		Out.Version = Version.GetValue();
		return Out;
	}
};

// One " || " alternative of a release range (48 bytes): either space-separated comparators or a hyphen range "Min - Max".
struct FReleaseVersionInterval
{
	TArray<FReleaseVersionComparator> Comparators;     // +0x00
	TOptional<TPair<FReleaseVersion, FReleaseVersion>> Hyphen; // +0x10 Min / +0x1C Max, set flag +0x28

	// 0x1446fd810: "Min - Max", or the comparators joined by " "
	FString ToString() const
	{
		if (Hyphen.IsSet())
		{
			return Hyphen.GetValue().Key.ToString() + TEXT(" - ") + Hyphen.GetValue().Value.ToString();
		}
		TArray<FString> Parts;
		for (const FReleaseVersionComparator& Comparator : Comparators)
		{
			Parts.Add(Comparator.ToString());
		}
		return FString::Join(Parts, TEXT(" "));
	}
	// 0x1446f17f0: split at the first " - " (both sides partial versions), else at ' ' (empty parts culled) into comparators;
	// any part that fails fails the interval.
	static TOptional<FReleaseVersionInterval> Parse(const FString& Text)
	{
		FReleaseVersionInterval Out;
		FString Left;
		FString Right;
		if (Text.Split(TEXT(" - "), &Left, &Right))
		{
			TOptional<FReleaseVersion> Min = FReleaseVersion::ParsePartial(Left, false);
			TOptional<FReleaseVersion> Max = FReleaseVersion::ParsePartial(Right, false);
			if (!Min.IsSet() || !Max.IsSet())
			{
				return TOptional<FReleaseVersionInterval>();
			}
			Out.Hyphen = TPair<FReleaseVersion, FReleaseVersion>(Min.GetValue(), Max.GetValue());
			return Out;
		}
		TArray<FString> Parts;
		Text.ParseIntoArray(Parts, TEXT(" "), true);
		for (const FString& Part : Parts)
		{
			TOptional<FReleaseVersionComparator> Comparator = FReleaseVersionComparator::Parse(Part);
			if (!Comparator.IsSet())
			{
				return TOptional<FReleaseVersionInterval>();
			}
			Out.Comparators.Add(Comparator.GetValue());
		}
		return Out;
	}
};

// size 0x28. Shipping reflects no properties (the members below are native; the cloud project-source text form carries it).
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FReleaseVersionRange
{
	GENERATED_BODY()

	TArray<FReleaseVersionInterval> Intervals; // +0x00 alternatives (" || ")
	TOptional<FString> ChannelName;            // +0x10 (set flag +0x20) a named range instead of intervals

	// 0x1446fdc90: the channel name, or the intervals joined by " || "
	FString ToString() const
	{
		if (ChannelName.IsSet())
		{
			return ChannelName.GetValue();
		}
		TArray<FString> Parts;
		for (const FReleaseVersionInterval& Interval : Intervals)
		{
			Parts.Add(Interval.ToString());
		}
		return FString::Join(Parts, TEXT(" || "));
	}
	// inlined in USandboxCompiledProjectData::ParseProjectSource 0x1446d5690: a leading letter makes the whole string a channel name,
	// otherwise each " || " part is an interval (0x1446f17f0); a failing part leaves the range unset.
	static TOptional<FReleaseVersionRange> Parse(const FString& Text)
	{
		FReleaseVersionRange Out;
		if (Text.Len() > 0 && FChar::IsAlpha(Text[0]))
		{
			Out.ChannelName = Text;
			return Out;
		}
		TArray<FString> Parts;
		Text.ParseIntoArray(Parts, TEXT(" || "), true);
		for (const FString& Part : Parts)
		{
			TOptional<FReleaseVersionInterval> Interval = FReleaseVersionInterval::Parse(Part);
			if (!Interval.IsSet())
			{
				return TOptional<FReleaseVersionRange>();
			}
			Out.Intervals.Add(Interval.GetValue());
		}
		return Out;
	}

	// text struct ops (as FProjectVersionIdentifier): the reflected struct has no properties, so the range travels as its text form.
	bool ExportTextItem(FString& ValueStr, const FReleaseVersionRange& DefaultValue, UObject* Parent, int32 PortFlags, UObject* ExportRootScope) const
	{
		ValueStr += ToString();
		return true;
	}
	bool ImportTextItem(const TCHAR*& Buffer, int32 PortFlags, UObject* Parent, FOutputDevice* ErrorText)
	{
		TOptional<FReleaseVersionRange> Parsed = Parse(FString(Buffer));
		if (!Parsed.IsSet())
		{
			return false;
		}
		*this = MoveTemp(Parsed.GetValue());
		return true;
	}
};

template<>
struct TStructOpsTypeTraits<FReleaseVersionRange> : public TStructOpsTypeTraitsBase2<FReleaseVersionRange>
{
	enum
	{
		WithExportTextItem = true,
		WithImportTextItem = true,
	};
};

// size 0x70
USTRUCT(BlueprintType)
struct SANDBOXENGINE_API FProjectSource
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 ProjectLinkVersion = 1; // 0x0000 (every inlined default ctor copies the 0x1495801b8 byte = 1)
	UPROPERTY()
	FGuid ProjectID; // 0x0004
	UPROPERTY()
	EProjectSource DataSource = EProjectSource::BakedFile; // 0x0014
	UPROPERTY()
	EProjectType Type = EProjectType::Unknown; // 0x0018
	UPROPERTY()
	FProjectVersionIdentifier VersionIdentifier; // 0x0020
	UPROPERTY()
	FDateTime SaveTime; // 0x0038
	UPROPERTY()
	TOptional<FReleaseVersionRange> VersionRange; // 0x0040

	// 0x1446C3EB0: ProjectID, Type, DataSource and ProjectLinkVersion equal, then by DataSource: BakedFile / LiveFile compare SaveTime, Cloud
	// compares VersionIdentifier (VersionNumber + case-insensitive DigestString); any other source is unequal. VersionRange is ignored.
	bool operator==(const FProjectSource& O) const
	{
		if (ProjectID != O.ProjectID || Type != O.Type || DataSource != O.DataSource || ProjectLinkVersion != O.ProjectLinkVersion)
		{
			return false;
		}
		switch (DataSource)
		{
		case EProjectSource::BakedFile:
		case EProjectSource::LiveFile:
			return SaveTime == O.SaveTime;
		case EProjectSource::Cloud:
			return VersionIdentifier == O.VersionIdentifier;
		default:
			return false;
		}
	}
	// 0x1446A4CF0: HashCombine(HashCombine(HashCombine(ProjectLinkVersion, GetTypeHash(ProjectID)), DataSource), hash of VersionIdentifier).
	friend uint32 GetTypeHash(const FProjectSource& V)
	{
		uint32 Hash = HashCombine((uint32)V.ProjectLinkVersion, GetTypeHash(V.ProjectID));
		Hash = HashCombine(Hash, (uint32)V.DataSource);
		return HashCombine(Hash, GetTypeHash(V.VersionIdentifier));
	}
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

