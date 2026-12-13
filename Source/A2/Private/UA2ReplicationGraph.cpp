// @reconstructed
// NOTE: done: ctor defaults, ResetGameWorldState, InitGlobalGraphNodes, InitConnectionGraphNodes, RouteAdd/RemoveNetworkActorToNodes
// NOTE:   (all from disassembly; real vtable 0x1484a2e60 written by InternalConstructor 0x1452f3cc0).
// NOTE: finding: decomp/virtuals for this class is WRONG (it shows stock UReplicationGraph: the ctor is inlined into the
// NOTE:   InternalConstructor). True overrides: slots 91, 107, 108, 118, 119, 120. The design follows ShooterGame's
// NOTE:   UShooterReplicationGraph with a 3D grid node (UReplicationGraphNode_GridSpatialization3D, a fork class).
// NOTE: InitGlobalActorClassSettings 0x145372bb0 done (ShooterGame algorithm; pawn cull distance 30000). GridNode3D setup and the
// NOTE:   AddActor_* / RemoveActor_* routing call the reconstructed A2EngineFork node.
#include "UA2ReplicationGraph.h"
#include "UA2ReplicationGraphNode_AlwaysRelevant_ForConnection.h"
#include "UReplicationGraphNode_GridSpatialization3D.h"
#include "AVRPawn.h"
#include "ADiscEntity.h"
#include "Engine/LevelScriptActor.h"
#include "Engine/NetDriver.h"
#include "GameFramework/Info.h"
#include "UObject/UObjectIterator.h"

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
					// inlined node reset: Num of the inline array at +0x140 (Num +0x348) = 0, storage kept
					AlwaysRelevantConnectionNode->AlwaysRelevantStreamingLevelsNeedingReplication.Reset();
				}
			}
		}
	}
}

// shipping 0x145372bb0
void UA2ReplicationGraph::InitGlobalActorClassSettings()
{
	Super::InitGlobalActorClassSettings(); // 0x1451b58a0

	// Same algorithm as Epic's ShooterGame UShooterReplicationGraph. Policies: 0 NotRouted, 1 RelevantAllConnections, 3 Spatialize_Dynamic.
	ClassRepPolicies.Set(AReplicationGraphDebugActor::StaticClass(), 0);
	ClassRepPolicies.Set(ALevelScriptActor::StaticClass(), 0);
	ClassRepPolicies.Set(AInfo::StaticClass(), 1);
	ClassRepPolicies.Set(AVRPawn::StaticClass(), 3);
	ClassRepPolicies.Set(ADiscEntity::StaticClass(), 3);

	// bReplicates (+0x63 bit 3) and none of bAlwaysRelevant / bOnlyRelevantToOwner (+0x60 bits 3 / 2) / bNetUseOwnerRelevancy (+0x61 bit 4).
	auto ShouldSpatialize = [](const AActor* CDO)
	{
		return CDO->GetIsReplicated() && !(CDO->bAlwaysRelevant || CDO->bOnlyRelevantToOwner || CDO->bNetUseOwnerRelevancy);
	};

	TArray<UClass*> ReplicatedClasses;
	for (TObjectIterator<UClass> It; It; ++It)
	{
		UClass* Class = *It;
		AActor* ActorCDO = Cast<AActor>(Class->GetDefaultObject()); // +0x110, created on demand (0x14322a080)
		if (ActorCDO == nullptr || !ActorCDO->GetIsReplicated())
		{
			continue;
		}
		const FString ClassName = Class->GetName();
		if (ClassName.StartsWith(TEXT("SKEL_"), ESearchCase::IgnoreCase) || ClassName.StartsWith(TEXT("REINST_"), ESearchCase::IgnoreCase))
		{
			continue;
		}
		ReplicatedClasses.Add(Class);
		if (ClassRepPolicies.Contains(Class, false)) // explicitly set above
		{
			continue;
		}
		if (UClass* SuperClass = Class->GetSuperClass())
		{
			if (AActor* SuperCDO = Cast<AActor>(SuperClass->GetDefaultObject()))
			{
				if (SuperCDO->GetIsReplicated() == ActorCDO->GetIsReplicated()
					&& SuperCDO->bAlwaysRelevant == ActorCDO->bAlwaysRelevant
					&& SuperCDO->bOnlyRelevantToOwner == ActorCDO->bOnlyRelevantToOwner
					&& SuperCDO->bNetUseOwnerRelevancy == ActorCDO->bNetUseOwnerRelevancy)
				{
					continue; // inherits the parent's policy
				}
				if (!ShouldSpatialize(ActorCDO) && ShouldSpatialize(SuperCDO))
				{
					NonSpatializedClasses.Add(Class); // +0x580
				}
			}
		}
		if (ShouldSpatialize(ActorCDO))
		{
			ClassRepPolicies.Set(Class, 3);
		}
		else if (ActorCDO->bAlwaysRelevant && !ActorCDO->bOnlyRelevantToOwner)
		{
			ClassRepPolicies.Set(Class, 1);
		}
	}

	// Explicit class replication info.
	TArray<UClass*> ExplicitlySetClasses;
	FClassReplicationInfo PawnClassRepInfo; // priority scales 1, period frames 1, channel timeout 4
	PawnClassRepInfo.SetCullDistanceSquared(30000.f * 30000.f);
	GlobalActorReplicationInfoMap.SetClassInfo(AVRPawn::StaticClass(), PawnClassRepInfo); // +0x150 (0x14519ef10)
	ExplicitlySetClasses.Add(AVRPawn::StaticClass());

	const float ServerMaxTickRate = (float)NetDriver->GetNetServerMaxTickRate(); // +0x30 -> +0x84
	for (UClass* ReplicatedClass : ReplicatedClasses)
	{
		if (ExplicitlySetClasses.ContainsByPredicate([ReplicatedClass](UClass* Explicit) { return ReplicatedClass->IsChildOf(Explicit); }))
		{
			continue;
		}
		const bool bClassIsSpatialized = ClassRepPolicies.GetChecked(ReplicatedClass) >= 2;
		FClassReplicationInfo ClassInfo;
		if (AActor* CDO = Cast<AActor>(ReplicatedClass->GetDefaultObject()))
		{
			if (bClassIsSpatialized)
			{
				ClassInfo.SetCullDistanceSquared(CDO->NetCullDistanceSquared); // +0x170
			}
			ClassInfo.ReplicationPeriodFrame = (uint16)FMath::Max<int32>((int32)FMath::FloorToFloat(ServerMaxTickRate / CDO->NetUpdateFrequency + 0.5f), 1); // +0x178
		}
		GlobalActorReplicationInfoMap.SetClassInfo(ReplicatedClass, ClassInfo);
	}
}

