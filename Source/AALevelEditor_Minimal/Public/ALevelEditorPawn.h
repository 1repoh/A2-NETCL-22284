// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AALevelEditor_MinimalTypes.h"
#include "GameFramework/Pawn.h"
#include "ALevelEditorPawn.generated.h"

class APawn;
class APlayerController;
class UA2PlayerQuestComponent;
class UCameraComponent;
class UFloatingPawnMovement;
class UInputAction;
class UInputMappingContext;
class ULevelEditorConfiguration;
class UNetEventsBridge;
class UNetVarsBridge;
class USphereComponent;

// shipping size 0x438
UCLASS(Blueprintable, BlueprintType, Config=Game)
class AALEVELEDITOR_MINIMAL_API ALevelEditorPawn : public APawn
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> RootCollision; // 0x03A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<ULevelEditorConfiguration> MainConfiguration; // 0x03B0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UFloatingPawnMovement> MovementComponent; // 0x03C0
	UPROPERTY()
	TObjectPtr<APawn> VRPawn; // 0x03C8
	UPROPERTY(Instanced)
	TObjectPtr<UNetVarsBridge> MyNetVarBridge; // 0x03D0
	UPROPERTY(Instanced)
	TObjectPtr<UNetEventsBridge> MyNetEventBridge; // 0x03D8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> inputMapping; // 0x03E8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleDebugCam; // 0x03F0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UCameraComponent> FollowCamera; // 0x03F8
	UPROPERTY(ReplicatedUsing=OnRep_Data)
	FReplicatedLevelEditorTransformData RepData; // 0x0400
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PlayerQuestComponent> PlayerQuestComponent; // 0x0430

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(Server, Reliable)
	void Server_ExitLevelEditor(APlayerController* avrPlayerController); // thunk 0x1452d68f0
	UFUNCTION(Server, Unreliable)
	void Server_RequestWorldTime(double clientTimestamp); // thunk 0x1452d6980
	UFUNCTION(Client, Unreliable)
	void Client_UpdateWorldTime(double clientTimestamp, double serverTimestamp); // thunk 0x1452d6670
	UFUNCTION(Server, Reliable)
	void Server_AttemptLockObject(const FString& idx); // thunk 0x1452d6850
	UFUNCTION(Server, Reliable)
	void Server_UnlockObject(const FString& idx); // thunk 0x1452d6a10
	UFUNCTION()
	void OnRep_Data(); // thunk 0x1452d6750
	UFUNCTION(Client, Reliable)
	void Client_SuccessfullyLockedObject(const FString& idx); // thunk 0x1452d65d0
	UFUNCTION(Client, Reliable)
	void Client_FailedLock(const FString& idx); // thunk 0x1452d63f0
	UFUNCTION(Client, Reliable)
	void Client_ObjectUnlocked(const FString& idx); // thunk 0x1452d6530
	UFUNCTION(Client, Reliable)
	void Client_LockedObject(const FString& idx); // thunk 0x1452d6490
	UFUNCTION(Server, Unreliable)
	void Server_ApplyData(const FReplicatedLevelEditorTransformData& NewData); // thunk 0x1452d6770
};
