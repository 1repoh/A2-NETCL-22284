// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ABallSimManager.generated.h"

class UBallSimReplayManager;
class UCurveFloat;
class UOfflineBallSimSubsystem;
class USceneComponent;

// shipping size 0x488
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ABallSimManager : public AActor, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// Non-reflected defaults (shipping offsets; meaning not yet identified). +0x298..+0x2B7 = IImGuiDebuggable base (0x20 bytes).
	int32 Unknown2B8 = 4;          // shipping +0x2B8
	uint8 Pad_02BC[0x4] = {};
	double Unknown2C0 = 0.01;      // shipping +0x2C0
	double Unknown2C8 = 0.01;      // shipping +0x2C8
	double Unknown2D0 = 0.5;       // shipping +0x2D0
	float Unknown2D8 = 0.98f;      // shipping +0x2D8
	float Unknown2DC = 0.95f;      // shipping +0x2DC
	int32 Unknown2E0 = 2;          // shipping +0x2E0
	int32 Unknown2E4 = 5;          // shipping +0x2E4
	bool bUnknown2E8 = false;      // shipping +0x2E8 (Tick: when false and a local pawn exists on a client, ...)
	uint8 Pad_02E9[0x7] = {};
	UPROPERTY()
	TObjectPtr<UOfflineBallSimSubsystem> OfflineBallSimSubsystem; // 0x02F0
	uint8 Pad_02F8[0x58] = {};
	UPROPERTY(Replicated)
	TArray<FBallSimulationOutline> SimulationsOutline; // 0x0350
	UPROPERTY(ReplicatedUsing=OnRep_Stats)
	FBallSimManagerStats Stats; // 0x0360
	uint8 Pad_036C[0xC] = {};
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> Root; // 0x0378
	UPROPERTY()
	TObjectPtr<UCurveFloat> PropHitHandSpeedRestitutionCurve; // 0x0380
	uint8 Pad_0388[0x8] = {};
	UPROPERTY()
	TObjectPtr<UBallSimReplayManager> ReplayManager; // 0x0390

	ABallSimManager();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

	// shipping static (qword_149C5CD98): first manager's PropHitHandSpeedRestitutionCurve, shared globally.
	static UCurveFloat* GPropHitHandSpeedRestitutionCurve;

	uint8 Pad_0398[0xE0] = {};
	int32 Unknown478 = 20;         // shipping +0x478
	float Unknown47C = 200.f;      // shipping +0x47C
	int32 Unknown480 = -1;         // shipping +0x480
	uint8 Pad_0484[0x4] = {};

protected:
	// shipping 0x14545bd80: bound to a looping timer in BeginPlay on listen servers. TODO(ida 0x14545bd80)
	void OnListenServerTimer();

	UFUNCTION()
	void OnRep_Stats(); // thunk 0x1452e3e80
};
