// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Containers/CircularBuffer.h"
#include "A2Types.h"
#include "GameFramework/GameModeBase.h"
#include "UObject/NoExportTypes.h"
#include "AA2GameModeBase.generated.h"

class AActor;
class ADiscEntity;
class APawn;
class APlayerController;
class APlayerRenderer;
class UNetVarsManager;

// 0x149c5c880 (AA2GameModeBase::BeginPlay): the world the Iris sphere prioritizer uses for config lookups.
extern A2_API UWorld* GA2PrioritizationWorld;

// shipping size 0x440
UCLASS(Blueprintable, BlueprintType, Config=Game, Transient, NotPlaceable)
class A2_API AA2GameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> AIControllerClass; // 0x0330
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> AIPlayerClass; // 0x0338
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<APawn> pawnClass; // 0x0348
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<APawn> loadingPawnClass; // 0x0350
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<ADiscEntity> tackleBallClass; // 0x0358
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<ADiscEntity> golfBallClass; // 0x0360
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<APlayerRenderer> playerRendererClass; // 0x0368
	UPROPERTY()
	TMap<TObjectPtr<APlayerController>, FTransform> ControllerDesiredPosition; // 0x0370
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UNetVarsManager> netVarsManager; // 0x03C0
	UPROPERTY()
	TArray<TObjectPtr<AActor>> AllPlayerStarts; // 0x03F0
	UPROPERTY()
	TArray<TObjectPtr<AActor>> NormalPlayerStarts; // 0x0400
	UPROPERTY()
	TArray<TObjectPtr<AActor>> StressTestPlayerStarts; // 0x0410

	UFUNCTION(BlueprintCallable, Category="A2")
	void ExitLoadingPawn(APlayerController* PlayerController); // thunk 0x1452e3440

	AA2GameModeBase(); // shipping 0x1453d4130 (FObjectInitializer::Get(), vtable 0x14847bc10)

	virtual void BeginPlay() override;                                       // slot 114, 0x1453dc730
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1453e8050
	virtual void Tick(float DeltaSeconds) override;                          // slot 158, 0x1453f8d90
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override; // slot 239, 0x1453ed9e0
	virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage) override; // slot 262, 0x1453f2470
	virtual void PostLogin(APlayerController* NewPlayer) override;           // slot 265, 0x1453f20b0
	virtual void Logout(AController* Exiting) override;                      // slot 267, 0x1453efc50
	virtual APlayerController* SpawnPlayerController(ENetRole InRemoteRole, const FString& Options) override; // slot 269, 0x1453f7d60
	virtual FString InitNewPlayer(APlayerController* NewPlayerController, const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal) override; // slot 282, 0x1453edeb0

	// Non-reflected members (shipping offsets)
	int32 PlayerIndexCounter = 0;            // shipping +0x340 (last PlayerIndex handed out by SetupPlayerAfterLogin; wraps 1..254)
	// (mc #55) 0x1453EB5C0 (3 callers, e.g. the ticket-manager test 0x1453BBE90; SetupPlayerAfterLogin inlines the same loop):
	// advances PlayerIndexCounter to the next index with no AVRPawn::GetPlayerByID match. Name INFERRED.
	uint8 GetNextFreePlayerIndex();
	TCircularBuffer<float> FrameTimeHistory{256, 0.011f}; // shipping +0x3D0 (IndexMask) / +0x3D8 (Elements): 256 x 0.011f
	bool bPlayerStartsInitialized = false;   // shipping +0x3E8 (set by InitializePlayerStarts once any APlayerStart was found)
	int32 NextPlayerStartIndex = 0;          // shipping +0x420 (round-robin cursor of ChoosePlayerStart; 8-byte slot in shipping)
	bool bOnlineDelegatesBound = false;      // shipping +0x428
	FDelegateHandle SessionJoinCompleteHandle; // shipping +0x430 (UA2SessionSubsystem::OnA2SessionJoinComplete)
	FDelegateHandle DisplayNameChangedHandle;  // shipping +0x438 (UA2AuthSubsystem::OnDisplayNameChanged)

private:
	void HandleSessionJoinComplete(bool bWasSuccessful, const FA2SessionSearchResult& JoinedSession); // shipping 0x1453ec380
	void HandleDisplayNameChanged(const FString& NewName);                                            // shipping 0x1453ec130
public:
	void SetupPlayerAfterLogin(APlayerController* NewPlayer); // shipping 0x1453f8340 (also called by ASpectatorCameraManagerPawn)
private:
	void InitializePlayerStarts();                            // shipping 0x1453e1de0
	AActor* ChoosePlayerStart(const TArray<TObjectPtr<AActor>>& PlayerStarts, int32& InOutIndex) const; // shipping 0x1453eb210
};
