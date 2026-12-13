// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGravityBoxActor.generated.h"

class AActor;
class UBoxComponent;
class AVRPawn;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGravityBoxActor : public AActor
{
	GENERATED_BODY()

public:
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
	TObjectPtr<UBoxComponent> boxTrigger; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	FName CollisionProfileName; // 0x02B8
	UPROPERTY(EditAnywhere, Category="A2")
	float gravity = 0.f; // 0x02C0

	UFUNCTION()
	void OnOverlapBegin(AActor* overlappedActor, AActor* otherActor); // thunk 0x145326ed0
	UFUNCTION()
	void OnOverlapEnd(AActor* overlappedActor, AActor* otherActor); // thunk 0x145326fa0

	// shipping +0x2C8 (non-reflected; same layout as AGravitySphereActor, whose overlap bodies the linker folded with these).
	TArray<AVRPawn*> OverlappingPawns;

	AGravityBoxActor(); // 0x145495fb0

	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x1454cc860
	// shipping 0x14549e710: the box counterpart of AGravitySphereActor::UpdateOverlappingPawns.
	void UpdateOverlappingPawns();
};
