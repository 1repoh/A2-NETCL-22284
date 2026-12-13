// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AA2ExclusionVolume.generated.h"

class AActor;
class APawn;
class UBoxComponent;
class UExclusionVolumeManagerComponent;
class ULevel;
class UPrimitiveComponent;
class USceneComponent;
class UWorld;

// shipping size 0x2E8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2ExclusionVolume : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TSoftObjectPtr<UWorld>> WorldAssets; // 0x0298
	UPROPERTY(EditAnywhere, Category="A2")
	bool bIsInclusionVolume = false; // 0x02A8
	UPROPERTY()
	bool bIsLevelsArrayInitialized = false; // 0x02A9
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Root; // 0x02B0
	UPROPERTY(Instanced)
	TObjectPtr<UExclusionVolumeManagerComponent> Manager; // 0x02B8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Bounds; // 0x02C0
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FName> Levels; // 0x02C8
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<ULevel>> LevelAssets; // 0x02D8

	UFUNCTION()
	TArray<AA2ExclusionVolume*> GetOverlappingExclusionVolumes(APawn* Pawn); // thunk 0x1452e3670
	UFUNCTION()
	TArray<AA2ExclusionVolume*> GetOverlappingInclusionVolumes(APawn* Pawn); // thunk 0x1452e3750
	UFUNCTION()
	TArray<AA2ExclusionVolume*> GetOverlappingVolumes(APawn* Pawn); // thunk 0x1452e3830
	UFUNCTION()
	void HandleEnteringExclusionVolume(APawn* Pawn); // thunk 0x1452e3ab0
	UFUNCTION()
	void HandleEnteringInclusionVolume(APawn* Pawn); // thunk 0x1452e3b40
	UFUNCTION()
	void HandleExitingExclusionVolume(APawn* Pawn); // thunk 0x1452e3bd0
	UFUNCTION()
	void HandleExitingInclusionVolume(APawn* Pawn); // thunk 0x1452e3c60
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1452e3f30
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1452e4190
	UFUNCTION()
	void OnWorldReady(); // thunk 0x1452e4380

	virtual void BeginPlay() override;                                       // slot 114, 0x145362660
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x14536ecc0

	// shipping 0x145375e90 (no UFUNCTION): fills LevelAssets from Levels / WorldAssets.
	void InitializeLevelsArray();

private:
	// True when another overlapping volume in Volumes (not this one) also lists Level.
	bool IsLevelInOtherVolume(const TArray<AA2ExclusionVolume*>& Volumes, ULevel* Level);

	AA2ExclusionVolume(); // 0x14535d4a0
};
