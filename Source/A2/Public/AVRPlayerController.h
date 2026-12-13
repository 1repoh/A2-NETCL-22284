// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/PlayerController.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "InputActionValue.h"
#include "AVRPlayerController.generated.h"

class AVRPawn;
class AVRPlayerController;

/** One entry of the per-hand "unpredicted history" ring buffers (shipping element size 0x70, TArray::Init 0x145511520).
 *  Written by AVRPlayerController::UpdateUnpredictedHistory (0x145513730) at index UnpredictedHistoryIndex.
 *  Field names are inferred from that writer (position relative to the previous head location, controller rotation, two derived vectors, a time). */
struct FVRUnpredictedHistoryPoint
{
	FVector Location = FVector::ZeroVector;        // +0x00
	FRotator Rotation = FRotator::ZeroRotator;     // +0x18
	FVector LinearVelocity = FVector::ZeroVector;  // +0x30
	FVector AngularVelocity = FVector::ZeroVector; // +0x48
	double Timestamp = -1.0;                       // +0x60
	bool bEstimated = false;                       // +0x68 true when written while tracking was lost (lost-frame counter > 0)
	uint8 UnknownFlags69[7] = {};                  // +0x69 tail padding to the 8-byte struct alignment (0x70): never written by 0x145513730 nor read by 0x145510660/0x145510350; zeroed by BeginPlay's default element
};

/** Native (non-UObject) listener owned by AVRPlayerController (array at shipping +0xC20; deleted in EndPlay).
 *  Tick calls vtable slot 1 for each listener until one returns true. */
class IVRControllerStateListener
{
public:
	virtual ~IVRControllerStateListener() = default;
	virtual bool OnControllerStateUpdated(AVRPlayerController* PlayerController, const FVRControllerState& State, float DeltaTime) = 0;
};
/** shipping qword_149C5CED8: the station-dashboard client key, written by the dashboard login response 0x1454b6150
 *  (UA2StationDashboardSubsystem side, not reconstructed there yet) and read by AVRPlayerController::LoginToStationDashboardFromClient. */
extern A2_API FString GA2StationDashboardClientKey;

class UA2OnlineCommunicationsComponent;
class UCameraComponent;
class UGrabConfig;
class UInputAction;
class UInputMappingContext;
class UMotionControllerComponent;
class UObject;
class USceneComponent;
class UServerSwitcherComponent;

