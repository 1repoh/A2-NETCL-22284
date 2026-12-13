// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AALevelEditor_MinimalTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "ULevelEditorMinimalSubsystem.generated.h"

class ALevelEditorPawn;
class APawn;
class ULevelEditorConfiguration;

// shipping size 0x138
UCLASS(Blueprintable, BlueprintType)
class AALEVELEDITOR_MINIMAL_API ULevelEditorMinimalSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// Non-reflected native multicast delegates (shipping +0x30..+0x88, before the UPROPERTYs). None is bound in shipping C++;
	// the broadcasts are in ALevelEditorPawn. Names are inferred from those broadcast sites.
	// +0x30: only constructed/destroyed (ctor 0x1452d5970, dtor 0x1452d5a70); no broadcast or bind exists in shipping, so the
	// signature cannot be observed. Declared as a simple multicast delegate for the layout.
	FSimpleMulticastDelegate OnDelegate30; // shipping +0x30
	// +0x48: Broadcast() in ALevelEditorPawn::SetupPlayerInputComponent 0x1452d8040 (0x1452d8194), once the local input is set up.
	FSimpleMulticastDelegate OnLevelEditorInputSetup; // shipping +0x48
	// +0x60: inlined Broadcast(static_cast<I*>(EditorPawn)) in ALevelEditorPawn 0x1452d76c0, when the pawn first enters.
	// The parameter is ALevelEditorPawn's native (non-UINTERFACE) base at +0x320 (vtable 0x148465118, see the NOTE in ULevelEditorMinimalSubsystem.cpp),
	//   which is not declared (it would change ALevelEditorPawn's reflected layout); APawn* stands in for the pointer parameter.
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnLevelEditorPawnStarted, APawn*);
	FOnLevelEditorPawnStarted OnLevelEditorPawnStarted; // shipping +0x60
	// +0x78: Broadcast() in ALevelEditorPawn::EndPlay 0x1452d7500 (0x1452d7532), when the pawn had entered.
	FSimpleMulticastDelegate OnLevelEditorPawnEnded; // shipping +0x78

	UPROPERTY()
	TObjectPtr<ULevelEditorConfiguration> MainConfiguration; // 0x0090
	UPROPERTY()
	TMap<TObjectPtr<APawn>, TObjectPtr<ALevelEditorPawn>> PlayersInLevelEditor; // 0x0098
	UPROPERTY()
	TMap<TObjectPtr<ALevelEditorPawn>, TObjectPtr<APawn>> Inverse_PlayersInLevelEditor; // 0x00E8

	// Non-virtual helpers (names inferred from behaviour).
	void RegisterPlayer(APawn* Pawn, ALevelEditorPawn* EditorPawn);   // 0x1452d6b90
	void UnregisterPawn(APawn* Pawn);                                  // 0x1452d6c40
	void UnregisterLevelEditorPawn(ALevelEditorPawn* EditorPawn);      // 0x1452d6d70
};
