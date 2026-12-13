// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AGolfCup.generated.h"

class AActor;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfCup : public AActor
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGolfCupDelegate, AGolfCup*, Cup, int32, Score);
	UPROPERTY(BlueprintAssignable)
	FGolfCupDelegate OnBallInCup; // 0x0298
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> NormalVisual; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> HiddenVisual; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPrimitiveComponent> GoalTriggerVolume; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> OutlineMesh; // 0x02C0

	UFUNCTION(BlueprintCallable, Category="A2")
	void BallInCup(int32 Score); // thunk 0x145322680
	UFUNCTION()
	void OnGoalBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145322c70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCupVisibility(bool Show); // thunk 0x1453238b0
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category="A2")
	void SetEnableHUDIndicator(bool Enable);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOutlineVisibility(bool Show); // thunk 0x145323b30

	// ctor 0x1453d68e0 (ictor 0x145321780 tail-jumps with only GetObj(): default ctor)
	AGolfCup();

	// vslot 114, 0x143033410 (jmp AActor::BeginPlay: Super only)
	virtual void BeginPlay() override;
	// vslot 158, 0x14303e6e0 (jmp AActor::Tick: Super only)
	virtual void Tick(float DeltaSeconds) override;
	// vslot 164, 0x1451de7b0 (jmp AActor::PostInitializeComponents: Super only)
	virtual void PostInitializeComponents() override;
};
