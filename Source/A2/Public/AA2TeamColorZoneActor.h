// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "AA2TeamColorZoneActor.generated.h"

class AActor;
class AVRPawn;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2TeamColorZoneActor : public AActor
{
	GENERATED_BODY()

public:
	AA2TeamColorZoneActor(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RootScene; // 0x0298
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> RootMesh; // 0x02A0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Team1Button; // 0x02A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Team2Button; // 0x02B0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Team3Button; // 0x02B8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Team4Button; // 0x02C0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> TeamBounds; // 0x02C8
	UPROPERTY()
	float LastTimeUsed = 0.f; // 0x02D0
	UPROPERTY()
	float CooldownBetweenUses = 0.f; // 0x02D4
	UPROPERTY()
	bool bPawnHadColorsSet = false; // 0x02D8
	UPROPERTY()
	FColor Team1Color; // 0x02DC
	UPROPERTY()
	FColor Team2Color; // 0x02E0
	UPROPERTY()
	FColor Team3Color; // 0x02E4
	UPROPERTY()
	FColor Team4Color; // 0x02E8

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void EmitLockSoundAtLocation(const FVector& Location);
	UFUNCTION()
	void PawnLeftTeamBounds(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1453043c0
	UFUNCTION()
	void SetPlayerColor(AVRPawn* Pawn, const FTeamColor& TeamColor, const int8 TeamIndex); // thunk 0x1453047e0
	UFUNCTION()
	void Team1ButtonHitOnClient(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145304d30
	UFUNCTION()
	void Team2ButtonHitOnClient(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145304f90
	UFUNCTION()
	void Team3ButtonHitOnClient(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453051f0
	UFUNCTION()
	void Team4ButtonHitOnClient(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145305450
};
