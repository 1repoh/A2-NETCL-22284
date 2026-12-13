// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed (mc helpers #25 / #29 / #39).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NetVarsTypes.h"
#include "ALocalNetworkedVaraibleConfig.generated.h"

class FNetVarStore;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class NETVARS_API ALocalNetworkedVaraibleConfig : public AActor
{
	GENERATED_BODY()

public:
	// ictor 0x144641ad0 passes only the object to AActor::AActor() 0x1434ee930, so the source used the default ctor.
	ALocalNetworkedVaraibleConfig();

	virtual void BeginPlay() override;                                    // slot 114, 0x1446562b0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x144662e30
	virtual void Tick(float DeltaSeconds) override;                       // slot 158, 0x14303e6e0

private:
	// +0x298 (non-reflected). The store this actor loads its config into: created by BeginPlay (Malloc 0x670 + 0x14464aa00), deleted by EndPlay
	// (0x1446507c0) without being reset. The ctor does not write it (no initializer: zeroed UObject memory), and the dtor 0x144650410 doesn't touch it.
	FNetVarStore* Store;

public:
	UPROPERTY(EditAnywhere, Category="A2")
	FString configPath; // 0x02A0
};
