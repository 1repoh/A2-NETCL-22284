// @reconstructed
// NOTE: All 6 UFUNCTIONs reconstructed. Login 0x145432130 drives the EOS / Mothership / station-dashboard auth state machines through
// NOTE:   the UA2AuthStateMachine framework (completion delegate +0x30, Begin 0x145416800, Reset 0x14543c7f0); completion handlers
// NOTE:   0x145428e90 / 0x14542b3f0 / 0x145428a30 copy the results. 0x14542cef0's EOS / MOTHERSHIP online-subsystem binding is TODO(mothership).
// NOTE: Findings: sub_140FDA410 = TMulticastDelegate<void(const FString&)>::Broadcast; sub_145407FF0/sub_145407F70/0x1454080f0 =
// NOTE:   GameInstance->GetSubsystem<UA2EOSAuthStateMachine/UA2AMothershipAuthStateMachine/UA2StationDashboardAuthStateMachine>().
#include "UA2AuthSubsystem.h"
#include "UA2EOSAuthStateMachine.h"
#include "UA2AMothershipAuthStateMachine.h"
#include "Engine/GameInstance.h"
#include "UA2StationDashboardAuthStateMachine.h"
#include "AVRPlayerController.h"
#include "Engine/World.h"
#include "OnlineSubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2AuthSubsystem, Log, All);

// native thunk 0x1452ddff0, impl 0x145412b70
void UA2AuthSubsystem::A2ChangeDisplayName(const FString& NewDisplayName)
{
	DisplayName = NewDisplayName;
	OnDisplayNameChanged.Broadcast(DisplayName);
	A2DisplayNameChangedForBlueprint.Broadcast(DisplayName);
}

// native thunk 0x1452de090, impl 0x145412bc0
FString UA2AuthSubsystem::A2GetDisplayName()
{
	return DisplayName;
}

// native thunk 0x1452de110, impl 0x145412bf0
FString UA2AuthSubsystem::A2GetEOSAccountId()
{
	return EOSAccountId;
}

// native thunk 0x1452de190, impl 0x145412c20
bool UA2AuthSubsystem::A2IsEOSLoggedIn()
{
	return bEOSLoggedIn;
}

// native thunk 0x1452de1c0, impl 0x141192990
bool UA2AuthSubsystem::A2IsMothershipLoggedIn()
{
	return bMothershipLoggedIn;
}

// native thunk 0x1452df1a0, impl 0x145432130
void UA2AuthSubsystem::Login()
{
	if (bEOSLoggedIn && bMothershipLoggedIn)
	{
		return;
	}

	BindOnlineSubsystemCallbacks(); // 0x14542cef0

	if (!bEOSLoggedIn)
	{
		if (UA2EOSAuthStateMachine* StateMachine = GetGameInstance()->GetSubsystem<UA2EOSAuthStateMachine>()) // 0x145407ff0
		{
			if (StateMachine->bFinished) // +0x78
			{
				StateMachine->Reset(); // 0x14543c7f0
			}
			if (StateMachine->CanBegin())
			{
				EOSStateMachineCompleteHandle = StateMachine->OnStateMachineComplete.AddUObject(this, &UA2AuthSubsystem::HandleEOSStateMachineComplete); // +0x30, 0x145428e90
				StateMachine->Begin(); // 0x145416800
			}
			else
			{
				UE_LOG(LogA2AuthSubsystem, Warning, TEXT("Tried to start EOS state machine but couldn't. There may be an auth-in-progress or there may be another issue"));
			}
		}
		else
		{
			UE_LOG(LogA2AuthSubsystem, Error, TEXT("Could get EOS state machine, this is a code bug"));
		}
	}

	if (!bMothershipLoggedIn)
	{
		if (UA2AMothershipAuthStateMachine* StateMachine = GetGameInstance()->GetSubsystem<UA2AMothershipAuthStateMachine>()) // 0x145407f70
		{
			if (StateMachine->bFinished)
			{
				StateMachine->Reset();
			}
			if (StateMachine->CanBegin())
			{
				MothershipStateMachineCompleteHandle = StateMachine->OnStateMachineComplete.AddUObject(this, &UA2AuthSubsystem::HandleMothershipStateMachineComplete); // 0x14542b3f0
				StateMachine->Begin();
			}
			else
			{
				UE_LOG(LogA2AuthSubsystem, Warning, TEXT("Tried to start Mothership state machine but couldn't. There may be an auth-in-progress or there may be another issue"));
			}
		}
		else
		{
			UE_LOG(LogA2AuthSubsystem, Error, TEXT("Could get Mothership state machine, this is a code bug"));
		}
	}

	if (!bPlatformLoginDone) // +0x175
	{
		StartDashboardLogin(); // 0x145432750
	}
}

