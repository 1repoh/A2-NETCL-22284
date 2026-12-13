// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2AuthSubsystem.generated.h"


// shipping size 0x178
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2AuthSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDisplayNameChangedForBlueprintDelegate, const FString&, NewName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPlatformLoginFlowCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FMothershipLoginFlowCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FEOSLoginFlowCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	UPROPERTY(BlueprintAssignable)
	FEOSLoginFlowCompleteForBlueprintDelegate A2EOSLoginFlowCompleteForBlueprint; // 0x0030
	UPROPERTY(BlueprintAssignable)
	FMothershipLoginFlowCompleteForBlueprintDelegate A2MothershipLoginFlowCompleteForBlueprint; // 0x0058
	UPROPERTY(BlueprintAssignable)
	FPlatformLoginFlowCompleteForBlueprintDelegate A2PlatformLoginFlowCompleteForBlueprint; // 0x0080
	UPROPERTY(BlueprintAssignable)
	FDisplayNameChangedForBlueprintDelegate A2DisplayNameChangedForBlueprint; // 0x00C0
	// Native (non-reflected) counterparts of the blueprint delegates. In shipping each one directly follows its dynamic
	// delegate (TMulticastDelegate = 0x18 bytes). AVRPlayerController binds +0x40 and +0x68 with AddUObject(bool, const FString&).
	DECLARE_MULTICAST_DELEGATE_TwoParams(FA2LoginFlowCompleteDelegate, bool /*bWasSuccess*/, const FString& /*Error*/);
	FA2LoginFlowCompleteDelegate OnEOSLoginFlowComplete; // shipping +0x40
	FA2LoginFlowCompleteDelegate OnMothershipLoginFlowComplete; // shipping +0x68
	FA2LoginFlowCompleteDelegate OnPlatformLoginFlowComplete; // shipping +0x90 (inferred from the layout pattern; unverified)
	DECLARE_MULTICAST_DELEGATE_OneParam(FA2DisplayNameChangedDelegate, const FString& /*NewName*/);
	FA2DisplayNameChangedDelegate OnDisplayNameChanged; // shipping +0xA8 (broadcast by A2ChangeDisplayName before the BP delegate)
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString MothershipId; // 0x00D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString MothershipToken; // 0x00E0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PlatformAccountId; // 0x00F0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0100
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DashboardOculusNonce; // 0x0110
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString EOSAccountId; // 0x0120
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FString> PlayerTags; // 0x0130

	UFUNCTION(BlueprintCallable, Category="A2")
	void A2ChangeDisplayName(const FString& NewDisplayName); // thunk 0x1452ddff0
	UFUNCTION(BlueprintCallable, Category="A2")
	FString A2GetDisplayName(); // thunk 0x1452de090
	UFUNCTION(BlueprintCallable, Category="A2")
	FString A2GetEOSAccountId(); // thunk 0x1452de110
	UFUNCTION(BlueprintCallable, Category="A2")
	bool A2IsEOSLoggedIn(); // thunk 0x1452de190
	UFUNCTION(BlueprintCallable, Category="A2")
	bool A2IsMothershipLoggedIn(); // thunk 0x1452de1c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void Login(); // thunk 0x1452df1a0

	// Non-reflected state (shipping offsets)
	FDelegateHandle EOSStateMachineCompleteHandle; // shipping +0x140
	FDelegateHandle MothershipStateMachineCompleteHandle; // shipping +0x148
	bool bEOSLoggedIn = false; // shipping +0x173 (A2IsEOSLoggedIn)
	bool bMothershipLoggedIn = false; // shipping +0x174 (A2IsMothershipLoggedIn)
	bool bPlatformLoginDone = false; // shipping +0x175 (Login() runs the platform step 0x145432750 while false)
	FDelegateHandle DashboardStateMachineCompleteHandle; // shipping +0x150 (StartDashboardLogin 0x145432750)
	bool bOnlineSubsystemCallbacksBound = false; // shipping +0x171 (BindOnlineSubsystemCallbacks 0x14542cef0). Name INFERRED.
	void BindOnlineSubsystemCallbacks(); // 0x14542cef0
	void StartDashboardLogin();          // 0x145432750
	void HandleEOSStateMachineComplete(bool bSuccess, const FString& Error);        // 0x145428e90
	void HandleMothershipStateMachineComplete(bool bSuccess, const FString& Error); // 0x14542b3f0
	void HandleDashboardStateMachineComplete(bool bSuccess, const FString& Error);  // 0x145428a30
};
