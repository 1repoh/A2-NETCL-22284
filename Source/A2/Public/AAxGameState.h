// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/GameStateBase.h"
#include "NetVarRef.h"
#include "AAxGameState.generated.h"

class AAxPlayerState;
class AObjectPoolingManager;
class UA2AnnouncementManagerComponent;
class UA2CharacterSceneManagerComponent;
class UA2GameObjectSceneManagerComponent;
class UA2MusicManagerComponent;
class UA2SoundComponent;
class UA2SpeakerManagerComponent;
class UA2VisibilityRoomManagerComponent;
class UAxBatchRenderingManagerComponent;
class UExclusionVolumeManagerComponent;
class UHUDIndicatorManagerComponent;
class UPropMovementManagerComponent;
class UReactiveHitManagerComponent;
class UVoipInputComponent;

// shipping size 0x420
UCLASS(Blueprintable, BlueprintType, Config=Game, NotPlaceable)
class A2_API AAxGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWorldReady);
	// Non-reflected; first own member (layout: nfix #1). ctor 0x1453d5f2e `mov byte [rdi+0x2f0],0`.
	bool bWorldReadyPending = false; // shipping +0x2F0 (set by OnRep_ReplicatedHasBegunPlay when NetVars wasn't ready; consumed in Tick)
	UPROPERTY()
	FOnWorldReady OnWorldReady; // 0x02F8
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerTimings)
	TArray<float> ServerTimings; // 0x0308
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerCounters)
	TArray<float> ServerCounters; // 0x0318
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerActorCount)
	int32 ServerActorCount = 0; // 0x0328
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerPlayerControllerCount)
	int32 ServerPlayerControllerCount = 0; // 0x032C
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerAIControllerCount)
	int32 ServerAIControllerCount = 0; // 0x0330
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxBatchRenderingManagerComponent> BatchRenderingManagerComponent; // 0x0338
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2CharacterSceneManagerComponent> CharacterSceneManagerComponent; // 0x0340
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2GameObjectSceneManagerComponent> GameObjectSceneManagerComponent; // 0x0348
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPropMovementManagerComponent> PropMovementManagerComponent; // 0x0350
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UHUDIndicatorManagerComponent> HUDIndicatorManagerComponent; // 0x0358
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UExclusionVolumeManagerComponent> ExclusionVolumeManagerComponent; // 0x0360
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UReactiveHitManagerComponent> ReactiveHitManagerComponent; // 0x0368
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2VisibilityRoomManagerComponent> VisibilityRoomManagerComponent; // 0x0370
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<AObjectPoolingManager> ObjectPoolingManager; // 0x0378
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UVoipInputComponent> VoipInputComponent; // 0x0380
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SpeakerManagerComponent> SpeakerManagerComponent; // 0x0388
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2AnnouncementManagerComponent> AnnouncementManagerComponent; // 0x0390
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> GaiaAnnouncerSoundComponent; // 0x0398
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2MusicManagerComponent> MusicManagerComponent; // 0x03A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> GeneralStationMusicComponent; // 0x03A8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> DriftballDistrictMusicComponent; // 0x03B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> ParkourDistrictMusicComponent; // 0x03B8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> ClubDistrictMusicComponent; // 0x03C0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> DelayedMusicSource; // 0x03C8

	// Non-reflected (layout: nfix #1; names inferred). BeginPlay 0x1453dd6b8 calls 0x1453d3640(&Out, this, ...) and stores the
	// 0x20-byte result {uint64 @0, int32 @8, FString @0x10} here (0x1453dd6c9 / 0x1453dd6d4 / FString move into +0x3E0);
	// EndPlay hands a copy to 0x145404b90 (the NetVars unregister also used by AVRPawn / UA2OutOfBoundsComponent).
	// The ctor does not store +0x3D0/+0x3D8; it constructs the FString from an empty TEXT("") (0x1453d5f38 -> 0x140fbd9e0, 0x14733bb60).
	FNetVarSubscriptionHandle VisualizePriorityPropsSubscription; // shipping +0x3D0..+0x3EF (config.gameStateSettings.visualizePriorityProps)

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	AAxGameState();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void PostInitializeComponents() override;
	virtual void HandleBeginPlay() override;
	virtual void OnRep_ReplicatedHasBegunPlay() override;
	virtual void Tick(float DeltaSeconds) override; // 0x1453f8eb0

	/** Native tick function (DiagnosticMessage "AAxGameState::FAxTickFunction", vtable off_14847D438). Ticks the AAMass entity system. */
	struct FAxTickFunction : public FTickFunction
	{
		AAxGameState* Target = nullptr; // +0x28
		virtual void ExecuteTick(float DeltaTime, ELevelTick TickType, ENamedThreads::Type CurrentThread, const FGraphEventRef& MyCompletionGraphEvent) override;
		virtual FString DiagnosticMessage() override;
		virtual FName DiagnosticContext(bool bDetailed) override;
	};

	/** Non-reflected state (offsets from the shipping binary). bWorldReadyPending (+0x2F0) and NetVarRegistration* (+0x3D0..) are declared above. */
	FAxTickFunction AxTickFunction; // shipping +0x3F0 (ctor 0x1453d5fb6; Target +0x418)

	UFUNCTION(BlueprintPure, Category="A2")
	TArray<AAxPlayerState*> GetPlayerStates() const; // thunk 0x1452e3910
	UFUNCTION()
	void NotifyReplicatedServerActorCount(); // thunk 0x1452e3e80
	UFUNCTION()
	void NotifyReplicatedServerAIControllerCount(); // thunk 0x1452e3e80
	UFUNCTION()
	void NotifyReplicatedServerCounters(); // thunk 0x1452e3e80
	UFUNCTION()
	void NotifyReplicatedServerPlayerControllerCount(); // thunk 0x1452e3e80
	UFUNCTION()
	void NotifyReplicatedServerTimings(); // thunk 0x1452e3e80
};
