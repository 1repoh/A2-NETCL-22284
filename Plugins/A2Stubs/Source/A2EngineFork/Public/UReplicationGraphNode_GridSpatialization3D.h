// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2EngineForkTypes.h"
#include "ReplicationGraph.h"
#include "UReplicationGraphNode_GridSpatialization3D.generated.h"


// shipping size 0x270
UCLASS(Blueprintable, BlueprintType, Transient)
class A2ENGINEFORK_API UReplicationGraphNode_GridSpatialization3D : public UReplicationGraphNode
{
	GENERATED_BODY()

public:

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;

	// engine pure virtuals (bodies to reconstruct)
	virtual void NotifyAddNetworkActor(const FNewReplicatedActorInfo& Actor ) override;
	virtual bool NotifyRemoveNetworkActor(const FNewReplicatedActorInfo& Actor, bool bWarnIfNotFound=true) override;
	virtual bool NotifyActorRenamed(const FRenamedReplicatedActorInfo& Actor, bool bWarnIfNotFound=true) override;
	virtual void GatherActorListsForConnection(const FConnectionGatherActorListParameters& Params) override;
};