// shipping size 0xC48
UCLASS(Blueprintable, BlueprintType, Config=Game, NotPlaceable)
class A2_API AVRPlayerController : public APlayerController, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2OnThrustersStateChanged, const AVRPawn*, Pawn, const bool, bOn);
	// +0x860..+0x87F = IImGuiDebuggable base (0x20 bytes); +0x880..+0x887 own.
	/** shipping +0x880 (ctor 0x14550e030 writes 0.02f): newest-sample window of GetThrowVelocity (0x145510660). Samples newer than
	 *  (latest - ThrowDampenTime) get their linear-velocity influence reduced (down to 0.5) when dampening is on ("oldestTimeToDampen"). */
	float ThrowDampenTime = 0.02f; // +0x880
	uint8 Pad_0884[0x4] = {};
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> vrRoot; // 0x0888
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UCameraComponent> vrCamera; // 0x0890
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> vrOffset; // 0x0898
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UMotionControllerComponent> leftMotionController; // 0x08A0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UMotionControllerComponent> rightMotionController; // 0x08A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2OnlineCommunicationsComponent> onlineCommunicationsComponent; // 0x08B0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UServerSwitcherComponent> serverSwitcherComponent; // 0x08B8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> InputMappingAllInputs; // 0x08C0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> InputMappingAndroid; // 0x08C8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> InputMappingWindowsNoVR; // 0x08D0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftThumbsUp; // 0x08D8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightThumbsUp; // 0x08E0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftPoint; // 0x08E8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightPoint; // 0x08F0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputATouch; // 0x08F8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputBTouch; // 0x0900
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputXTouch; // 0x0908
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputYTouch; // 0x0910
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleDebugCam; // 0x0918
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputSpawnTestBall; // 0x0920
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleLevelEditor; // 0x0928
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftThruster; // 0x0930
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightThruster; // 0x0938
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputBigBooster; // 0x0940
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftTrig; // 0x0948
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightTrig; // 0x0950
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftGrip; // 0x0958
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightGrip; // 0x0960
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputBrake; // 0x0968
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputTurn; // 0x0970
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputTurnLeftHand; // 0x0978
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftStun; // 0x0980
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightStun; // 0x0988
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> debug; // 0x0990
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputPTT; // 0x0998
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleImgui; // 0x09A0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputSaveInstantReplay; // 0x09A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<UInputMappingContext>> imGuiDebugKeyboardMappings; // 0x09B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UInputAction> ShowDebugWindow; // 0x09C0
	FVector PreviousHeadLocation = FVector::ZeroVector; // shipping +0x9C8 (head location of the previous Tick; used for the vrRoot recentering delta)
	TArray<FVRUnpredictedHistoryPoint> LeftHandUnpredictedHistory;  // shipping +0x9E0
	TArray<FVRUnpredictedHistoryPoint> RightHandUnpredictedHistory; // shipping +0x9F0
	int32 UnpredictedHistoryIndex = 0; // shipping +0xA00 (index into the two history ring buffers at +0x9E0/+0x9F0)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 maxUnpredictedHistoryPoints = 0; // 0x0A04
	bool bVRBegunPlay = false; // shipping +0xA08 (set in BeginPlay, cleared in EndPlay, gates Tick)
	uint8 Pad_0A09[0x7] = {};
	UPROPERTY(Replicated)
	FString mothershipId; // 0x0A10
	UPROPERTY(Replicated)
	FString mothershipToken; // 0x0A20
	UPROPERTY()
	FString StationDashboardPlayerId; // 0x0A30
	UPROPERTY()
	TArray<FRoleResponse> StationDashboardRoles; // 0x0A40
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> OwnedVRPawnOnServer; // 0x0A50
	FVector RightHandLocalLinearVelocity = FVector::ZeroVector; // shipping +0xA58 (last tracked velocity in rightMotionController space)
	FVector LeftHandLocalLinearVelocity = FVector::ZeroVector;  // shipping +0xA70
	float RightHandAngularSpeed = 0.f;  // shipping +0xA88 (|angular velocity| at the last tracked frame)
	float LeftHandAngularSpeed = 0.f;   // shipping +0xA8C
	int32 RightHandLostTrackingFrames = 0; // shipping +0xA90 (frames extrapolated since tracking was lost)
	int32 LeftHandLostTrackingFrames = 0;  // shipping +0xA94
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UGrabConfig> grabConfigDefault; // 0x0A98
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UGrabConfig> grabConfigRift; // 0x0AA0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UGrabConfig> grabConfigQuestLink; // 0x0AA8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UGrabConfig> grabConfigQuestNative; // 0x0AB0
	FDelegateHandle EOSLoginFlowCompleteHandle; // shipping +0xAB8
	FDelegateHandle MothershipLoginFlowCompleteHandle; // shipping +0xAC0
	UPROPERTY()
	TObjectPtr<UGrabConfig> activeGrabConfig; // 0x0AC8
	FDelegateHandle MothershipTokenRequestHandle; // shipping +0xAD0 (only ever removed, never assigned, in shipping)
	uint8 CachedDeviceType = 200; // shipping +0xAD8 (200 = not queried yet; Tick fills it from the OculusXR device type)
	uint8 Pad_0AD9[0x7] = {};
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> InputEnableSpectator; // 0x0AE0
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString PresenceString; // 0x0AE8
	FString VivoxParticipantId; // shipping +0xAF8
	FVRControllerState ControllerState; // shipping +0xB08 (size 0x110)
	uint8 Pad_0C18[0x8] = {};
	TArray<IVRControllerStateListener*> ControllerStateListeners; // shipping +0xC20 (owned; deleted in EndPlay)
	UPROPERTY(BlueprintAssignable)
	FA2OnThrustersStateChanged OnThrustersStateChanged; // 0x0C30

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	AVRPlayerController();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void CalcCamera(float DeltaTime, struct FMinimalViewInfo& OutResult) override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaSeconds) override;

	/** Non-reflected state (offsets from the shipping binary). */
	bool bThrustersOn = false; // shipping +0xC40
	uint8 Pad_0C41[0x7] = {};

	/** shipping: global bool at 0x149C5D2C0 written by Client_SetDevInputsEnabled */
	static bool bDevInputsEnabled;

	/** 0x145510660 ("THROW:" logs, VRPlayerController.cpp:1533-1582). Averages the hand's unpredicted-history samples newer than
	 *  (latest timestamp - TimeFromPast): angular velocity plain average, linear velocity = direction of the (optionally dampened)
	 *  average scaled to the largest sample speed. Outputs are zeroed first. Callers: AVRPawn IsHandPaddling/IsHandCarving/
	 *  IsHandMovingAlongSurface (0.002f, bApplyDampening false), UGrabComponent 0x1454a8f10 (throw on release). */
	void GetThrowVelocity(double TimeFromPast, bool bLeftHand, bool bApplyDampening, FVector& OutLinearVelocity, FVector& OutAngularVelocity);

	/** 0x145510350: finite difference of the two newest unpredicted-history samples of one hand
	 *  ((newest - previous) velocities / dt); ZeroVector for both when dt <= 1e-8 or either timestamp <= 0.
	 *  Callers: AVRPawn IsHandPaddling, IsHandMovingAlongSurface. */
	void GetHandAcceleration(bool bLeftHand, FVector& OutLinearAcceleration, FVector& OutAngularAcceleration);

