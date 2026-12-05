// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGolfCourse.generated.h"

class AGolfCup;
class AGolfHole;
class AGolfTee;
class AVRPawn;

// shipping size 0x308
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfCourse : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TEnumAsByte<EGolfClientMode> ClientMode; // 0x0298
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<AGolfHole>> GolfHoles; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 CurrentHoleIndex = 0; // 0x02B0
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TMap<TObjectPtr<AGolfTee>, TObjectPtr<AGolfHole>> TeeToHole; // 0x02B8

	UFUNCTION(BlueprintCallable, Category="A2")
	void ActivateNextHole(int32 LastScore); // thunk 0x1453224d0
	UFUNCTION()
	void ReceiveBallInCup(AGolfCup* Cup, int32 Score); // thunk 0x1453232d0
	UFUNCTION()
	void ReceiveHeartBallDestroyed(AVRPawn* OwningPawn); // thunk 0x1453233a0
	UFUNCTION()
	void ReceiveTeeActivated(AGolfTee* Tee); // thunk 0x145323430
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBallToTee(int32 HoleIndex); // thunk 0x1453235c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowAllCups(); // thunk 0x145323cd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowAllTees(); // thunk 0x145323cf0

	AGolfCourse();

	virtual void BeginPlay() override;
};
