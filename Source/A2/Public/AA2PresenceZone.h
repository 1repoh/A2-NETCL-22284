// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AA2PresenceZone.generated.h"

class AActor;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;

// shipping size 0x2C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2PresenceZone : public AActor
{
	GENERATED_BODY()

public:
	AA2PresenceZone(); // shipping 0x1453d46c0

	virtual void BeginPlay() override; // slot 114, 0x1453dca70

	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Root; // 0x0298
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Bounds; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	FString ZoneName; // 0x02A8
	UPROPERTY()
	float Volume = 0.f; // 0x02B8

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1452f6560
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1452f67c0
};
