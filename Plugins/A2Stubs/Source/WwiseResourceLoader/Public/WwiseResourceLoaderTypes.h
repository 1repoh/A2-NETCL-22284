// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "WwiseFileHandlerTypes.h"
#include "WwiseResourceLoaderTypes.generated.h"


UENUM(BlueprintType)
enum class EWwiseEventDestroyOptions : uint8
{
	StopEventOnDestroy = 0,
	WaitForEventEnd = 1,
};

UENUM(BlueprintType)
enum class EWwiseEventSwitchContainerLoading : uint8
{
	AlwaysLoad = 0,
	LoadOnReference = 1,
};

UENUM(BlueprintType)
enum class EWwiseGroupType : uint8
{
	Switch = 0,
	State = 1,
	Unknown = 255,
};

UENUM(BlueprintType)
enum EWwiseReloadLanguage : int
{
	Manual = 0,
	Immediate = 1,
	Safe = 2,
};

// size 0x1C
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseAcousticTextureCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	float AbsorptionLow = 0.f; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	float AbsorptionMidLow = 0.f; // 0x0004
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	float AbsorptionMidHigh = 0.f; // 0x0008
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	float AbsorptionHigh = 0.f; // 0x000C
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 ShortId = 0; // 0x0010
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0014
};

// size 0xC
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseAudioDeviceShareSetCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 ShortId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0004
};

// size 0x30
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseAuxBusCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 AuxBusId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseSoundBankCookedData> SoundBanks; // 0x0008
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseMediaCookedData> Media; // 0x0018
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0028
};

// size 0x14
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseGroupValueCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	EWwiseGroupType Type; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 GroupId = 0; // 0x0004
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 Id = 0; // 0x0008
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x000C

	// TODO(reconstruct): original key semantics unknown; bytewise placeholder
	bool operator==(const FWwiseGroupValueCookedData& O) const { return FMemory::Memcmp(this, &O, sizeof(FWwiseGroupValueCookedData)) == 0; }
	friend uint32 GetTypeHash(const FWwiseGroupValueCookedData& V) { return FCrc::MemCrc32(&V, sizeof(FWwiseGroupValueCookedData)); }
};

// size 0x80
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseSwitchContainerLeafCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TSet<FWwiseGroupValueCookedData> GroupValueSet; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseSoundBankCookedData> SoundBanks; // 0x0050
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseMediaCookedData> Media; // 0x0060
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseExternalSourceCookedData> ExternalSources; // 0x0070
};

// size 0xA8
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseEventCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 EventId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseSoundBankCookedData> SoundBanks; // 0x0008
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseMediaCookedData> Media; // 0x0018
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseExternalSourceCookedData> ExternalSources; // 0x0028
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseSwitchContainerLeafCookedData> SwitchContainerLeaves; // 0x0038
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TSet<FWwiseGroupValueCookedData> RequiredGroupValueSet; // 0x0048
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	EWwiseEventDestroyOptions DestroyOptions; // 0x0098
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x009C
};

// size 0x20
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseObjectInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	FGuid WwiseGuid; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 WwiseShortId = 0; // 0x0010
	UPROPERTY(EditAnywhere, Category="A2")
	FName WwiseName; // 0x0014
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 HardCodedSoundBankShortId = 0; // 0x001C
};

// size 0x24
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseEventInfo : public FWwiseObjectInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	EWwiseEventSwitchContainerLoading SwitchContainerLoading; // 0x0020
	UPROPERTY(EditAnywhere, Category="A2")
	EWwiseEventDestroyOptions DestroyOptions; // 0x0021
};

// size 0xC
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseGameParameterCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 ShortId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0004
};

// size 0x24
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseGroupValueInfo : public FWwiseObjectInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 GroupShortId = 0; // 0x0020
};

// size 0x50
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseInitBankCookedData : public FWwiseSoundBankCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseSoundBankCookedData> SoundBanks; // 0x0020
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseMediaCookedData> Media; // 0x0030
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseLanguageCookedData> Language; // 0x0040
};

// size 0xC
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseLanguageId
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 LanguageId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName LanguageName; // 0x0004
};

// size 0x60
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseLocalizedAuxBusCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TMap<FWwiseLanguageCookedData, FWwiseAuxBusCookedData> AuxBusLanguageMap; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0050
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 AuxBusId = 0; // 0x0058
};

// size 0x60
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseLocalizedEventCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TMap<FWwiseLanguageCookedData, FWwiseEventCookedData> EventLanguageMap; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0050
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 EventId = 0; // 0x0058
};

// size 0x30
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseShareSetCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 ShareSetId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseSoundBankCookedData> SoundBanks; // 0x0008
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<FWwiseMediaCookedData> Media; // 0x0018
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0028
};

// size 0x60
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseLocalizedShareSetCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TMap<FWwiseLanguageCookedData, FWwiseShareSetCookedData> ShareSetLanguageMap; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0050
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 ShareSetId = 0; // 0x0058
};

// size 0x60
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseLocalizedSoundBankCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TMap<FWwiseLanguageCookedData, FWwiseSoundBankCookedData> SoundBankLanguageMap; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0050
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 SoundBankId = 0; // 0x0058
};

// size 0x18
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwisePlatformId
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FGuid PlatformGuid; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName PlatformName; // 0x0010
};

// size 0x10
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseSharedGroupValueKey
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseSharedLanguageId
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	EWwiseLanguageRequirement LanguageRequirement; // 0x0010
};

// size 0x10
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseSharedPlatformId
{
	GENERATED_BODY()

};

// size 0xC
USTRUCT(BlueprintType)
struct WWISERESOURCELOADER_API FWwiseTriggerCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 TriggerId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0004
};

