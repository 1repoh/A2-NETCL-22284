// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2KioskActor.generated.h"

class AActor;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;
class UWidgetComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2KioskActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bAffectsPawnWidgetInteraction = false; // 0x0298
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FGuid KioskGuid; // 0x029C
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02B0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> PlayerCanInteractBoxComponent; // 0x02B8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> WidgetComponent; // 0x02C0

	UFUNCTION()
	void OnPlayerCanInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1452e8eb0
	UFUNCTION()
	void OnPlayerCanInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1452e9110
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetQuestLines(const TArray<FGuid>& Guids, const FString& Header, const FString& PreviousHeader, const FString& RewardHeader);

	AA2KioskActor();

	virtual void BeginPlay() override;

	// Game-introduced virtuals (shipping vtable slots 227 / 228). Names are guesses.
	virtual void OnPlayerStoppedInteracting();
	virtual void OnPlayerStartedInteracting();
};
