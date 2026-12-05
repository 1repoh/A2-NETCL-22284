// @reconstructed
// NOTE: bin1b: added ctor, BeginPlay/Tick overrides, OverlappingPawns (+0x2C8) and the Tick helper.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGravitySphereActor.generated.h"

class AActor;
class USphereComponent;
class AVRPawn;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGravitySphereActor : public AActor
{
	GENERATED_BODY()

public:
	AGravitySphereActor(); // shipping 0x145496200

	virtual void BeginPlay() override; // slot 114, 0x1454a0ab0
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x1454cc880

	UPROPERTY(EditAnywhere, Category="A2")
	float ArenaZone = 0.f; // 0x0298
	UPROPERTY(EditAnywhere, Category="A2")
	float TransitionZone = 0.f; // 0x029C
	UPROPERTY(EditAnywhere, Category="A2")
	float ThrusterZone = 0.f; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	bool DisableReorientation = false; // 0x02A4
	UPROPERTY(EditAnywhere, Category="A2")
	bool EnableLerpReorient = false; // 0x02A5
	UPROPERTY(EditAnywhere, Category="A2")
	bool InvertGravity = false; // 0x02A6
	UPROPERTY(EditAnywhere, Category="A2")
	bool AllowThrustersInGravZones = false; // 0x02A7
	UPROPERTY(EditAnywhere, Category="A2")
	bool DisableSlidingOutsideArenaZones = false; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	bool CancelXAxis = false; // 0x02A9
	UPROPERTY(EditAnywhere, Category="A2")
	bool CancelYAxis = false; // 0x02AA
	UPROPERTY(EditAnywhere, Category="A2")
	bool CancelZAxis = false; // 0x02AB
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USphereComponent> sphereTrigger; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	FName CollisionProfileName; // 0x02B8
	UPROPERTY(EditAnywhere, Category="A2")
	float gravity = 0.f; // 0x02C0

	UFUNCTION()
	void OnOverlapBegin(AActor* overlappedActor, AActor* otherActor); // thunk 0x145326ed0
	UFUNCTION()
	void OnOverlapEnd(AActor* overlappedActor, AActor* otherActor); // thunk 0x145326fa0

private:
	void UpdateOverlappingPawns(); // shipping 0x14549ee40 (Tick body; name is a guess)

	// Non-reflected (shipping +0x2C8)
	TArray<AVRPawn*> OverlappingPawns; // not a UPROPERTY in shipping
};
