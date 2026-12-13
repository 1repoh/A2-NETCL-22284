// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AA2QuestGateActor.generated.h"

class AActor;
class UBoxComponent;
class UPrimitiveComponent;

// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2QuestGateActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FA2GateBoxBeginOverlapPawn OnGateBoxBeginOverlapPawn; // 0x0298
	UPROPERTY(EditInstanceOnly, Category="A2")
	bool bFireEventOnClientNotServer = false; // 0x02A8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> GateBoxComponent; // 0x02B0

	UFUNCTION()
	void OnGateBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1452f6000

	AA2QuestGateActor(); // 0x145453860

	virtual void BeginPlay() override; // slot 114, 0x14545ae30
};
