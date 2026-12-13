// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UBallSpawnerComponent.generated.h"

class AActor;
class ADiscEntity;
class UA2PhysicsSync;

// shipping size 0x680
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UBallSpawnerComponent : public ULuauBehavior, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPlayerHitLuauDelegate, ADiscEntity*, Disc, const FLuauPhysicsObjectData&, Data);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBallGrounded);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDiscWasSpawnedWithDiscArg, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDiscBeingDestroyed, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDiscWasSpawned);
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	bool bShouldSpawnBallFrozen = false; // 0x0470
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bIsRunningGamemodeTests = false; // 0x0471
	UPROPERTY(Instanced)
	TObjectPtr<UA2PhysicsSync> QueuedGroundedDisc; // 0x0478
	UPROPERTY()
	TObjectPtr<AActor> QueuedGroundedDiscOwner; // 0x0488
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TSubclassOf<AActor> DiscClass; // 0x0498
	UPROPERTY(EditAnywhere, Category="A2")
	TMap<FName, TSubclassOf<AActor>> AlternateDiscClasses; // 0x04A0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<AActor>> SpawnedBalls; // 0x04F0
	UPROPERTY()
	FVector PreResetPosition; // 0x0550
	UPROPERTY()
	FVector PreOffsetPosition; // 0x0568
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<ADiscEntity> Disc; // 0x0580
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool ListenForBallGrounded = false; // 0x0588
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bBallWasGrounded = false; // 0x0589
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bListeningToBallRolling = false; // 0x058A
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bSmoothlyResetting = false; // 0x058B
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bSmoothlyOffsetting = false; // 0x058C
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FVector SmoothOffsetDestination; // 0x0590
	UPROPERTY()
	bool bWaitingForBallNetGUID = false; // 0x05A8
	UPROPERTY()
	int32 SmoothResetStartTime = 0; // 0x05B0
	UPROPERTY()
	int32 SmoothOffsetStartTime = 0; // 0x05B4
	UPROPERTY(BlueprintAssignable)
	FDiscWasSpawned DiscWasSpawned; // 0x05B8
	UPROPERTY(BlueprintAssignable)
	FDiscBeingDestroyed DiscBeingDestroyed; // 0x05C8
	UPROPERTY(BlueprintAssignable)
	FDiscWasSpawnedWithDiscArg DiscWasSpawnedWithDiscArg; // 0x05D8
	UPROPERTY(BlueprintAssignable)
	FOnBallGrounded OnBallGrounded; // 0x0648
	UPROPERTY(BlueprintAssignable, Category="A2")
	FPlayerHitLuauDelegate PlayerHitLuau; // 0x0658
	UPROPERTY()
	bool bShouldFreezeBallUponReset = false; // 0x0668

	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void AddSmoothOffset(const FVector& Offset); // thunk 0x14530e840
	UFUNCTION(BlueprintCallable, Category="A2")
	void BeginListeningForBallGrounded(); // thunk 0x14530ed80
	UFUNCTION()
	void CheckForDeletedBalls(); // thunk 0x14530eee0
	UFUNCTION()
	void CheckIfBallGroundedUponHit(const FHitResult& Hit, const FVector& OldVelocity); // thunk 0x14530ef00
	UFUNCTION(BlueprintCallable, Category="A2")
	void DestroyBall(ADiscEntity* Entity); // thunk 0x14530f050
	UFUNCTION(BlueprintCallable, Category="A2")
	void DiscWasHit(); // thunk 0x14530f0e0
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetActorLocationLuau(); // thunk 0x1434b8c70
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetForwardVectorLuau(); // thunk 0x14530f190
	UFUNCTION(BlueprintCallable, Category="A2")
	ADiscEntity* GetSpawnedBall(); // thunk 0x14530f2f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void GravitateBall(); // thunk 0x14530f3d0
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void KillBall(int32 Index); // thunk 0x14530f4b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void KillPersonalBall(int32 PlayerIndex); // thunk 0x14530f540
	UFUNCTION(BlueprintCallable, Category="A2")
	void KillPersonalBallUsingDisc(ADiscEntity* DiscToDestroy); // thunk 0x14530f5d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlaceBallOneUnitAboveFloor(); // thunk 0x14530f810
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlaceBallOnFloor(); // thunk 0x14530f7f0
	UFUNCTION()
	void ProcessQueuedGrounding(); // thunk 0x14530f0e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBall(); // thunk 0x14530f920
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBallTo(const FVector& Position); // thunk 0x14530f940
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void ResetHeartBall_Server(); // thunk 0x14530f9d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetIfShouldFreezeBallUponReset(bool bShould); // thunk 0x14530fc50
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SmoothResetBall(); // thunk 0x14530fe90
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SpawnBall(bool CanSpawnMany, const FVector& OverrideSpawnLocation); // thunk 0x14530feb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SpawnBallTest(const TArray<FBallSpawnParameters>& Parameters); // thunk 0x14530ffa0
	UFUNCTION()
	ADiscEntity* SpawnBallWithParameters(const FBallSpawnParameters& Parameters); // thunk 0x1453100c0
	UFUNCTION(BlueprintCallable, Category="A2")
	ADiscEntity* SpawnHeartBall(const FVector& HandLocation); // thunk 0x1453101d0
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual ADiscEntity* SpawnPersonalBall(const FBallSpawnParameters& PlayerIndex, bool bShouldKillOtherPersonalBalls, bool bCanSpawnMany); // thunk 0x145310270
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SpawnSinglePersonalBall(int32 PlayerIndex); // thunk 0x145310410
	UFUNCTION(BlueprintCallable, Category="A2")
	void StopListeningForBallGrounded(); // thunk 0x1453104a0

	UBallSpawnerComponent();

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Non-reflected members (shipping offsets)
	bool bHasQueuedGrounding = false; // shipping +0x480
	TMap<int32, TArray<TWeakObjectPtr<AActor>>> PersonalBalls; // shipping +0x500 (player index -> that player's personal balls)
	float WaitingForBallNetGUIDTime = 0.f; // shipping +0x5AC
	// shipping +0x5F8: the pending spawn requests (FGuid -> promise of the spawned ball). The events are dispatched synchronously off clients, so
	// the result is ready when SpawnBallWithParameters reads it.
	TMap<FGuid, TWeakObjectPtr<ADiscEntity>> SpawnRequests;
	bool bSpawnRequestOpen = false;
	// net event handlers (slot 199 listeners)
	void HandleSpawnBallWithParametersServer(FGuid RequestId, FBallSpawnParameters Parameters); // 0x1453c29b0
	void HandleDestroyBallServer(FGuid RequestId, ADiscEntity* Entity);                         // 0x14539ab20
	void HandleAfterSpawnBall(FGuid RequestId, ADiscEntity* Entity);                            // 0x1453b3b10
	FString CachedSlotID; // shipping +0x670 (copy of ObjectPrefabComponent->Gamemode->AttachedSlot->SlotID)

public:
	virtual void LuauSlot195_OnGameDataChanged() override;                       // slot 195, 0x1453aa250
	virtual void LuauSlot197_BindServerData() override;                          // slot 197, 0x1453c0dc0
	virtual void LuauSlot199_BindGameData() override;                            // slot 199, 0x145391120
	virtual void LuauSlot200_UnbindNetVars() override;                           // slot 200, 0x145398150
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override; // slot 203, 0x1453a66a0 (no Super call); 193 = Super thunk

private:
	FString AttachedSlotID; // shipping +0x670 (the gamemode's attached slot ID, copied by slots 197 / 199)
};
