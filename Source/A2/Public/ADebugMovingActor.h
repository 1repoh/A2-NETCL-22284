// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ADebugMovingActor.generated.h"


// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ADebugMovingActor : public AActor, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	ADebugMovingActor(); // ctor 0x14535dc80
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float speed = 0.f; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxDistance = 0.f; // 0x02BC

	virtual void BeginPlay() override;                                       // slot 114, 0x145362d90
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x14536ed00
	virtual void Tick(float DeltaSeconds) override;                          // slot 158, 0x14537ac50

	// 0x1453d4d30: config.debugMovingActorSpeed listener (the first, conditional negation is overwritten by the plain store).
	void OnSpeedChanged(const float& NewSpeed);

protected:
	FVector StartLocation = FVector::ZeroVector; // shipping +0x2C0 (non-reflected; BeginPlay stores the actor location)
};