// shipping 0x145373510
void UA2ReplicationGraph::InitGlobalGraphNodes()
{
	GridNode3D = CreateNewNode<UReplicationGraphNode_GridSpatialization3D>();
	GridNode3D->CellSize = GridCellSize;                                           // +0x50
	GridNode3D->SpatialBias = FVector(SpatialBiasX, SpatialBiasY, SpatialBiasZ);   // +0x58
	if (bDisableSpatialRebuilding)
	{
		GridNode3D->AddToClassRebuildDenyList(AActor::StaticClass());             // class map +0x140
	}
	AddGlobalGraphNode(GridNode3D);

	AlwaysRelevantNode = CreateNewNode<UReplicationGraphNode_ActorList>();
	AddGlobalGraphNode(AlwaysRelevantNode);
}

// shipping 0x145372480 (does not call Super: no tear-off node)
void UA2ReplicationGraph::InitConnectionGraphNodes(UNetReplicationGraphConnection* RepGraphConnection)
{
	UA2ReplicationGraphNode_AlwaysRelevant_ForConnection* AlwaysRelevantConnectionNode = CreateNewNode<UA2ReplicationGraphNode_AlwaysRelevant_ForConnection>();
	RepGraphConnection->OnClientVisibleLevelNameAdd.AddUObject(AlwaysRelevantConnectionNode, &UA2ReplicationGraphNode_AlwaysRelevant_ForConnection::OnClientLevelVisibilityAdd); // +0xF0, 0x1453743a0
	RepGraphConnection->OnClientVisibleLevelNameRemove.AddUObject(AlwaysRelevantConnectionNode, &UA2ReplicationGraphNode_AlwaysRelevant_ForConnection::OnClientLevelVisibilityRemove); // +0x158, 0x145374400
	AddConnectionGraphNode(AlwaysRelevantConnectionNode, RepGraphConnection);
}

// shipping 0x1453780b0
void UA2ReplicationGraph::RouteAddNetworkActorToNodes(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& GlobalInfo)
{
	const uint8* Policy = ClassRepPolicies.Get(ActorInfo.Class); // 0x1451b2020 (TClassMap::Get)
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
		GridNode3D->AddActor_Static(ActorInfo, GlobalInfo); // vtable +0x328
		break;
	case 3: // Spatialize_Dynamic
		GridNode3D->AddActor_Dynamic(ActorInfo, GlobalInfo); // vtable +0x320
		break;
	case 4: // Spatialize_Dormancy
		GridNode3D->AddActor_Dormancy(ActorInfo, GlobalInfo); // 0x1451a91a0
		break;
	default:
		break;
	}
}

// shipping 0x145378260
void UA2ReplicationGraph::RouteRemoveNetworkActorToNodes(const FNewReplicatedActorInfo& ActorInfo)
{
	const uint8* Policy = ClassRepPolicies.Get(ActorInfo.Class); // 0x1451b2020 (TClassMap::Get)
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
			RepList.RemoveFast(ActorInfo.Actor, true); // 0x14202fe70 (bAllowShrink = true)
		}
		break;
	case 2: // Spatialize_Static
		GridNode3D->RemoveActor_Static(ActorInfo); // 0x1451c4230
		break;
	case 3: // Spatialize_Dynamic
		GridNode3D->RemoveActor_Dynamic(ActorInfo); // vtable +0x338
		break;
	case 4: // Spatialize_Dormancy
		GridNode3D->RemoveActor_Dormancy(ActorInfo); // 0x1451c41c0
		break;
	default:
		break;
	}
}
