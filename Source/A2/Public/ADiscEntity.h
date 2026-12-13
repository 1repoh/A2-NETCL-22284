// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UA2CosmeticInterface.h"
#include "UA2LODChild.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "NetVarRef.h"
#include "ADiscEntity.generated.h"

class AActor;
class AModuleSlot;
class AVRPawn;
class UA2CosmeticLoadout;
class UA2GravityComponent;
class UA2LODComponent;
class UA2PhysicsSync;
class UA2SoundComponent;
class UAkAudioEvent;
class UBallSpawnerComponent;
class UGrabComponent;
class UGrabbableComponent;
class UMaterial;
class UMaterialInstanceDynamic;
class UMaterialParameterCollection;
class UPropMovementComponent;
class USphereComponent;
class UStaticMeshComponent;

// shipping size 0x5B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ADiscEntity : public AActor, public IImGuiDebuggable, public IA2LODChild, public IA2CosmeticInterface
{
	GENERATED_BODY()
	friend class ABallSimManager; // ball sim frame step (ABallSimManagerSimulate.cpp) reads and writes the movement / ownership state

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPlayerHitDelegate, ADiscEntity*, Disc, const FReplicatedPhysicsObjectData&, Data);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBallGoToSleep);
	UPROPERTY()
	float TimeLastUsedByPoolingManager = 0.f; // 0x02D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float BasePushbackPercentage = 0.f; // 0x02D4
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bHasBallBegunShrinking = false; // 0x02D8
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnRep_IsFrozen, Category="A2")
	bool bIsFrozen = false; // 0x02D9
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	bool bIsPersonalBall = false; // 0x02DA
	UPROPERTY(Replicated)
	FVector networkedReleasePosition; // 0x02E0
	UPROPERTY()
	FOnBallGoToSleep OnGoToSleep; // 0x02F8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 RollbackRecentPlayerHit = 0; // 0x0318
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 RollbackPreviousPlayerHit = 0; // 0x031C
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_ModuleSlot, Category="A2")
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x0320
	UPROPERTY(BlueprintReadWrite, Transient, Instanced, Category="A2")
	TObjectPtr<UBallSpawnerComponent> Spawner; // 0x0328
	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 SpawnerIndex = 0; // 0x0330
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EBallType> BallType; // 0x0334
	UPROPERTY()
	int32 BallIndex = 0; // 0x0338
	UPROPERTY(BlueprintReadWrite, Transient, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> grabBubbleMaterial; // 0x0360
	UPROPERTY(ReplicatedUsing=OnRep_IsPooled)
	bool bIsPooled = false; // 0x036D
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> lastPlayerToHoldThis; // 0x0370
	UPROPERTY(Replicated)
	int32 networkedLastPlayerToHoldThis = 0; // 0x03A8
	UPROPERTY(Replicated)
	int32 networkedPassCount = 0; // 0x03AC
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UStaticMeshComponent> outlineComponent; // 0x03B0
	UPROPERTY(Transient)
	TObjectPtr<AActor> owningActor; // 0x03B8
	UPROPERTY()
	TObjectPtr<UMaterialParameterCollection> paramCollection; // 0x03C0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> parentMaterial; // 0x03C8
	UPROPERTY(Replicated, Transient)
	TArray<TObjectPtr<AVRPawn>> PawnsToIgnore; // 0x03D8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> playerHandHitAkAudioEvent; // 0x03E8
	UPROPERTY(BlueprintAssignable)
	FPlayerHitDelegate PlayerHit; // 0x03F8
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_PlayerWhoSpawnedThisBall, Transient, Category="A2")
	TObjectPtr<AVRPawn> PlayerWhoSpawnedThisBall; // 0x0408
	UPROPERTY(Transient)
	FReplayBall ReplayBall; // 0x0450
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated, Instanced, Category="A2")
	TObjectPtr<UA2GravityComponent> gravityComponent; // 0x04C0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UPropMovementComponent> MovementComponent; // 0x04C8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> sphereComponent; // 0x04D0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> ballSoundComponent; // 0x04D8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> NewGrabbableComponent; // 0x04E0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2LODComponent> LODComponent; // 0x04E8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PhysicsSync> physicsSync; // 0x04F0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UA2CosmeticLoadout> CosmeticLoadout; // 0x0510
	UPROPERTY(BlueprintReadOnly, Replicated, Transient, Category="A2")
	bool bIsHeartBall = false; // 0x0518
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsTrailProperties VisualEffectsTrailProperties; // 0x0520

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ballStolen(const FVector& ballLocation);
	UFUNCTION(Client, Reliable)
	void Client_SetVisibilityOfDiscComponents(bool newVisibility, AVRPawn* Pawn); // thunk 0x1453177c0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ClientUnreliablePlayerHit(const float AccelerationMagnitude);
	UFUNCTION()
	void ForceUpdate(); // thunk 0x145317a30
	UFUNCTION(BlueprintCallable, Category="A2")
	void Freeze(bool hideOutline); // thunk 0x145317a50
	UFUNCTION(BlueprintPure, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout(); // thunk 0x145317b80
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetDiscBounces(); // thunk 0x145317bc0
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetDiscPasses(); // thunk 0x145317bf0
	UFUNCTION()
	FVector GetDiscPosition() const; // thunk 0x143526b80
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetDiscVelocity(); // thunk 0x145317c10
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetForwardVectorLuau(); // thunk 0x1435228c0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void GetGameSoundManagerEvent(FName SlotID);
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetGravityDirection(); // thunk 0x145317c50
	UFUNCTION(BlueprintPure, Category="A2")
	AVRPawn* GetPlayerWhoSpawnedThisBall() const; // thunk 0x145317da0
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetTrailVisibility() const; // thunk 0x145317dc0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void interceptionEvent(int32 teamIndex, const FString& newSlotID);
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_UnreliablePlayerHit(const float AccelerationMagnitude); // thunk 0x145317f80
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void NewHitEvent(const FReplicatedPhysicsObjectData& Data, bool bIsLeftHand);
	UFUNCTION()
	void OnGrabbedCallback(UGrabComponent* grabComponent); // thunk 0x145318010
	UFUNCTION()
	void OnReleasedCallback(UGrabComponent* grabComponent); // thunk 0x145318190
	UFUNCTION()
	void OnRep_IsFrozen(); // thunk 0x145318220
	UFUNCTION()
	void OnRep_IsPooled(); // thunk 0x145318240
	UFUNCTION()
	void OnRep_ModuleSlot(); // thunk 0x145318260
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_SetVelocity(const FVector& vel); // thunk 0x1453184a0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PassEventServer(int32 teamIndex, int32 passCount);
	UFUNCTION()
	void PlayerHitOnServerLuau(ADiscEntity* Disc, const FReplicatedPhysicsObjectData& Data, bool bIsLeftHand); // thunk 0x145318280
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ResetHeartBall();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ResetMainBodyColor();
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void OnRep_PlayerWhoSpawnedThisBall(); // thunk 0x14345ff20
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ServerDiscGrabbed();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ServerDiscReleased();
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAngularVelocity(const FVector& vel); // thunk 0x1453185c0
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category="A2")
	void SetEnableHUDIndicator(bool Enable);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnableHUDIndicator2(bool Enable); // thunk 0x1453195e0
	UFUNCTION()
	void SetIgnorePawn(AVRPawn* Actor, bool bShouldIgnore); // thunk 0x145319670
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetMainBodyColor(const FLinearColor& Color);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOwnerServer(); // thunk 0x145319ce0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerWhoSpawnedThisBall(AVRPawn* InPlayerWhoSpawnedThisBall); // thunk 0x145319d00
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTrailVisibility(const bool bVisible) const; // thunk 0x14531a4d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetVelocity(const FVector& vel); // thunk 0x14531a560
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetVisibilityOfDiscComponents(bool newVisibility);
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnFreeze(bool reenableSimulation); // thunk 0x14531a6d0

	ADiscEntity();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;
	virtual bool IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const override;

	// shipping 0x14536b1f0 (no UFUNCTION): stops the movement simulation (inverse of ForceUpdate); hides a heart ball.
	void DisableSimulation();

	// shipping 0x145370be0: physicsSync reports an owning actor that is currently holding the disc.
	bool IsBeingHeld() const;
	// shipping 0x145370c10: RollbackRecentPlayerHit if set, else the holding AVRPawn's PlayerIndex, else -1.
	int32 GetLastHitPlayerID() const;
	// shipping 0x145379060: sets bIsPooled (push model) and applies the OnRep_IsPooled logic locally.
	void SetIsPooled(bool bNewIsPooled);
	// shipping 0x145379f70: ballSoundComponent->Stop().
	void StopBallSound();
	// shipping 0x145368b90: calls AOneillGravityActor::OnEnterGravityVolume(this) on every AOneillGravityActor in the world.
	void EnterAllOneillGravityVolumes();

	// shipping 0x145373ae0 (UA2ReplaySystem::TickRecording record filter; name inferred): IsValid(this), MovementComponent set,
	// not hidden, not pooled.
	bool ShouldRecordInReplay() const;
	// shipping 0x145371030 (UA2ReplaySystem::TickRecording ball fill; name inferred): rebuilds ReplayBall (+0x450) and copies it out.
	void FillReplayBall(FReplayBall& OutBall);

	// Non-reflected members (shipping offsets)
	FDelegateHandle PhysicsSyncDelegateHandle; // shipping +0x308 (bound on physicsSync's native multicast at +0x178)
	int32 BallLocationIndex = 0; // shipping +0x378 (slot in MPC_GlobalBallData)
	FName BallLocationParamName; // shipping +0x37C ("BallLocation<N>")
	float SleepTimeBeforeReset = 90.f; // shipping +0x384 (ctor 0x14535dcf0: 90.0f) (personal/heart ball is reset after physicsSync->SleepTimer exceeds this)
	// shipping +0x388..+0x3A8: config.ballSettings subscription handle (BeginPlay, subscribe helper 0x145358c30; EndPlay releases it)
	FNetVarSubscriptionHandle BallSettingsSubscription;
	// shipping 0x145375a80: copies the config.ballSettings values into the grab overrides and MovementComponent (MaxSpeed, GlobalGravityScale).
	void OnBallSettingsChanged();
	int32 LastFrozenTime = 0; // shipping +0x444 ((int)World->TimeSeconds when frozen)
	// shipping +0x4F8..+0x508: pawn tuning overrides applied to the holder on grab (values passed to AVRPawn setters)
	float LastHitWorldTime = 0.f;  // shipping +0x314 (UA2PhysicsSync::OnRep_Data 0x145436e20 raises it to the world time on new hits)
	float LastHandHitSoundTime = 0.f; // shipping +0x3F0 (PlayHandHitSound 0x1453759c0: at most one RTPC update per 0.5 s)
	/** shipping 0x1453759c0: hand-hit sound from the ball sim contact solver (RTPC_Ball_Hand_Hit_Volume, then playerHandHitAkAudioEvent). */
	void PlayHandHitSound(float Volume);
	float GrabOverride4F8 = -1.f;  // shipping +0x4F8 -> AVRPawn +0xBF8 setter (0x1455041e0)
	float GrabOverride4FC = 100.f; // shipping +0x4FC -> AVRPawn +0x9EC setter (0x145503760)
	float GrabOverride500 = 100.f; // shipping +0x500 -> AVRPawn +0xD78 setter (0x145504150)
	float GrabOverride504 = 1.f;   // shipping +0x504 -> AVRPawn +0xAC0 setter (0x1455041b0)
	float GrabOverride508 = 250.f; // shipping +0x508 -> AVRPawn +0x9B0 setter (0x145504210)
};
