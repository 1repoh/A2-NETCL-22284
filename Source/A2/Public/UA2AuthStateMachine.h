// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2AuthStateMachine.generated.h"

/** A state of a UA2AuthStateMachine (heap objects held by TSharedPtr; the subclasses' Initialize builds and links them). Slot 0 is the
 *  state's entry point (Begin 0x145416800 calls it on the initial state); +0x28 is set while the state's async step is running.
 *  Names INFERRED. */
class A2_API FA2AuthState
{
public:
	virtual void Enter() = 0;     // vtable slot 0
	virtual ~FA2AuthState() {}
	bool bInProgress = false;     // shipping +0x28 (UA2AuthSubsystem::Login refuses to start a machine whose initial state has it set)
};

// shipping size 0x80
UCLASS(Blueprintable, BlueprintType, Abstract)
class A2_API UA2AuthStateMachine : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// ---- Non-reflected framework (base ctor 0x1452dc200 zero-inits +0x30..+0x78, +0x40 = 2). Names INFERRED. ----
	/** +0x30: broadcast when the machine finishes (bSuccess, Error). UA2AuthSubsystem binds its completion handlers here. */
	TMulticastDelegate<void(bool, const FString&)> OnStateMachineComplete;
	TSharedPtr<FA2AuthState> InitialState; // +0x48
	TSharedPtr<FA2AuthState> CurrentState; // +0x58
	FString MachineName;                   // +0x68 (log name, e.g. "EOS Auth State Machine")
	bool bFinished = false;                // +0x78

	/** 0x145416800: enters the initial state; logs and does nothing when the machine is not at its initial state or has no state. */
	void Begin();
	/** 0x14543c7f0: CurrentState = InitialState, bFinished = false. */
	void Reset();
	/** Inlined in UA2AuthSubsystem::Login 0x145432130 (and its platform step 0x145432750): at the initial state and not in progress. */
	bool CanBegin() const { return CurrentState == InitialState && CurrentState.IsValid() && !CurrentState->bInProgress; }
};
