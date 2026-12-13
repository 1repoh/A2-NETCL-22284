// @reconstructed
// NOTE: mc helper #22: ctor 0x1453d7a30 (ictor 0x1452f3af0), ConfigureQueries 0x1453e63c0, Execute 0x1453e90a0 and its chunk
// NOTE:   lambda 0x1453d9bb0 (invoker 0x1453e2830) are reconstructed. Dtor (slot 0, 0x1452f5150) is the implicit one.
// NOTE: mc helper #23: the per-entity call 0x14541b290 is now UA2PlayerEntity::UpdateGrabChainDiscDebuff (grab-chain disc debuff,
// NOTE:   log "Found disc in grab chain, applying debuff!" A2PlayerEntity.cpp:615); its two debuff calls are still open on the UA2PlayerEntity side.
// NOTE: Findings: 0x1453d02e0 = type-bit index of FA2MassLocalPlayerTag (RequiredAllTags, query +0x40).
#include "UA2MassLocalPlayerProcessor.h"
#include "UA2MassRemotePlayerProcessor.h"
#include "UA2PlayerEntity.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"

// shipping 0x1453d7a30
UA2MassLocalPlayerProcessor::UA2MassLocalPlayerProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	ExecutionOrder.ExecuteAfter.Add(UA2MassRemotePlayerProcessor::StaticClass()->GetFName());
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(UA2MassLocalPlayerProcessor, EntityQuery) == 0x360, "shipping +0x360");
	static_assert(sizeof(UA2MassLocalPlayerProcessor) == 0x600, "UA2MassLocalPlayerProcessor shipping size 0x600");
#endif
}

// shipping 0x1453e63c0
void UA2MassLocalPlayerProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2EntityFragment>(EMassFragmentAccess::ReadWrite); // 0x1453cdfd0
	EntityQuery.AddTagRequirement<FA2MassLocalPlayerTag>(EMassFragmentPresence::All);
}

// shipping 0x1453e90a0
void UA2MassLocalPlayerProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	// chunk lambda 0x1453d9bb0
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2EntityFragment> EntityFragments = ChunkContext.GetMutableFragmentView<FA2EntityFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			UActorComponent* EntityComp = EntityFragments[Index].EntityComp;
			if (!IsValid(EntityComp))
			{
				continue;
			}
			if (UA2PlayerEntity* Entity = Cast<UA2PlayerEntity>(EntityComp))
			{
				Entity->UpdateGrabChainDiscDebuff(); // 0x14541b290 (mc helper #23)
			}
		}
	});
}
