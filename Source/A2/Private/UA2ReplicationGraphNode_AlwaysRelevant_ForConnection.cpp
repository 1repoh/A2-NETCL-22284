// @reconstructed
// NOTE: The regenerated virtuals show only GatherActorListsForConnection (slot 92, 0x14536f440) overridden. NotifyAdd/Remove/Renamed are
// NOTE: the parent's bodies, so they forward to Super. The ctor (0x1452f3de0) only default-inits the non-reflected
// NOTE: TArray<FName, TInlineAllocator<64>> AlwaysRelevantStreamingLevelsNeedingReplication at +0x140 (member initializer).
// NOTE: Gather (mc #37): after Super, Cast<UA2ReplicationGraph>(GetOuter()) (+0x20); walks the name array backwards, finds each name in
// NOTE:   the graph's AlwaysRelevantStreamingLevelActors (+0x5B8); missing -> RemoveAtSwap; non-empty list -> if every actor is
// NOTE:   bDormantOnConnection on this connection (ActorInfoMap.FindOrAdd, inlined) RemoveAtSwap, else add the list to
// NOTE:   Params.OutGatheredReplicationLists. RemoveAtSwap(Idx, 1, no shrink): memmove of min(Num-Idx-1, 1) element(s), no ResizeShrink.
// NOTE:   Same code as Epic's ShooterGame AlwaysRelevant_ForConnection node.
#include "UA2ReplicationGraphNode_AlwaysRelevant_ForConnection.h"
#include "UA2ReplicationGraph.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2ReplicationGraphNode_AlwaysRelevant_ForConnection, AlwaysRelevantStreamingLevelsNeedingReplication) == 0x140, "shipping +0x140");
static_assert(sizeof(UA2ReplicationGraphNode_AlwaysRelevant_ForConnection) == 0x350, "shipping size 0x350");
#endif

void UA2ReplicationGraphNode_AlwaysRelevant_ForConnection::NotifyAddNetworkActor(const FNewReplicatedActorInfo& Actor)
{
	Super::NotifyAddNetworkActor(Actor);
}

bool UA2ReplicationGraphNode_AlwaysRelevant_ForConnection::NotifyRemoveNetworkActor(const FNewReplicatedActorInfo& Actor, bool bWarnIfNotFound)
{
	return Super::NotifyRemoveNetworkActor(Actor, bWarnIfNotFound);
}

bool UA2ReplicationGraphNode_AlwaysRelevant_ForConnection::NotifyActorRenamed(const FRenamedReplicatedActorInfo& Actor, bool bWarnIfNotFound)
{
	return Super::NotifyActorRenamed(Actor, bWarnIfNotFound);
}

// 0x14536f440
void UA2ReplicationGraphNode_AlwaysRelevant_ForConnection::GatherActorListsForConnection(const FConnectionGatherActorListParameters& Params)
{
	Super::GatherActorListsForConnection(Params);

	if (UA2ReplicationGraph* A2Graph = Cast<UA2ReplicationGraph>(GetOuter()))
	{
		for (int32 Idx = AlwaysRelevantStreamingLevelsNeedingReplication.Num() - 1; Idx >= 0; --Idx)
		{
			const FName& StreamingLevel = AlwaysRelevantStreamingLevelsNeedingReplication[Idx];

			FActorRepListRefView* Ptr = A2Graph->AlwaysRelevantStreamingLevelActors.Find(StreamingLevel);
			if (Ptr == nullptr)
			{
				AlwaysRelevantStreamingLevelsNeedingReplication.RemoveAtSwap(Idx, 1, EAllowShrinking::No);
				continue;
			}

			FActorRepListRefView& RepList = *Ptr;
			if (RepList.Num() > 0)
			{
				bool bAllDormant = true;
				for (FActorRepListType Actor : RepList)
				{
					FConnectionReplicationActorInfo& ConnectionActorInfo = Params.ConnectionManager.ActorInfoMap.FindOrAdd(Actor);
					if (ConnectionActorInfo.bDormantOnConnection == false)
					{
						bAllDormant = false;
						break;
					}
				}

				if (bAllDormant)
				{
					AlwaysRelevantStreamingLevelsNeedingReplication.RemoveAtSwap(Idx, 1, EAllowShrinking::No);
				}
				else
				{
					Params.OutGatheredReplicationLists.AddReplicationActorList(RepList);
				}
			}
		}
	}
}

// 0x1453743a0
void UA2ReplicationGraphNode_AlwaysRelevant_ForConnection::OnClientLevelVisibilityAdd(FName LevelName, UWorld* StreamingWorld)
{
	AlwaysRelevantStreamingLevelsNeedingReplication.Add(LevelName);
}

// 0x145374400 (removes every occurrence, order kept)
void UA2ReplicationGraphNode_AlwaysRelevant_ForConnection::OnClientLevelVisibilityRemove(FName LevelName)
{
	AlwaysRelevantStreamingLevelsNeedingReplication.Remove(LevelName);
}
