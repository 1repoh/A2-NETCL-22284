// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ReplicationGraph.h"
#include "UA2ReplicationGraphNode_AlwaysRelevant_ForConnection.generated.h"


// shipping size 0x350
UCLASS(Blueprintable, BlueprintType, Transient)
class A2_API UA2ReplicationGraphNode_AlwaysRelevant_ForConnection : public UReplicationGraphNode_AlwaysRelevant_ForConnection
{
	GENERATED_BODY()

public:

	// engine pure virtuals (bodies to reconstruct)
	virtual void NotifyAddNetworkActor(const FNewReplicatedActorInfo& Actor ) override;
	virtual bool NotifyRemoveNetworkActor(const FNewReplicatedActorInfo& Actor, bool bWarnIfNotFound=true) override;
	virtual bool NotifyActorRenamed(const FRenamedReplicatedActorInfo& Actor, bool bWarnIfNotFound=true) override;
	virtual void GatherActorListsForConnection(const FConnectionGatherActorListParameters& Params) override;

	// Non-reflected, shipping +0x140 (ctor 0x1452f3de0 default-inits it: inline data +0x140, Num +0x348, Max 64 at +0x34C; class
	// ends at 0x350). Name from Epic's ShooterGame node of the same shape (its graph map AlwaysRelevantStreamingLevelActors is
	// UA2ReplicationGraph +0x5B8). Asserted in the .cpp.
	TArray<FName, TInlineAllocator<64>> AlwaysRelevantStreamingLevelsNeedingReplication;

	// Bound by UA2ReplicationGraph::InitConnectionGraphNodes 0x145372480 to the connection's OnClientVisibleLevelNameAdd / Remove.
	void OnClientLevelVisibilityAdd(FName LevelName, UWorld* StreamingWorld); // 0x1453743a0
	void OnClientLevelVisibilityRemove(FName LevelName);                     // 0x145374400
};
