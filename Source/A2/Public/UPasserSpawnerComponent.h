// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UPasserSpawnerComponent.generated.h"

class AActor;
class ADiscEntity;
class APlayerRenderer;
class AVRPawn;
class ULuauVM;
class UPrimitiveComponent;

// shipping size 0x4D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPasserSpawnerComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InterpSpeed = 0.f; // 0x0478
	UPROPERTY(Instanced)
	TObjectPtr<UPrimitiveComponent> CatchCollider; // 0x0480
	UPROPERTY(Instanced)
	TObjectPtr<UPrimitiveComponent> ReachCollider; // 0x0488
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bPassCaught = false; // 0x0490
	UPROPERTY()
	TObjectPtr<ADiscEntity> GeneralDisc; // 0x0498
	UPROPERTY()
	TObjectPtr<ADiscEntity> CaughtDisc; // 0x04A0
	UPROPERTY()
	TObjectPtr<ADiscEntity> ReachDisc; // 0x04A8
	UPROPERTY()
	TObjectPtr<AVRPawn> PassingPlayer; // 0x04B0
	UPROPERTY()
	TObjectPtr<AVRPawn> GeneralPlayer; // 0x04B8
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<APlayerRenderer> PlayerRendererClass; // 0x04C0
	UPROPERTY()
	TObjectPtr<AActor> SpawnedPasser; // 0x04C8

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* LuauVM); // thunk 0x1453305e0
	UFUNCTION()
	void OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145331ab0
	UFUNCTION()
	void OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145331f70
	UFUNCTION()
	void ReachBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult); // thunk 0x1453322c0
	UFUNCTION()
	void ReachEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145332520


	UPasserSpawnerComponent();
	virtual void BeginPlay() override; // 0x145395980
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x1453c90b0

protected:
	// non-reflected flags at shipping +0x491..+0x495
	bool bDiscHeldInZone = false;  // +0x491 a held disc (or a second disc) entered the catch/reach zone
	bool bDiscBeingHeld = false;   // +0x492 last ADiscEntity::IsBeingHeld result
	bool bCatchPending = false;    // +0x493 a thrown disc entered the catch collider
	bool bReachPending = false;    // +0x494 a thrown disc entered the reach collider
	bool bReachActive = false;     // +0x495 set together with bReachPending

	AVRPawn* ResolveDiscPlayer(ADiscEntity* Disc) const; // inlined in each overlap handler
	void UpdateTickEnabled();
};