// 0x14542cef0 (once: +0x171)
void UA2AuthSubsystem::BindOnlineSubsystemCallbacks()
{
	if (bOnlineSubsystemCallbacksBound)
	{
		return;
	}
	// NOTE: shipping first calls GetGameInstance()->GetSubsystem<UOvrPlatformSubsystem>()->StartMessagePump() (Meta OVRPlatform plugin,
	// not in this project).
	// TODO(mothership 0x14542cef0): shipping then fetches the "EOS" and "MOTHERSHIP" online subsystems (FOnlineSubsystemModule "OnlineSubsystem", vtable +0x50
	// GetOnlineSubsystem(Name)) and binds a this-capturing delegate (instances 0x148567b80 / 0x148567be8) into a slot at +0xD8 of each
	// (an A2 addition to those subsystem classes), setting +0x171 only when both exist; otherwise it logs "Could not get EOS subsystem--is
	// there something off with initialization?" / "Could not get Mothership subsystem--...". Needs the OnlineSubsystemMothership client (and
	// the A2-modified EOS one) and the delegate type of their +0xD8 slot; until then +0x171 stays false. Raw-lambda Execute bodies: read
	// slot 11 of the instance vtables 0x148567b80 / 0x148567be8.
	if (IOnlineSubsystem::Get(FName(TEXT("EOS"))) == nullptr)
	{
		UE_LOG(LogA2AuthSubsystem, Log, TEXT("Could not get EOS subsystem--is there something off with initialization?"));
		return;
	}
	if (IOnlineSubsystem::Get(FName(TEXT("MOTHERSHIP"))) == nullptr)
	{
		UE_LOG(LogA2AuthSubsystem, Log, TEXT("Could not get Mothership subsystem--is there something off with initialization?"));
	}
}

// 0x145432750: the platform (station dashboard) login step.
void UA2AuthSubsystem::StartDashboardLogin()
{
	UA2StationDashboardAuthStateMachine* StateMachine = GetGameInstance()->GetSubsystem<UA2StationDashboardAuthStateMachine>(); // 0x1454080f0
	if (StateMachine == nullptr)
	{
		UE_LOG(LogA2AuthSubsystem, Error, TEXT("Could not get Dashboard state machine, this is a code bug"));
		return;
	}
	if (StateMachine->bFinished)
	{
		StateMachine->Reset();
	}
	if (StateMachine->CanBegin())
	{
		DashboardStateMachineCompleteHandle = StateMachine->OnStateMachineComplete.AddUObject(this, &UA2AuthSubsystem::HandleDashboardStateMachineComplete); // +0x150, 0x145428a30
		StateMachine->Begin();
	}
	else
	{
		UE_LOG(LogA2AuthSubsystem, Warning, TEXT("Tried to start Dashboard state machine but couldn't. There may be an auth-in-progress or there may be another issue"));
	}
}

