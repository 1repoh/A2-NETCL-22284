// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ABallSimManager.generated.h"

class UBallSimReplayManager;
class ADiscEntity;
class AVRPawn;
class UPrimitiveComponent;
class UPropMovementComponent;

/** shipping byte 0x149c5c888: set while a recording ball sim ticks a prop's movement (SimulateFrame). */
extern A2_API bool GBallSimRecording;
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
	bool bOwnerAssigned = false;   // shipping +0x2E8 (Tick: set once a client has made the local pawn this actor's owner)
	uint8 Pad_02E9[0x7] = {};
	UPROPERTY()
	TObjectPtr<UOfflineBallSimSubsystem> OfflineBallSimSubsystem; // 0x02F0
	int32 Unknown2F8 = -1;         // shipping +0x2F8
	uint8 Pad_02FC[0x4] = {};
	/** shipping +0x300: running simulations keyed by SimIndex (248-byte pairs; the offline sim uses UOfflineBallSimSubsystem::OfflineSimIndex). */
	TMap<int32, FBallSimulation> Simulations;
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

	uint8 Pad_0398[0x28] = {};     // shipping +0x398..+0x3BF (zeroed by the ctor, not identified)
	/** shipping +0x3C0: recorded replay frames the verification sim (SimIndex 999) is checked against (104-byte pairs). */
	TMap<int32, FBallSimReplayFrame> VerificationFrames;
	bool bVerifyingReplay = false; // shipping +0x410 (PostSimulationTick steps sim 999 while set; cleared on a mismatch)
	bool bVerificationDiffLogged = false; // shipping +0x411
	bool bSendSimResults = false;  // shipping +0x412 (Tick: when set, each sim's last state is sent to its players, 0x14534a7f0)
	uint8 Pad_0413[0x5] = {};
	// shipping +0x418..+0x470: pointers into the A2 config block (ctor 0x145454120)
	const bool* CfgRollbackClientVerification = nullptr;          // +0x418
	const bool* CfgRollbackClientRecord = nullptr;                // +0x420
	const bool* CfgDoRollbackCombineVel = nullptr;                // +0x428
	const bool* CfgDoRollbackAlwaysPushback = nullptr;            // +0x430
	const float* CfgRollbackAlwaysPushbackPct = nullptr;          // +0x438
	const bool* CfgEnableBallControlHandling = nullptr;           // +0x440
	const bool* CfgEnableBallPaddleHandling = nullptr;            // +0x448
	const bool* CfgDoRollbackPlayerPushback = nullptr;            // +0x450
	const float* CfgRollbackPlayerPushbackPct = nullptr;          // +0x458
	const float* CfgRollbackPushbackBallSlowdown = nullptr;       // +0x460
	const float* CfgRollbackPushbackClamp = nullptr;              // +0x468
	const float* CfgRollbackPushbackDisableContactTime = nullptr; // +0x470
	int32 Unknown478 = 20;         // shipping +0x478
	float Unknown47C = 200.f;      // shipping +0x47C
	int32 LocalSimIndex = -1;      // shipping +0x480 (SimIndex of the client sim the local player is in, -1 when none)
	uint8 Pad_0484[0x4] = {};

	/** shipping 0x1454689b0: the simulation for SimIndex, or null. */
	FBallSimulation* FindSimulation(int32 SimIndex);
	/** shipping 0x14545ccb0: creates (or rebuilds) simulation SimIndex for the given players and ball. */
	void CreateOrUpdateSimulation(int32 SimIndex, int32 Version, const TArray<uint8>& InPlayerIndexes, ATicketManager* TicketMan, UPrimitiveComponent* Ball, uint8 LocalPlayerIndex);
	/** shipping 0x1454619f0: gives the sim's balls back to normal physics and removes the simulation. */
	void RemoveSimulation(int32 SimIndex);
	/** shipping 0x145459e90: shifts the sim clock by OffsetDelta seconds, re-deriving the frame when the shift exceeds half a second. */
	void OffsetSimulationTime(int32 SimIndex, double OffsetDelta);

	/** shipping 0x1454599b0: queues a player's (quantized) input, sorted by frame; inputs more than 100 frames off are dropped.
	 *  bOutAlreadyHadInput is set when a real (not missed) input for that frame was already queued. */
	bool AddPlayerInput(int32 SimIndex, uint8 PlayerIndex, FBallSimPlayerInputs Input, bool bOverwrite, bool& bOutAlreadyHadInput);
	/** shipping 0x145477a90: keeps State as the sim's pending server state unless a newer one is already pending. */
	void SetPendingServerState(int32 SimIndex, const FBallSimState& State);
	/** shipping 0x145465650 */
	int32 GetSimulationFrame(int32 SimIndex) const;

	/** shipping 0x1452f5600: smallest-three quaternion packing (2-bit index, three 10-bit components in +-0.707). */
	static uint32 CompressQuat(const FQuat& Quat);
	/** shipping 0x145472f50: rounds each component to a multiple of 1 / 2^Bits. */
	static void QuantizeBallSimVectorBits(FVector& Vector, int32 Bits);

