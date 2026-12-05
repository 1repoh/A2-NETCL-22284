// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.generated.h"


// size 0x20
USTRUCT(BlueprintType)
struct NETVARS_API FBaseNetworkableNetworkedDataType
{
	GENERATED_BODY()

	UPROPERTY()
	int32 type = 0; // 0x0000
	UPROPERTY()
	int32 arrayPosition = 0; // 0x0004
	UPROPERTY()
	bool boolValue = false; // 0x0008
	UPROPERTY()
	float floatValue = 0.f; // 0x000C
	UPROPERTY()
	FString stringValue; // 0x0010
};

// size 0xC
USTRUCT(BlueprintType)
struct NETVARS_API FPropData
{
	GENERATED_BODY()

	UPROPERTY()
	float minValue = 0.f; // 0x0000
	UPROPERTY()
	float maxValue = 0.f; // 0x0004
	UPROPERTY()
	int32 maximumLength = 0; // 0x0008
};

// size 0x8
USTRUCT(BlueprintType)
struct NETVARS_API FSubPropertyPosition
{
	GENERATED_BODY()

	UPROPERTY()
	int32 arrayType = 0; // 0x0000
	UPROPERTY()
	int32 arrayIndex = 0; // 0x0004
};

// size 0x38
USTRUCT(BlueprintType)
struct NETVARS_API FPropPosition
{
	GENERATED_BODY()

	UPROPERTY()
	int32 index = 0; // 0x0000
	UPROPERTY()
	int32 keyNameIndex = 0; // 0x0008
	UPROPERTY()
	int32 parentPropertyIndex = 0; // 0x000C
	UPROPERTY()
	FPropData data; // 0x0010
	UPROPERTY()
	TArray<FSubPropertyPosition> subProperty; // 0x0020
	UPROPERTY()
	bool isDeleted = false; // 0x0030
};

