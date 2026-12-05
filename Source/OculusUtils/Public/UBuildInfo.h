// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OculusUtilsTypes.h"
#include "UObject/NoExportTypes.h"
#include "UBuildInfo.generated.h"


// shipping size 0x48
UCLASS(Blueprintable, BlueprintType, Config=Game)
class OCULUSUTILS_API UBuildInfo : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Config)
	FString PackageChangelist; // 0x0028
	UPROPERTY(Config)
	FString PackageDateAndTime; // 0x0038
};
