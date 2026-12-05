// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AObjectPoolingManager.generated.h"

class ADiscEntity;
class UBoxComponent;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AObjectPoolingManager : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<ADiscEntity>> ActiveTrainingBalls; // 0x0298
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> OverlapBox; // 0x02B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<ADiscEntity>> PooledTrainingBalls; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<ADiscEntity> TrainingBallClass; // 0x02C8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	int32 TrainingBallsToPool = 0; // 0x02E8

	UFUNCTION(BlueprintCallable, Category="A2")
	void PutTrainingBallBackInPool(ADiscEntity* TrainingBall); // thunk 0x145332230
	UFUNCTION(BlueprintCallable, Category="A2")
	ADiscEntity* RequestTrainingBallAtLocation(const FVector& Location, const FRotator& Rotation); // thunk 0x145332680

	AObjectPoolingManager();

	virtual void BeginPlay() override;

	// Non-reflected members (shipping offsets)
	float LastRequestTime = 1.f; // shipping +0x2A8
	FVector TrainingBallScale = FVector(1.0, 1.0, 1.0); // shipping +0x2D0 (scale of the last spawned pool ball)
};
