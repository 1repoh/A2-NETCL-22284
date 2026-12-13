// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2OutOfBoundsRecoverySpot.generated.h"

class AA2RecoveryNavNode;
class UA2RecoveryPathVisualizerComponent;
class UArrowComponent;
class UCapsuleComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2OutOfBoundsRecoverySpot : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UCapsuleComponent> TeleportDestinationComponent; // 0x0298
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UArrowComponent> TowBotDestinationComponent; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2RecoveryPathVisualizerComponent> RecoveryPathVisualizer; // 0x02A8
	UPROPERTY()
	TArray<TWeakObjectPtr<AA2RecoveryNavNode>> RecoveryNavNodes; // 0x02B8

	AA2OutOfBoundsRecoverySpot(const FObjectInitializer& ObjectInitializer); // 0x1453d4520

	virtual void BeginPlay() override; // slot 114, 0x1453dca40
	virtual void OnConstruction(const FTransform& Transform) override; // slot 190, 0x1453f03a0

private:
	// 0x1453e2350: refills RecoveryNavNodes with the nav nodes in sweep line of sight within 20000 units.
	void GatherRecoveryNavNodes();
	// 0x1453e9e00: spawns one nav node above the spot (up trace, 2000 units) and adds it to RecoveryNavNodes.
	void SpawnRecoveryNavNode();
	// shipping +0x2B0: 8 non-reflected bytes, zeroed by the ctor (0x1453d454e, qword store); none of the class's own functions
	// (BeginPlay, OnConstruction, 0x1453e2350, 0x1453e9e00) nor the dtor touch it again. Kept for the layout.
	uint64 Unknown2B0 = 0;
};
