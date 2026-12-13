// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2OwningConnectionInterface.h"
#include "NetVarRef.h"
#include "UA2OutOfBoundsComponent.generated.h"

class AA2TowBot;
class AActor;
class AVRPawn;

// shipping size 0x1E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2OutOfBoundsComponent : public UActorComponent, public IA2OwningConnectionInterface
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerReturnedToBoundsDelegate, AVRPawn*, PlayerPawn);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerOutOfBoundsDelegate, AVRPawn*, PlayerPawn);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerOutOfBoundsZoneDelegate, EA2PlayerZoneType, ZoneType);
	UPROPERTY(EditAnywhere, Category="A2")
	bool bDebugAutoRecovery = false; // 0x00B0
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> VRPawn; // 0x00E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float BigChinTickPeriod = 0.f; // 0x00EC
	UPROPERTY(EditAnywhere, Category="A2")
	float TraceDownDistance = 0.f; // 0x00F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	EA2PlayerZoneType ActiveZoneType; // 0x0110
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LocationHistoryTickPeriod = 0.f; // 0x0164
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaximumRandomDistanceToTry = 0.f; // 0x0168
	UPROPERTY(BlueprintAssignable)
	FPlayerOutOfBoundsDelegate OnPlayerOutOfBounds; // 0x0170
	UPROPERTY(BlueprintAssignable)
	FPlayerReturnedToBoundsDelegate OnPlayerReturnedToBounds; // 0x0180
	UPROPERTY(EditAnywhere, Category="A2")
	float OutOfBoundsDuration = 0.f; // 0x01A4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2OutOfBoundsMode OutOfBoundsMode; // 0x01A8
	UPROPERTY(EditAnywhere, Category="A2")
	float PlayerSphereRadius = 0.f; // 0x01B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float DistanceToSpawnTowBotInFrontOfPlayer = 0.f; // 0x01C8
	UPROPERTY(Transient)
	TObjectPtr<AA2TowBot> TowBot; // 0x01D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AA2TowBot> TowBotClass; // 0x01D8

	UFUNCTION(BlueprintPure, Category="A2")
	AA2TowBot* GetTowBot() const; // thunk 0x1452ef3f0
	UFUNCTION()
	void OnGravityModifiersChanged(const TArray<FA2Gravity>& GravityModifiers); // thunk 0x1452ef590
	UFUNCTION()
	void OnPlayerEnteredArena(const FString& listenerOcclusionZone); // thunk 0x1452ef640
	UFUNCTION()
	void OnPlayerLeftArena(const FString& listenerOcclusionZone); // thunk 0x1452ef6e0
	UFUNCTION()
	void OnTowBotDestroyed(AActor* DestroyedActor); // thunk 0x1452ef7c0
	UFUNCTION()
	void OnTowBotGrabbed(AA2TowBot* GrabbedTowBot); // thunk 0x1452ef850
	UFUNCTION()
	void OnTowBotReleased(AA2TowBot* GrabbedTowBot); // thunk 0x1452ef8e0

	UA2OutOfBoundsComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// IA2OwningConnectionInterface (secondary vtable at +0xA8)
	virtual void OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument) override;
	virtual void OnServerOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument) override;

private:
	/** Timer callback 0x1453F1960 (fires OutOfBoundsDuration after the player lost all gravity modifiers). */
	void OnOutOfBoundsTimerExpired();
	/** 0x1453F7EF0: recovery action used when OutOfBoundsMode == 1 (name not in the binary; reconstructed in the .cpp). */
	void HandleOutOfBoundsRecovery();
	/** 0x1453F53C0: switches to NewMode (BeginPlay forces a re-apply by setting Max first); reconstructed in the .cpp. */
	void SetOutOfBoundsMode(EA2OutOfBoundsMode NewMode);
	/** 0x1453E7AE0: sphere sweep (ECC_Pawn, radius PlayerSphereRadius when Radius <= 0) ignoring the pawn; true when nothing blocks. */
	bool SweepIsClear(const FVector& Start, const FVector& End, FHitResult& OutHit, float Radius = -1.f) const;
	/** 0x1453F9DD0: BigChinTickPeriod tick: tracks floor contact, the last safe location above the player and the start of history tracking. */
	void TickBigChin(float DeltaTime);
	/** 0x145402030: LocationHistoryTickPeriod tick: records a sweep-connected trail back to the last safe location. */
	void TickLocationHistory(float DeltaTime);
	/** 0x1453F1770: drops every history point after the first one the player can see. */
	bool TrimLocationHistoryToVisible();
	/** 0x1453F5350: RecoveryPath = LocationHistory, pushed to the tow bot and (from a client) to the server. */
	void UpdateRecoveryPath();
	/** 0x1453ED100: adopts TowBot and listens for its destruction, grab and release. */
	void BindTowBot(AA2TowBot* NewTowBot);
	friend class AVRPawn;
	friend class AA2TowBot;
	friend class UBasicBoostComponent; // BeginPlay 0x1454a21e0 binds OnActiveZoneTypeChanged

	// Non-reflected members (shipping offsets)
	FNetVarSubscriptionHandle OutOfBoundsModeSubscription; // shipping +0xB8 (config.outOfBoundsSettings.outOfBoundsMode; Registry null until BeginPlay subscribes)
	bool bOutOfBoundsTimerFired = false; // shipping +0xD8
	FPlayerOutOfBoundsZoneDelegate OnActiveZoneTypeChanged; // shipping +0x100 (broadcast with ActiveZoneType)
	bool bTrackLocationHistory = false; // shipping +0x128 (set when the player leaves gravity or the ground below; cleared when the tow bot is grabbed)
	bool bIsOutOfBounds = false; // shipping +0x1A0
	FTimerHandle OutOfBoundsTimerHandle; // shipping +0x1B0
	float BigChinTimer = 0.f; // shipping +0xE8
	bool bLowerBodyCollidingCached = false; // shipping +0xF0 (VRPawn bLowerBodyColliding at the last BigChin tick)
	float LostFloorContactTime = 0.f; // shipping +0xF4 (world time when the floor contact was lost)
	TArray<FVector> LocationHistory; // shipping +0x118
	FVector LastSafeLocation = FVector::ZeroVector; // shipping +0x130
	FVector LastHistoryCandidate = FVector::ZeroVector; // shipping +0x148
	float LocationHistoryTimer = 0.f; // shipping +0x160
	TArray<FVector> RecoveryPath; // shipping +0x190 (the tow bot follows it in reverse)
	float CurrentRandomDistance = 0.f; // shipping +0x1BC
	float RandomDistanceStep = 100.f; // shipping +0x1C0
	float InitialRandomDistance = 500.f; // shipping +0x1C4
};
