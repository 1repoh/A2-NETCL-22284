// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAMassTypes.h"
#include "Engine/DataAsset.h"
#include "UAAMassDataAsset.generated.h"

class UMassEntityConfigAsset;

// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class AAMASS_API UAAMassDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMassEntityConfigAsset> MassEntityConfig; // 0x0030
};
