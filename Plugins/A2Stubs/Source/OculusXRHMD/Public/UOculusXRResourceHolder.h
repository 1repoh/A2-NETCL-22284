// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OculusXRHMDTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOculusXRResourceHolder.generated.h"

class UMaterial;

// shipping size 0x30
UCLASS(Blueprintable, BlueprintType)
class OCULUSXRHMD_API UOculusXRResourceHolder : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UMaterial> PokeAHoleMaterial; // 0x0028

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
