// @reconstructed
// (mc helper #30) Added: ctor, BeginPlay/Tick overrides, non-reflected members +0x378..+0x398, private gravity helpers.
// (mc helper #35) Added: ApplyGravityToSpectator (0x14541a630), SetPawnGravityModifiers (0x145449600).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AOneillGravityActor.generated.h"

class AActor;
class AVRPawn;
class ASpectatorCameraManagerPawn;
class UA2GravityComponent;

// shipping size 0x3A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AOneillGravityActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EOneillVolumeType VolumeType; // 0x0298
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EOneillType OneillType; // 0x0299
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EGravityAxis GravityAxis; // 0x029A
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaxGravityDistance = 0.f; // 0x029C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float OneillWidth = 0.f; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float PadOverlap = 0.f; // 0x02A4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 NumberOfSides = 0; // 0x02A8
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	float DegreesPerSide = 0.f; // 0x02AC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float DegreesOffset = 0.f; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float TransitionDegrees = 0.f; // 0x02B4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bUseTransitionZoneAsEntranceThreshold = false; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bLockGravityToOrientation = false; // 0x02B9
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bEnableSoccerChin = false; // 0x02BA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bGravityIsAdditive = false; // 0x02BB
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TEnumAsByte<ERotationMode> RotationMode; // 0x02BC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ManualReorientationScale = 0.f; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ReorientationSpeed = 0.f; // 0x02C4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FHandReorientationParams HandReorientationParams; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ArenaZone = 0.f; // 0x02E4
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	float ArenaGravityStrength = 0.f; // 0x02E8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float TransitionZone = 0.f; // 0x02EC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float TransitionGravityStrength = 0.f; // 0x02F0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ThrusterZone = 0.f; // 0x02F4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ThrusterGravityStrength = 0.f; // 0x02F8
	UPROPERTY(EditAnywhere, Category="A2")
	float BaseGravityStrength = 0.f; // 0x02FC
	UPROPERTY(EditAnywhere, Category="A2")
	bool DisableReorientation = false; // 0x0300
	UPROPERTY(EditAnywhere, Category="A2")
	bool EnableLerpReorient = false; // 0x0301
	UPROPERTY(EditAnywhere, Category="A2")
	bool InvertGravity = false; // 0x0302
	UPROPERTY(EditAnywhere, Category="A2")
	bool DisableSlidingOutsideArenaZones = false; // 0x0303
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float StaticMeshRadius = 0.f; // 0x0304
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RotationAxis; // 0x0308
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RotationUp; // 0x0320
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RotationLeft; // 0x0338
	UPROPERTY()
	TArray<TObjectPtr<AVRPawn>> ImpactedPawns; // 0x0350
	UPROPERTY()
	TArray<TObjectPtr<UA2GravityComponent>> ImpactedPropGravComps; // 0x0368

	UFUNCTION(BlueprintCallable, Category="A2")
	void OnEnterGravityVolume(AActor* otherActor); // thunk 0x145330f90
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnExitGravityVolume(AActor* otherActor); // thunk 0x145331020
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetVisualizersVisibility(bool bVisible);
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateRotationVectors(); // thunk 0x145332820

	AOneillGravityActor(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Non-reflected members (shipping offsets; ctor 0x14540b760)
	FString GravityModifierName;     // shipping +0x378 = GetName() + "_Gravity" (UA2GravityComponent modifier owner name)
	FString OrientationModifierName; // shipping +0x388 = GetName() + "_Orientation"
	bool bLocalPawnInside = false;   // shipping +0x398 last in-volume result of the hard-coded-cylinder test (0x1454154b0)

private:
	// 0x1454154b0 (Tick): hard-coded-cylinder test for every player controller's pawn / spectator pawn, then re-applies gravity.
	void UpdateHardCodedVolume();
	// 0x1454198b0: applies this volume's gravity / orientation modifiers to a pawn.
	void ApplyGravityToPawn(AVRPawn* Pawn);
	// 0x14541a120: applies this volume's gravity modifier to a prop gravity component.
	void ApplyGravityToComponent(UA2GravityComponent* GravityComp);
	// 0x14541a630: hard-coded-cylinder gravity for a spectator pawn (called from 0x1454154b0 only).
	void ApplyGravityToSpectator(ASpectatorCameraManagerPawn* Spectator);
	// 0x145449600: sets the _Gravity / _Orientation modifiers and copies this volume's reorientation settings to the pawn.
	void SetPawnGravityModifiers(AVRPawn* Pawn, const FA2Gravity& Gravity, const FA2Gravity& Orientation);
};

