// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "WwiseObjectUtilsTypes.generated.h"


// size 0x8
USTRUCT(BlueprintType)
struct WWISEOBJECTUTILS_API FAkUInt64Wrapper
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint64 UInt64Value = 0; // 0x0000
};

// size 0x8
USTRUCT(BlueprintType)
struct WWISEOBJECTUTILS_API FAkOutputDeviceID : public FAkUInt64Wrapper
{
	GENERATED_BODY()

};

// size 0x4
USTRUCT(BlueprintType)
struct WWISEOBJECTUTILS_API FAkUInt32Wrapper
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 UInt32Value = 0; // 0x0000
};

// size 0x4
USTRUCT(BlueprintType)
struct WWISEOBJECTUTILS_API FAkUniqueID : public FAkUInt32Wrapper
{
	GENERATED_BODY()

};

