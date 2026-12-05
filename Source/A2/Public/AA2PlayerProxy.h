// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AA2PlayerProxy.generated.h"

class AActor;
class APlayerRenderer;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2PlayerProxy : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool bFacePlayer = false; // 0x0298
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<APlayerRenderer> PlayerRendererClass; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	float RenderDistanceSquared = 0.f; // 0x02A8
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> StartTickingBox; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> PlayerRendererParent; // 0x02B8
	UPROPERTY()
	TObjectPtr<APlayerRenderer> PlayerRenderer; // 0x02C0

	UFUNCTION()
	void TickingBoxEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1452f7260
	UFUNCTION()
	void TickingBoxOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1452f73c0


	AA2PlayerProxy(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override;           // 0x145362810
	virtual void Tick(float DeltaSeconds) override; // 0x14537a160
	virtual void SetActorHiddenInGame(bool bNewHidden) override; // 0x145378d50 (jumps to AActor::SetActorHiddenInGame)

protected:
	bool IsValidLocalPlayerBody(AActor* OtherActor, UPrimitiveComponent* OtherComp) const;
};
