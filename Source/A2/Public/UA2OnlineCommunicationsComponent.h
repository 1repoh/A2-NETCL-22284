// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "InputActionValue.h"
#include "UA2OnlineCommunicationsComponent.generated.h"


class IConsoleObject;

// shipping size 0x1A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2OnlineCommunicationsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	bool DrawDebug = false; // 0x00A8

	UFUNCTION(Server, Reliable, WithValidation)
	void RequestVivoxLoginToken(const FString& AccountId); // thunk 0x1452efe00
	UFUNCTION(Client, Reliable)
	void ReceiveVivoxLoginToken(const FString& LoginToken); // thunk 0x1452efca0
	UFUNCTION(Server, Reliable, WithValidation)
	void RequestChannelJoinTokens(const FString& AccountId); // thunk 0x1452efd40
	UFUNCTION(Client, Reliable)
	void ReceiveChannelJoinTokens(const FString& spatialJoinToken, const FString& spatialChannelId, const FString& pTTJoinToken, const FString& pTTChannelId, const FString& echoJoinToken, const FString& echoChannelId); // thunk 0x1452efa40
	UFUNCTION(Server, Reliable)
	void UpdateVivoxPositionalSettings(const int32 AudibleDistnace, const int32 ConversationDistance, const double FadeIntenisty, const int32 FadeModel); // thunk 0x1452f0550
	UFUNCTION(Client, Reliable)
	void ForceVivoxReconnect(); // thunk 0x14401eba0

	UA2OnlineCommunicationsComponent(); // 0x14540dc20 (default ctor via FObjectInitializer::Get)
	virtual void BeginPlay() override; // 0x145418580
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x145421f70
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x145445330

	// Non-reflected members (shipping offsets; names are guesses from use)
	uint8 Pad_00A9[0x7] = {};
	FDelegateHandle LoginStateChangedHandle; // shipping +0xB0 (set when the login token arrives, 0x14543b8a0)
	FDelegateHandle VOIPSubsystemDelegateHandle; // shipping +0xB8 (BeginPlay binds to UA2VOIPSubsystem +0x70; EndPlay removes it)
	uint8 Pad_00C0[0x8] = {};
	bool bLoginTokenReceived = false; // shipping +0xC8
	uint8 Pad_00C9[0x3] = {};
	float UnknownFloatCC = 0.05f; // shipping +0xCC
	float UnknownFloatD0 = 10.f; // shipping +0xD0
	float UnknownFloatD4 = 15.f; // shipping +0xD4
	double LastPositionUpdateTime = 0.0; // shipping +0xD8 (world time of the last positional update; interval UnknownFloatCC). Name INFERRED.
	FVector LastOwnerLocation = FVector::ZeroVector; // shipping +0xE0 (BeginPlay caches the owner root's location)
	FVector LastOwnerForward = FVector::ZeroVector; // shipping +0xF8
	FVector LastOwnerUp = FVector::ZeroVector; // shipping +0x110
	bool bUnknown128 = false; // shipping +0x128 (ForceVivoxReconnect clears it)
	uint8 Pad_0129[0x7] = {};
	FString ChannelIds[3]; // shipping +0x130: spatial, echo, PTT
	FString JoinTokens[3]; // shipping +0x160: spatial, echo, PTT
	class UA2VOIPSubsystem* VOIPSubsystem = nullptr; // shipping +0x190 (game-instance subsystem, cached in BeginPlay)
	IConsoleObject* PositionalSettingsCommand = nullptr; // shipping +0x198: the "a2.ChangeVoipPositionalSettings" command registered in BeginPlay
	                                                    // for the local player controller, unregistered in EndPlay. Name INFERRED.

	/** shipping 0x1454438a0: push-to-talk pressed; bound by AVRPlayerController::SetupInputComponent to inputPTT (Triggered). */
	void StartPushToTalk(const FInputActionValue& Value);
	/** shipping 0x1454221b0: push-to-talk released; bound to inputPTT (Completed). */
	void StopPushToTalk(const FInputActionValue& Value);
};
