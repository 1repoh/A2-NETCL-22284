// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "WwiseFileHandlerTypes.generated.h"


UENUM(BlueprintType)
enum class EWwiseLanguageRequirement : uint8
{
	IsDefault = 0,
	IsOptional = 1,
	SFX = 2,
};

UENUM(BlueprintType)
enum class EWwiseSoundBankType : uint8
{
	User = 0,
	Event = 30,
	Bus = 31,
};

// size 0xC
USTRUCT(BlueprintType)
struct WWISEFILEHANDLER_API FWwiseExternalSourceCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 Cookie = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0004
};

// size 0x10
USTRUCT(BlueprintType)
struct WWISEFILEHANDLER_API FWwiseLanguageCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 LanguageId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName LanguageName; // 0x0004
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	EWwiseLanguageRequirement LanguageRequirement; // 0x000C

	// TODO(reconstruct): original key semantics unknown; bytewise placeholder
	bool operator==(const FWwiseLanguageCookedData& O) const { return FMemory::Memcmp(this, &O, sizeof(FWwiseLanguageCookedData)) == 0; }
	friend uint32 GetTypeHash(const FWwiseLanguageCookedData& V) { return FCrc::MemCrc32(&V, sizeof(FWwiseLanguageCookedData)); }
};

// size 0x20
USTRUCT(BlueprintType)
struct WWISEFILEHANDLER_API FWwiseMediaCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 MediaId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName MediaPathName; // 0x0004
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 PrefetchSize = 0; // 0x000C
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 MemoryAlignment = 0; // 0x0010
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	bool bDeviceMemory = false; // 0x0014
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	bool bStreaming = false; // 0x0015
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0018
};

// size 0x1C
USTRUCT(BlueprintType)
struct WWISEFILEHANDLER_API FWwiseSoundBankCookedData
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 SoundBankId = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName SoundBankPathName; // 0x0004
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 MemoryAlignment = 0; // 0x000C
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	bool bDeviceMemory = false; // 0x0010
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	bool bContainsMedia = false; // 0x0011
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	EWwiseSoundBankType SoundBankType; // 0x0012
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FName DebugName; // 0x0014
};