protected:
	/** 0x145510F50: bound to UA2AuthSubsystem::OnEOSLoginFlowComplete */
	void HandleEOSLoginFlowComplete(bool bWasSuccess, const FString& Error);
	/** 0x145511070: bound to UA2AuthSubsystem::OnMothershipLoginFlowComplete */
	void HandleMothershipLoginFlowComplete(bool bWasSuccess, const FString& Error);
	/** 0x145511BA0: body of Client_RequestMothershipToken; re-binds itself to OnMothershipLoginFlowComplete when not logged in yet */
	void HandleMothershipTokenRequest(bool bWasSuccess, const FString& Error);
	/** 0x145510030: "Focusing game window" (VRPlayerController.cpp:324) */
	void FocusGameWindow();

	/** binary vtable slot 455 (0x145512290); the decomp header calls it CleanupGameViewport (layout shifted by +5). */
	virtual void SetupInputComponent() override;
	/** 0x1455115F0: picks the grab config for the detected Oculus device type ("Found oculus headset type!", VRPlayerController.cpp:1854). */
	void SelectGrabConfigForDevice();
	/** 0x145513730: samples the motion-controller tracking for one hand into History[UnpredictedHistoryIndex]. */
	void UpdateUnpredictedHistory(TArray<FVRUnpredictedHistoryPoint>& History, bool bLeftHand);

public:
	/** shipping 0x14550e790 (called by AVRPawn::OnProperLocalBegin 0x1454F46D0): sends the station-dashboard client key
	 *  (GA2StationDashboardClientKey) to the server through Server_LoginToStationDashboard. */
	void LoginToStationDashboardFromClient();
