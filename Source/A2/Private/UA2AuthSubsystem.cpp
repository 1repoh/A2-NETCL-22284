// @reconstructed
// NOTE: All 6 UFUNCTIONs reconstructed. Login() starts the EOS and Mothership auth state machines (with the real log strings,
// NOTE:   A2AuthSubsystem.cpp:74/90/100/116, LogA2AuthSubsystem) and then the platform step. The state-machine API calls and the
// NOTE:   platform step 0x145432750 (likely the Meta platform/entitlement flow; must be reconstructed faithfully, never bypassed)
// NOTE:   are TODO(ida). Also left: Initialize/Deinitialize and the completion handlers 0x145428E90 / 0x14542B3F0.
// NOTE: Findings: sub_140FDA410 = TMulticastDelegate<void(const FString&)>::Broadcast; sub_145407FF0/sub_145407F70 =
// NOTE:   GameInstance->GetSubsystem<UA2EOSAuthStateMachine/UA2AMothershipAuthStateMachine>(); sub_143F810D0 = GetGameInstance().
#include "UA2AuthSubsystem.h"
#include "UA2EOSAuthStateMachine.h"
#include "UA2AMothershipAuthStateMachine.h"
#include "Engine/GameInstance.h"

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

	// TODO(ida 0x14542CEF0): called first with no args (state reset / prerequisite)

	if (!bEOSLoggedIn)
	{
		if (UA2EOSAuthStateMachine* StateMachine = GetGameInstance()->GetSubsystem<UA2EOSAuthStateMachine>())
		{
			// TODO(ida 0x14543C7F0): if the state machine's "finished" flag (+0x78) is set, it is reset first.
			// TODO(ida 0x145432130): if the state machine isn't idle (current state != initial state or initial state busy):
			//   UE_LOG(LogA2AuthSubsystem, Warning, TEXT("Tried to start EOS state machine but couldn't. There may be an auth-in-progress or there may be another issue"));
			// else: EOSStateMachineCompleteHandle = StateMachine-><OnComplete (+0x30)>.AddUObject(this, <0x145428E90>);
			//       StateMachine-><Start>() (0x145416800)
		}
		else
		{
			UE_LOG(LogA2AuthSubsystem, Error, TEXT("Could get EOS state machine, this is a code bug"));
		}
	}

	if (!bMothershipLoggedIn)
	{
		if (UA2AMothershipAuthStateMachine* StateMachine = GetGameInstance()->GetSubsystem<UA2AMothershipAuthStateMachine>())
		{
			// TODO(ida 0x145432130): same pattern as above:
			//   UE_LOG(LogA2AuthSubsystem, Warning, TEXT("Tried to start Mothership state machine but couldn't. There may be an auth-in-progress or there may be another issue"));
			// else: MothershipStateMachineCompleteHandle = <OnComplete>.AddUObject(this, <0x14542B3F0>); <Start>()
		}
		else
		{
			UE_LOG(LogA2AuthSubsystem, Error, TEXT("Could get Mothership state machine, this is a code bug"));
		}
	}

	if (!bPlatformLoginDone)
	{
		// TODO(ida 0x145432750): platform login step (reconstruct faithfully; do not bypass any entitlement check in it).
	}
}
