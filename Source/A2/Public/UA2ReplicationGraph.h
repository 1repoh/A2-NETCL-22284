// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ReplicationGraph.h"
#include "UA2ReplicationGraph.generated.h"

class UObject;
class UReplicationGraphNode_ActorList;
class UReplicationGraphNode_GridSpatialization3D;

// shipping size 0x6C0
UCLASS(Blueprintable, BlueprintType, Config=Engine, Transient)
class A2_API UA2ReplicationGraph : public UReplicationGraph
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UClass>> SpatializedClasses; // 0x0570
	UPROPERTY()
	TArray<TObjectPtr<UClass>> NonSpatializedClasses; // 0x0580
	UPROPERTY()
	TArray<TObjectPtr<UClass>> AlwaysRelevantClasses; // 0x0590
	UPROPERTY()
	TObjectPtr<UReplicationGraphNode_GridSpatialization3D> GridNode3D; // 0x05A0
	UPROPERTY()
	TObjectPtr<UReplicationGraphNode_ActorList> AlwaysRelevantNode; // 0x05B0

	UA2ReplicationGraph();

	virtual void ResetGameWorldState() override;
	virtual void InitGlobalActorClassSettings() override;
	virtual void InitGlobalGraphNodes() override;
	virtual void InitConnectionGraphNodes(UNetReplicationGraphConnection* RepGraphConnection) override;
	virtual void RouteAddNetworkActorToNodes(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& GlobalInfo) override;
	virtual void RouteRemoveNetworkActorToNodes(const FNewReplicatedActorInfo& ActorInfo) override;

	// Non-reflected (shipping offsets; ctor in InternalConstructor 0x1452f3cc0)
	TMap<FName, FActorRepListRefView> AlwaysRelevantStreamingLevelActors; // shipping +0x5B8
	TClassMap<uint8> ClassRepPolicies; // shipping +0x610 (TClassMap: lookups climb the class hierarchy) (EClassRepPolicy: 0 NotRouted, 1 RelevantAllConnections, 2 Spatialize_Static, 3 Spatialize_Dynamic, 4 Spatialize_Dormancy)
	// (InternalConstructor 0x1452f3cc0: +0x5B8..+0x607 is the TMap above (bit-array secondary +0x5D8), +0x610..+0x69F the TClassMap
	//  (InitNewElement TFunction +0x610, its TMap +0x650 with bit-array secondary +0x670); no further containers.)
	float GridCellSize = 10000.f;      // shipping +0x6A0
	float SpatialBiasX = -15000.f;     // shipping +0x6A4
	float SpatialBiasY = -20000.f;     // shipping +0x6A8
	float SpatialBiasZ = -20000.f;     // shipping +0x6AC
	bool bDisableSpatialRebuilding = true; // shipping +0x6B0
};
