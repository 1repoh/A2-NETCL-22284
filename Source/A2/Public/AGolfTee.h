// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGolfTee.generated.h"

class ADiscEntity;
class UPhysicalComponent;
class USceneComponent;

// shipping size 0x2E8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfTee : public AActor
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSetArrowVisibleDelegate, bool, Enabled);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGolfTeeDelegate, AGolfTee*, Tee);
	UPROPERTY(BlueprintAssignable)
	FGolfTeeDelegate OnTeeActivated; // 0x0298
	UPROPERTY(BlueprintAssignable)
	FGolfTeeDelegate OnTeeDeactivated; // 0x02A8
	UPROPERTY(BlueprintAssignable)
	FOnSetArrowVisibleDelegate OnSetArrowVisible; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> BallSpawnPoint; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSubclassOf<ADiscEntity> BallType; // 0x02D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<ADiscEntity> Ball; // 0x02D8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UPhysicalComponent> physicalComponent; // 0x02E0

	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_OnBallSpawned(ADiscEntity* NewBall); // thunk 0x1439495c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void DeactivateBall(); // thunk 0x145326780
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBallToTee(); // thunk 0x145327a10
	UFUNCTION()
	void SetEnableArrowIndicator(bool Active); // thunk 0x145327be0

	AGolfTee();
};
