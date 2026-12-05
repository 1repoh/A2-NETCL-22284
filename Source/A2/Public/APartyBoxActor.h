// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "APartyBoxActor.generated.h"

class AActor;
class AVRPawn;
class UAxTextRenderComponent;
class UBoxComponent;
class UMaterialInstance;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x308
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API APartyBoxActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> MyRootComponent; // 0x0298
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> BoxTrigger; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Button; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> BoxOutline; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> PlayerList; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstance> ButtonNormalMaterial; // 0x02D8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstance> ButtonPressedMaterial; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstance> OutlineNormalMaterial; // 0x02E8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstance> OutlineActiveMaterial; // 0x02F0
	UPROPERTY(ReplicatedUsing=OnRep_PlayerList)
	TArray<TObjectPtr<AVRPawn>> ImpactedPawns; // 0x02F8

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	APartyBoxActor(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override;

	// Non-reflected (shipping offsets)
	bool bLocalButtonPressed = false; // shipping +0x2C0
	double LastButtonReleaseTime = 0.0; // shipping +0x2C8
	double ButtonCooldown = 1.0; // shipping +0x2D0

	UFUNCTION()
	void OnLocalButtonBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453312d0
	UFUNCTION()
	void OnLocalButtonEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145331530
	UFUNCTION()
	void OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x145331760
	UFUNCTION()
	void OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x145331900
	UFUNCTION()
	void OnRep_PlayerList(); // thunk 0x1453319d0
};
