// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "StandinActorTypes.h"
#include "UObject/NoExportTypes.h"
#include "UStandinProxyContainer.generated.h"


// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class STANDINACTOR_API UStandinProxyContainer : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<FStandinProxyEntry> Standins; // 0x0028

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