protected:
	/** 0x1455119A0: response of the station-dashboard LoginWithKey request made by Server_LoginToStationDashboard (VRPlayerController.cpp:1896). */
	void LoginWithKeyResponseHandler(FLoginServerResponse Response);

	/** 0x145510C40: response of A2StationDashboardClient::GetUserRoles; sets the entity role color, dev inputs (Admin) and replicated roles. */
	void GetUserRolesResponseHandler(TArray<FRoleResponse> Roles);

	/** Target of the 2 s one-shot timer set in BeginPlay. Its shipping body is empty (folded into a shared empty function), so the
	 *  original name is unknown. */
	void BeginPlayTimerCallback();

	/** 0x14550F6C0: bound to InputEnableSpectator (Triggered); also called from BeginPlay. */
	void EnableSpectatorMode();

	// EnhancedInput handlers bound in SetupInputComponent (FEnhancedInputActionHandlerValueSignature).
	void OnLeftThumbsUpStarted(const FInputActionValue& Value);     // 0x1455117A0
	void OnLeftThumbsUpCompleted(const FInputActionValue& Value);   // 0x145511990
	void OnRightThumbsUpStarted(const FInputActionValue& Value);    // 0x145511CE0
	void OnRightThumbsUpCompleted(const FInputActionValue& Value);  // 0x145511ED0
	void OnLeftPointStarted(const FInputActionValue& Value);        // 0x145511790
	void OnLeftPointCompleted(const FInputActionValue& Value);      // 0x145511980
	void OnRightPointStarted(const FInputActionValue& Value);       // 0x145511CD0
	void OnRightPointCompleted(const FInputActionValue& Value);     // 0x145511EC0
	void OnATouchStarted(const FInputActionValue& Value);           // 0x14550E770
	void OnATouchCompleted(const FInputActionValue& Value);         // 0x14550E780
	void OnBTouchStarted(const FInputActionValue& Value);           // 0x14550E830
	void OnBTouchCompleted(const FInputActionValue& Value);         // 0x14550E840
	void OnXTouchStarted(const FInputActionValue& Value);           // 0x145515130
	void OnXTouchCompleted(const FInputActionValue& Value);         // 0x145515140
	void OnYTouchStarted(const FInputActionValue& Value);           // 0x145515150
	void OnYTouchCompleted(const FInputActionValue& Value);         // 0x145515160
	void OnLeftThrusterStarted(const FInputActionValue& Value);     // 0x145511810
	void OnLeftThrusterCompleted(const FInputActionValue& Value);   // 0x145511890
	void OnRightThrusterStarted(const FInputActionValue& Value);    // 0x145511D50
	void OnRightThrusterCompleted(const FInputActionValue& Value);  // 0x145511DD0
	void OnBigBoosterStarted(const FInputActionValue& Value);       // 0x14550F0F0
	void OnBigBoosterCompleted(const FInputActionValue& Value);     // 0x14550F100
	void OnBrakeStarted(const FInputActionValue& Value);            // 0x14550F110
	void OnBrakeCompleted(const FInputActionValue& Value);          // 0x14550F120
	void OnLeftTriggerTriggered(const FInputActionValue& Value);    // 0x145511920
	void OnLeftTriggerCompleted(const FInputActionValue& Value);    // 0x145511960
	void OnRightTriggerTriggered(const FInputActionValue& Value);   // 0x145511E60
	void OnRightTriggerCompleted(const FInputActionValue& Value);   // 0x145511EA0
	void OnLeftGripTriggered(const FInputActionValue& Value);       // 0x1455117B0
	void OnLeftGripCompleted(const FInputActionValue& Value);       // 0x1455117F0
	void OnRightGripTriggered(const FInputActionValue& Value);      // 0x145511CF0
	void OnRightGripCompleted(const FInputActionValue& Value);      // 0x145511D30
	void OnTurnTriggered(const FInputActionValue& Value);           // 0x145514AB0
	void OnTurnCompleted(const FInputActionValue& Value);           // 0x145514B20
	void OnTurnLeftHandTriggered(const FInputActionValue& Value);   // 0x145514AE0
	void OnTurnLeftHandCompleted(const FInputActionValue& Value);   // 0x145514B10

public:

	UFUNCTION(Server, Reliable)
	void Server_LoginToStationDashboard(const FString& ClientAPIKey); // thunk 0x14537eac0
	UFUNCTION(Client, Reliable)
	void Client_RequestMothershipToken(); // thunk 0x14537e6a0
	UFUNCTION(Server, Reliable)
	void Server_ValidateMothershipToken(const FString& NewMothershipId, const FString& NewMothershipToken); // thunk 0x14537ecd0
	UFUNCTION(Server, Reliable)
	void Server_SetVivoxParticipantID(const FString& ParticipantID); // thunk 0x14537ec30
	UFUNCTION()
	FVector GetCameraForwardVector() const; // thunk 0x14537e880
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetThrustersOn() const; // thunk 0x14537e8d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void OverrideGrabConfigThrowHistoryMaxTime(float time); // thunk 0x14537ea30
	UFUNCTION(Client, Reliable)
	void Client_OwningConnectionInteraction(UObject* Object, const uint8 Argument); // thunk 0x14537e5d0
	UFUNCTION(Server, Reliable)
	void Server_OwningConnectionInteraction(UObject* Object, const uint8 Argument); // thunk 0x14537eb60
	UFUNCTION(Client, Reliable)
	void Client_SetDevInputsEnabled(bool bEnable); // thunk 0x14537e6c0
	UFUNCTION(Client, Reliable)
	void Client_SetRoles(const TArray<FRoleResponse>& Roles); // thunk 0x14537e750
};
