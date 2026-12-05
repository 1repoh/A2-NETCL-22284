// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2OwningConnectionInterface.h"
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
	/** 0x1453F7EF0: recovery action used when OutOfBoundsMode == 1 (name not in the binary; body TODO). */
	void HandleOutOfBoundsRecovery();
	/** 0x1453F53C0: switches to NewMode (BeginPlay forces a re-apply by setting Max first); body TODO. */
	void SetOutOfBoundsMode(EA2OutOfBoundsMode NewMode);

	// Non-reflected members (shipping offsets)
	bool bOutOfBoundsTimerFired = false; // shipping +0xD8
	FPlayerOutOfBoundsZoneDelegate OnActiveZoneTypeChanged; // shipping +0x100 (broadcast with ActiveZoneType)
	bool bAwaitingTowBotGrab = false; // shipping +0x128
	bool bIsOutOfBounds = false; // shipping +0x1A0
	FTimerHandle OutOfBoundsTimerHandle; // shipping +0x1B0
};
