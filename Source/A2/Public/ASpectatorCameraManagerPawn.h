// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Pawn.h"
#include "ASpectatorCameraManagerPawn.generated.h"

class APlayerController;
class UA2GameUserSettings;
class UA2GravityComponent;
class UA2SpectatorEntity;
class UCameraLoader;
class UInputAction;
class UInputMappingContext;
class ULuauCameraPlugin;
class ULuauInputPlugin;
class ULuauScriptRunner;
class USpectatorCamera;

// shipping size 0x550
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API ASpectatorCameraManagerPawn : public APawn
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCameraModeChangedEvent, const FTransition&, Transition);
	UPROPERTY()
	TObjectPtr<UA2GameUserSettings> GameUserSettings; // 0x04A8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<ULuauScriptRunner> scriptRunner; // 0x04B0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<ULuauCameraPlugin> cameraPlugin; // 0x04B8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UCameraLoader> cameraLoader; // 0x04C0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<ULuauInputPlugin> inputPlugin; // 0x04C8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2GravityComponent> gravityComponent; // 0x04D0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2SpectatorEntity> Entity; // 0x04D8
	UPROPERTY(Instanced)
	TObjectPtr<USpectatorCamera> activeCamera; // 0x04E0
	UPROPERTY(BlueprintAssignable)
	FCameraModeChangedEvent onCameraModeChanged; // 0x04F8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> spectatorInputMapping; // 0x0508
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputExitSpectator; // 0x0510
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleSpectatorUI; // 0x0518
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleCustomSpectatorUI; // 0x0520
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputEnableGodVoice; // 0x0528
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputDisableGodVoice; // 0x0530
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputEnableMic; // 0x0538
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputDisableMic; // 0x0540

	UFUNCTION(Server, Reliable)
	void Server_ExitSpectator(APlayerController* PlayerController); // thunk 0x145342e70
	UFUNCTION()
	void SetHideNearestHead(bool Value); // thunk 0x145343940

	ASpectatorCameraManagerPawn();                                           // 0x1454968d0
	virtual void BeginPlay() override;                                       // 0x1454a1180
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x1454a9dc0
	virtual void Tick(float DeltaSeconds) override;                          // 0x1454cc8a0
	virtual void PossessedBy(AController* NewController) override;           // 0x1454bc600
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override; // 0x1454c9c20

	FString NetVarsSubscriptionName;     // shipping +0x490 (non-reflected; set from the BeginPlay NetVars subscription, read in EndPlay)
	bool bFlag4A0 = false;               // shipping +0x4A0 (non-reflected; cleared in the ctor, meaning unknown)
	bool bHideNearestHead = false;       // shipping +0x4E8 (non-reflected)
	UObject* HiddenHeadEntity = nullptr; // shipping +0x4F0 (non-reflected; result of 0x1454AC4C0, type not identified)
};
