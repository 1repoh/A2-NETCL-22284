// @reconstructed
// NOTE: BeginPlay (slot 114, 0x14545b730) and EndPlay (slot 115, 0x145461cc0) from the vtable; bSubscribedReplaySettings is shipping +0x298.
#include "AInstantReplaySubsystemBridge.h"
#include "UA2ReplaySystem.h"
#include "UInstantReplaySubsystem.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetworkedVariable.h"
#include "U_Interface_NetVarSystem.h"
#include "Engine/World.h"

// slot 114, 0x14545b730: Super; once the world's NetVars system exists, the instant replay subsystem is looked up (0x145450c40, result
// unused) and the replay system is subscribed to config.serverReplaySettings.enableServerReplays (0x1454524d0: objects and the bool leaf
// created when missing; listener 0x145471380; the returned handle is discarded), then the subscription is remembered (+0x298).
void AInstantReplaySubsystemBridge::BeginPlay()
{
	Super::BeginPlay();
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x1446c4960, +0x58
	if (NetVarSystem == nullptr)
	{
		return;
	}
	GetWorld()->GetSubsystem<UInstantReplaySubsystem>();
	UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>(); // 0x145358580
	UNetVarSystem* ReplayNetVars = UNetVarsManager::Get(ReplaySystem->GetWorld())->netVarSystem;
	static const FName NAME_Config(TEXT("config"));
	static const FName NAME_ServerReplaySettings(TEXT("serverReplaySettings"));
	static const FName NAME_EnableServerReplays(TEXT("enableServerReplays"));
	const FNetVarRef Settings = FNetVarRef::FindOrAddObject(ReplayNetVars->GetRootRef(), NAME_Config, NAME_ServerReplaySettings);
	const FNetVarRef Enable = FNetVarRef::FindOrAddLeaf<FNetworkedBool>(Settings, NAME_EnableServerReplays); // 0x1446a0a80
	ReplayNetVars->SubscriptionManager->Subscribe(Enable, ReplaySystem, &UA2ReplaySystem::OnServerReplaySettingsChanged);
	bSubscribedReplaySettings = true;
}

// slot 115, 0x145461cc0: Super; unless quitting, a subscribed bridge drops every NetVars subscription of the replay system
// (UnregisterAll 0x14467be90 on the system's registry +0x80).
void AInstantReplaySubsystemBridge::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (EndPlayReason != EEndPlayReason::Quit && bSubscribedReplaySettings)
	{
		UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>();
		if (ReplaySystem->GetWorld() != nullptr) // vtable +0x188
		{
			if (UNetVarSystem* NetVarSystem = UNetVarsManager::Get(ReplaySystem->GetWorld())->netVarSystem)
			{
				NetVarSystem->SubscriptionRegistry->UnregisterAll(ReplaySystem);
			}
		}
	}
}

// ctor 0x145454630 (shipping; AActor() first)
AInstantReplaySubsystemBridge::AInstantReplaySubsystemBridge()
{
	PrimaryActorTick.bCanEverTick = false; // byte +0x3A &= ~2
	bReplicates = true;                    // byte +0x63 |= 8
	bAlwaysRelevant = true;                // byte +0x60 |= 8
}
