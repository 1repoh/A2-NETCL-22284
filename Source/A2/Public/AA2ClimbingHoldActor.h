// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UA2CosmeticInterface.h"
#include "UObject/NoExportTypes.h"
#include "AA2ClimbingHoldActor.generated.h"

class UA2CosmeticLoadout;
class UStaticMeshComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2ClimbingHoldActor : public AActor, public IA2CosmeticInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UA2CosmeticLoadout> CosmeticLoadout; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x02A8

	UFUNCTION(BlueprintPure, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout(); // thunk 0x1452dec70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetBatchedClimbingHoldColor(const FLinearColor& Color); // thunk 0x1452df3b0

	AA2ClimbingHoldActor();
};
