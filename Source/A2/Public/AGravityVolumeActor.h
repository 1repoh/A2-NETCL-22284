// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGravityVolumeActor.generated.h"

class AActor;
class UBoxComponent;

// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGravityVolumeActor : public AActor
{
	GENERATED_BODY()

public:
	AGravityVolumeActor(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category="A2")
	bool bIsAdditive = false; // 0x0298
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> boxTrigger; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	FName CollisionProfileName; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	float gravity = 0.f; // 0x02B0

	UFUNCTION()
	void OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x14532c350
	UFUNCTION()
	void OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x14532c8e0
};
