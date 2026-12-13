// @reconstructed
// NOTE: Abstract base. ctor 0x1452dc200 zero-inits the framework members (+0x30 completion delegate, +0x48 initial / +0x58 current state,
// NOTE:   +0x68 name, +0x78 finished). ShouldCreateSubsystem returns true; Initialize/Deinitialize are not overridden here.
// NOTE: Slot 78 (approximate name GetFunctionCallspace) forwards to a global object (qword_149A35970), most likely the inherited
// NOTE:   engine implementation.
#include "UA2AuthStateMachine.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2AuthStateMachine, Log, All); // byte 0x149c5ca40

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2AuthStateMachine, OnStateMachineComplete) == 0x30, "UA2AuthStateMachine +0x30");
static_assert(STRUCT_OFFSET(UA2AuthStateMachine, InitialState) == 0x48, "UA2AuthStateMachine +0x48");
static_assert(STRUCT_OFFSET(UA2AuthStateMachine, CurrentState) == 0x58, "UA2AuthStateMachine +0x58");
static_assert(STRUCT_OFFSET(UA2AuthStateMachine, MachineName) == 0x68, "UA2AuthStateMachine +0x68");
static_assert(STRUCT_OFFSET(UA2AuthStateMachine, bFinished) == 0x78, "UA2AuthStateMachine +0x78");
static_assert(sizeof(UA2AuthStateMachine) == 0x80, "UA2AuthStateMachine size 0x80");
#endif

// 0x145416800
void UA2AuthStateMachine::Begin()
{
	if (CurrentState == InitialState)
	{
		if (CurrentState.IsValid())
		{
			UE_LOG(LogA2AuthStateMachine, Log, TEXT("Starting %s"), *MachineName);
			CurrentState->Enter(); // vtable slot 0
			return;
		}
	}
	else if (CurrentState.IsValid())
	{
		UE_LOG(LogA2AuthStateMachine, Error, TEXT("Tried to Begin %s but the state machine was already in-progress. If you intended to rerun a state machine, call Reset first!"), *MachineName);
		return;
	}
	UE_LOG(LogA2AuthStateMachine, Error, TEXT("Tried to Begin %s but the first state was null! This is likely a code bug."), *MachineName);
}

// 0x14543c7f0
void UA2AuthStateMachine::Reset()
{
	UE_LOG(LogA2AuthStateMachine, Log, TEXT("Resetting %s"), *MachineName);
	CurrentState = InitialState;
	bFinished = false;
}