protected:
	/** shipping 0x145464630: one sub-step: locally controlled players generate input (AVRPawn 0x1454e8da0), then the frame is simulated. */
	void StepSimulation(int32 SimIndex, bool bLastSubStep);
	/** shipping 0x14547f7a0: advances simulation SimIndex by one frame (bNoAdvance re-simulates the current frame without new inputs or a
	 *  recorded state; bReplaying skips the renderer easing). */
	void SimulateFrame(int32 SimIndex, FBallSimulation& Sim, double DeltaTime, bool bReplaying, bool bNoAdvance);
	/** shipping 0x145475160 (see ABallSimManagerSimulate.cpp). */
	void SolveContact(FBallSimContactState& Contact, FBallSimOfflineContactState& Offline, const FBallSimContactState& PreviousContact,
		const FVector& PlayerVelocity, float DeltaTime, UPropMovementComponent* Prop, UPrimitiveComponent* Ball, ADiscEntity* Disc, double SimTime,
		FVector& OutPlayerPush, FVector& OutPlayerPushback, FVector& OutRelativeVelocity, FVector& OutBallVelocity, bool bCombineVelocity, bool bPushback,
		float PushbackPercentage, bool bControlHandling, bool bPaddleHandling);
	/** shipping 0x145466880: the player's input for Frame, or an extrapolation of the newest one (bOutMissing). */
	FBallSimPlayerInputs GetInputForFrame(int32 SimIndex, uint8 PlayerIndex, int32 Frame, bool& bOutMissing);
	/** shipping 0x145459830: ball-hit pushback on a pawn (speed capped at max(current speed, MaxSpeed)). */
	void ApplyBallPushback(AVRPawn* Pawn, const FVector& Impulse, float MaxSpeed);
	/** shipping 0x14548fc40 (ABallSimManagerSimulate.cpp). */
	bool ApplyServerState(int32 SimIndex, const FBallSimState& ServerState);
	/** shipping 0x145468a50 */
	FBallSimState GetStateForFrame(int32 SimIndex, int32 Frame);
	/** shipping 0x14547f050 */
	bool RestoreState(int32 SimIndex, int32 Frame, const FBallSimState& State, bool bTruncate);
	/** shipping 0x14547f4d0 */
	void RewindAndResimulate(int32 SimIndex, int32 Frame, const FBallSimState& State);
	/** shipping 0x145489c20: per-tick work after all sims have stepped. */
	void PostSimulationTick(float DeltaSeconds);

	// shipping 0x14545bd80: bound to a looping timer in BeginPlay on listen servers. (ABallSimManagerSimulate.cpp)
	void OnListenServerTimer();
	/** shipping 0x14545e3b0 */
	bool IsServerSimulationValid(const ATicketManager* TicketMan, const TArray<UPrimitiveComponent*>& Balls) const;

	UFUNCTION()
	void OnRep_Stats(); // thunk 0x1452e3e80
};
