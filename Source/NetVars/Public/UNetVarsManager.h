// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UNetVarsManager.generated.h"

class UNetVarSystem;
class UWorld;
class FNetVarConnection;
class UNetVarDataChannel;
class UNetVarsManager;

// (0x1446557b6) The 0x18-byte object InitNetVarSystem allocates and stores at UNetVarsManager +0x90. Name INFERRED.
struct FNetVarsManagerDebugLink
{
	UNetVarsManager* Manager = nullptr; // +0x00
	UNetVarSystem* System = nullptr;    // +0x08
	void* Inspector = nullptr;          // +0x10 the debug inspector made by 0x1446375b0 (not built here, see InitNetVarSystem)
};

// 0x14957CD70: one-shot listeners for the creation of the system of a world, for code that cannot reach the manager yet (filled by the A2
// module, 0x14542e2a0; static dtor 0x1472b0fd0). InitNetVarSystem broadcasts and clears the entry of its world. Name INFERRED.
extern NETVARS_API TMap<UWorld*, TMulticastDelegate<void()>> GNetVarsSystemCreatedByWorld;

// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UNetVarsManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	// DEVIATION D-CODE-2 (CODE_DEVIATIONS.md): access path for UModuleState::InitNetVars 0x1446E89B0, which reads
	// bServerInitialized (+0x50) directly in shipping. May not be how the original source granted access.
	friend class UModuleState;

private:
	// (gm helper #1) Explicit native layout before the reflected member (offsets asserted in UNetVarsManager.cpp). USubsystem ends at +0x30.
	uint8 Pad30[0x38 - 0x30] = {};   // +0x30
public:
	UNetVarsManager(); // ctor 0x144641fb0
	// +0x38 one-shot listeners for the system's creation: InitNetVarSystem broadcasts (0x140fda4b0) then clears (0x1410da9b0) it right after
	// NewObject (0x1446557a4). Bound by USandboxEngine::OnWorldBeginPlay 0x144729180 and UA2NetFilteringSubsystem::Initialize 0x14542ea80.
	// Name INFERRED.
	TMulticastDelegate<void()> OnNetVarSystemCreated;
private:
	bool bServerInitialized = false; // +0x50 (set on the authority path of InitNetVarSystem)
	uint8 Pad51[0x58 - 0x51] = {};   // +0x51

public:
	UPROPERTY()
	TObjectPtr<UNetVarSystem> netVarSystem; // 0x0058

	UFUNCTION(BlueprintCallable, Category="A2")
	void LoadJSONIntoRootObject(const FString& jsonFilePath, bool& bOutSuccess, FString& outInfoMessage); // thunk 0x14467ebf0

	// 0x144664960 (name inferred; bin0 helper #11): OverrideInstance when bHasOverrideInstance is set, else World's game-instance subsystem
	// (World +0x1D8, GetSubsystemInternal 0x143f82d80; no null checks). Inlined copies e.g. at 0x1446ad381 / 0x1453d301f.
	static UNetVarsManager* Get(const UWorld* World);

	// 0x14466a430: returns netVarSystem's ready flag (UNetVarSystem +0x41).
	bool IsNetVarSystemReady() const;

	// 0x144655640: creates the UNetVarSystem for World. bAuthority selects the server path.
	void InitNetVarSystem(UWorld* World, bool bAuthority);

	// 0x144679c40: per-frame NetVars update, called from AAxGameState::Tick. On a client still waiting for its data channel
	// (bPendingDataChannelBind), binds netVarSystem to the UNetVarDataChannel of the first local player's connection; then ticks netVarSystem.
	void TickDataChannel();

	// The client data-channel bind shared by InitNetVarSystem (0x144655a6c) and TickDataChannel (0x144679cd5), inlined in both: a new
	// FNetVarConnection linked both ways with DataChannel, given to the client endpoint (0x144678ca0), then the code-1 request. Name INFERRED.
	void BindDataChannel(UNetVarDataChannel* DataChannel);

private:
	// Globals 0x149C08590 (byte) / 0x149C08598 (pointer), read first by Get 0x144664960 and its inlined copies. pedis refs finds no writer
	// in code. Names inferred. Static members: no effect on the object layout.
	static bool bHasOverrideInstance;
	static UNetVarsManager* OverrideInstance;

	bool bPendingDataChannelBind = false; // +0x60 (client: data channel not bound yet; cleared by TickDataChannel / InitNetVarSystem's client path)
	uint8 Pad61[0x78 - 0x61] = {};        // +0x61

public:
	// +0x78 player connections created before netVarSystem existed (AA2GameModeBase::PostLogin 0x1453f22f4); InitNetVarSystem's authority
	// path hands them to the server endpoint and empties the array (0x1446558d7).
	TArray<FNetVarConnection*> PendingConnections;

private:
	uint8 Pad88[0x90 - 0x88] = {};        // +0x88
	FNetVarsManagerDebugLink* DebugLink = nullptr; // +0x90 (0x1446557b6; owner/free not seen in the manager code)
};