// 0x145428e90
void UA2AuthSubsystem::HandleEOSStateMachineComplete(bool bSuccess, const FString& Error)
{
	if (bSuccess)
	{
		UA2EOSAuthStateMachine* StateMachine = GetGameInstance()->GetSubsystem<UA2EOSAuthStateMachine>();
		if (StateMachine == nullptr)
		{
			UE_LOG(LogA2AuthSubsystem, Error, TEXT("Could get EOS state machine, this is a code bug"));
			return;
		}
		if (EOSStateMachineCompleteHandle.IsValid()) // +0x140
		{
			StateMachine->OnStateMachineComplete.Remove(EOSStateMachineCompleteHandle);
		}
		EOSAccountId = StateMachine->EOSAccountId; // +0x120 <- +0xB0
		bEOSLoggedIn = true;
	}
	else
	{
		UE_LOG(LogA2AuthSubsystem, Error, TEXT("EOS auth failed %s"), *Error);
	}
	OnEOSLoginFlowComplete.Broadcast(bSuccess, Error);                 // +0x40
	A2EOSLoginFlowCompleteForBlueprint.Broadcast(bSuccess, Error);     // +0x30
	UE_LOG(LogA2AuthSubsystem, Log, TEXT("EOS ID %s"), *EOSAccountId);
}

// 0x14542b3f0
void UA2AuthSubsystem::HandleMothershipStateMachineComplete(bool bSuccess, const FString& Error)
{
	if (bSuccess)
	{
		UA2AMothershipAuthStateMachine* StateMachine = GetGameInstance()->GetSubsystem<UA2AMothershipAuthStateMachine>();
		if (StateMachine == nullptr)
		{
			UE_LOG(LogA2AuthSubsystem, Error, TEXT("Could get Mothership state machine, this is a code bug"));
			return;
		}
		if (MothershipStateMachineCompleteHandle.IsValid()) // +0x148
		{
			StateMachine->OnStateMachineComplete.Remove(MothershipStateMachineCompleteHandle);
		}
		MothershipId = StateMachine->MothershipId;       // +0xD0 <- +0xD0
		MothershipToken = StateMachine->MothershipToken; // +0xE0 <- +0xE0
		PlayerTags = StateMachine->PlayerTags;           // +0x130 <- +0xF0
		bMothershipLoggedIn = true;
		DisplayName = StateMachine->DisplayName;         // +0x100 <- +0x90
		OnDisplayNameChanged.Broadcast(DisplayName);     // +0xA8
		A2DisplayNameChangedForBlueprint.Broadcast(DisplayName); // +0xC0
		PlatformAccountId = StateMachine->PlatformAccountId; // +0xF0 <- +0x80
	}
	else
	{
		UE_LOG(LogA2AuthSubsystem, Error, TEXT("Mothership auth failed %s"), *Error);
	}
	OnMothershipLoginFlowComplete.Broadcast(bSuccess, Error);             // +0x68
	A2MothershipLoginFlowCompleteForBlueprint.Broadcast(bSuccess, Error); // +0x58
	UE_LOG(LogA2AuthSubsystem, Log, TEXT("Mothership ID %s"), *MothershipId);
}

// 0x145428a30
void UA2AuthSubsystem::HandleDashboardStateMachineComplete(bool bSuccess, const FString& Error)
{
	if (!bSuccess)
	{
		UE_LOG(LogA2AuthSubsystem, Error, TEXT("Dashboard auth failed %s"), *Error);
		return;
	}
	UA2StationDashboardAuthStateMachine* StateMachine = GetGameInstance()->GetSubsystem<UA2StationDashboardAuthStateMachine>();
	if (StateMachine == nullptr)
	{
		UE_LOG(LogA2AuthSubsystem, Error, TEXT("Could get Dashboard state machine, this is a code bug"));
		return;
	}
	if (DashboardStateMachineCompleteHandle.IsValid()) // +0x150
	{
		StateMachine->OnStateMachineComplete.Remove(DashboardStateMachineCompleteHandle);
	}
	UWorld* World = GetWorld(); // vtable +0x188
	if (World == nullptr || World->GetNetMode() != NM_Standalone) // 0x144040990
	{
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController(); // 0x14403b600
		if (PlayerController == nullptr)
		{
			UE_LOG(LogA2AuthSubsystem, Error, TEXT("Could not get player controller"));
		}
		else if (AVRPlayerController* VRPlayerController = Cast<AVRPlayerController>(PlayerController))
		{
			VRPlayerController->LoginToStationDashboardFromClient(); // 0x14550e790
		}
	}
	bPlatformLoginDone = true; // +0x175
}
