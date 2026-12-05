// @reconstructed
// NOTE: done: ctor defaults, ResetGameWorldState, InitGlobalGraphNodes, InitConnectionGraphNodes, RouteAdd/RemoveNetworkActorToNodes
// NOTE:   (all from disassembly; real vtable 0x1484a2e60 written by InternalConstructor 0x1452f3cc0).
// NOTE: finding: decomp/virtuals for this class is WRONG (it shows stock UReplicationGraph: the ctor is inlined into the
// NOTE:   InternalConstructor). True overrides: slots 91, 107, 108, 118, 119, 120. The design follows ShooterGame's
// NOTE:   UShooterReplicationGraph with a 3D grid node (UReplicationGraphNode_GridSpatialization3D, a fork class).
// NOTE: left: InitGlobalActorClassSettings 0x145372bb0 (556 insns: Super, class policies for several classes, TObjectIterator<UClass>
// NOTE:   loop over replicated classes); GridNode3D member/API calls (stand-in stub in A2EngineFork has no members):
// NOTE:   CellSize/SpatialBias/AddToClassRebuildDenyList, AddActor_Static/Dynamic/Dormancy, RemoveActor_*;
// NOTE:   UA2ReplicationGraphNode_AlwaysRelevant_ForConnection level-visibility handlers (not declared in that class yet).
#include "UA2ReplicationGraph.h"
#include "UA2ReplicationGraphNode_AlwaysRelevant_ForConnection.h"
#include "UReplicationGraphNode_GridSpatialization3D.h"

UA2ReplicationGraph::UA2ReplicationGraph()
{
}

// shipping 0x1453777d0
void UA2ReplicationGraph::ResetGameWorldState()
{
	Super::ResetGameWorldState();

	AlwaysRelevantStreamingLevelActors.Empty();

	for (TArray<TObjectPtr<UNetReplicationGraphConnection>>* ConnectionList : { &Connections, &PendingConnections })
	{
		for (UNetReplicationGraphConnection* ConnManager : *ConnectionList)
		{
			for (UReplicationGraphNode* ConnectionNode : ConnManager->GetConnectionGraphNodes())
			{
				if (UA2ReplicationGraphNode_AlwaysRelevant_ForConnection* AlwaysRelevantConnectionNode = Cast<UA2ReplicationGraphNode_AlwaysRelevant_ForConnection>(ConnectionNode))
				{
					// TODO(ida 0x1453777d0): inlined node reset: empties the node's container at +0x140 (num at +0x348),
					// i.e. AlwaysRelevantConnectionNode->ResetGameWorldState() in the ShooterGame pattern.
				}
			}
		}
	}
}

// shipping 0x145372bb0
void UA2ReplicationGraph::InitGlobalActorClassSettings()
{
	Super::InitGlobalActorClassSettings();
	// TODO(ida 0x145372bb0): per-class replication settings and ClassRepPolicies setup not reconstructed yet.
}

// shipping 0x145373510
void UA2ReplicationGraph::InitGlobalGraphNodes()
{
	GridNode3D = CreateNewNode<UReplicationGraphNode_GridSpatialization3D>();
	// TODO(A2EngineFork stub has no members): GridNode3D->CellSize = GridCellSize (+0x50);
	// GridNode3D->SpatialBias = FVector(SpatialBiasX, SpatialBiasY, SpatialBiasZ) (+0x58);
	// if (bDisableSpatialRebuilding) GridNode3D->AddToClassRebuildDenyList(AActor::StaticClass()) (set at +0x140).
	AddGlobalGraphNode(GridNode3D);

	AlwaysRelevantNode = CreateNewNode<UReplicationGraphNode_ActorList>();
	AddGlobalGraphNode(AlwaysRelevantNode);
}

// shipping 0x145372480 (does not call Super: no tear-off node)
void UA2ReplicationGraph::InitConnectionGraphNodes(UNetReplicationGraphConnection* RepGraphConnection)
{
	UA2ReplicationGraphNode_AlwaysRelevant_ForConnection* AlwaysRelevantConnectionNode = CreateNewNode<UA2ReplicationGraphNode_AlwaysRelevant_ForConnection>();
	// TODO(ida 0x145372480): binds the node's level-visibility handlers (shipping 0x14537439f / 0x145374400 region):
	// RepGraphConnection->OnClientVisibleLevelNameAdd.AddUObject(AlwaysRelevantConnectionNode, &...::OnClientLevelVisibilityAdd);
	// RepGraphConnection->OnClientVisibleLevelNameRemove.AddUObject(AlwaysRelevantConnectionNode, &...::OnClientLevelVisibilityRemove);
	AddConnectionGraphNode(AlwaysRelevantConnectionNode, RepGraphConnection);
}

// shipping 0x1453780b0
void UA2ReplicationGraph::RouteAddNetworkActorToNodes(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& GlobalInfo)
{
	const uint8* Policy = ClassRepPolicies.Find(ActorInfo.Class);
	switch (Policy ? *Policy : 0)
	{
	case 1: // RelevantAllConnections
		if (ActorInfo.StreamingLevelName == NAME_None)
		{
			AlwaysRelevantNode->NotifyAddNetworkActor(ActorInfo);
		}
		else
		{
			FActorRepListRefView& RepList = AlwaysRelevantStreamingLevelActors.FindOrAdd(ActorInfo.StreamingLevelName);
			RepList.ConditionalAdd(ActorInfo.Actor);
		}
		break;
	case 2: // Spatialize_Static
		// TODO(A2EngineFork stub): GridNode3D->AddActor_Static(ActorInfo, GlobalInfo) (vtable +0x328)
		break;
	case 3: // Spatialize_Dynamic
		// TODO(A2EngineFork stub): GridNode3D->AddActor_Dynamic(ActorInfo, GlobalInfo) (vtable +0x320)
		break;
	case 4: // Spatialize_Dormancy
		// TODO(A2EngineFork stub): GridNode3D->AddActor_Dormancy(ActorInfo, GlobalInfo) (0x1451a91a0)
		break;
	default:
		break;
	}
}

// shipping 0x145378260
void UA2ReplicationGraph::RouteRemoveNetworkActorToNodes(const FNewReplicatedActorInfo& ActorInfo)
{
	const uint8* Policy = ClassRepPolicies.Find(ActorInfo.Class);
	switch (Policy ? *Policy : 0)
	{
	case 1: // RelevantAllConnections
		if (ActorInfo.StreamingLevelName == NAME_None)
		{
			AlwaysRelevantNode->NotifyRemoveNetworkActor(ActorInfo, true);
		}
		else
		{
			FActorRepListRefView& RepList = AlwaysRelevantStreamingLevelActors.FindOrAdd(ActorInfo.StreamingLevelName);
			RepList.RemoveFast(ActorInfo.Actor); // TODO(ida 0x14202fe70): called with an extra 'true' argument
		}
		break;
	case 2: // Spatialize_Static
		// TODO(A2EngineFork stub): GridNode3D->RemoveActor_Static(ActorInfo) (0x1451c4230)
		break;
	case 3: // Spatialize_Dynamic
		// TODO(A2EngineFork stub): GridNode3D->RemoveActor_Dynamic(ActorInfo) (vtable +0x338)
		break;
	case 4: // Spatialize_Dormancy
		// TODO(A2EngineFork stub): GridNode3D->RemoveActor_Dormancy(ActorInfo) (0x1451c41c0)
		break;
	default:
		break;
	}
}
