// @reconstructed
// NOTE: mc helper #22: complete. ctor 0x14540df20 (ictor 0x1452ec680), ConfigureQueries 0x14541bc80, Execute 0x145422d10
// NOTE:   with its chunk lambda 0x14540ecd0 (TFunction invoker 0x145419890). Dtor (slot 0, 0x1452ede60) is the implicit one.
// NOTE: Findings: the lambda ticks each fragment's UA2PhysicsSync via UActorComponent::TickComponent (slot 121, +0x3C8) with
// NOTE:   (Context.GetDeltaTimeSeconds(), LEVELTICK_All, nullptr). 0x145408270 / 0x1454082e0 = type-bit index of
// NOTE:   FA2PhysicsSyncFragment / FA2PhysicsSyncTickDisabledTag (RequiredAllFragments +0xA0, RequiredNoneTags +0x80).
#include "UA2PhysicsSyncProcessor.h"
#include "UA2PhysicsSync.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"

// shipping 0x14540df20
UA2PhysicsSyncProcessor::UA2PhysicsSyncProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(UA2PhysicsSyncProcessor, EntityQuery) == 0x360, "shipping +0x360");
	static_assert(sizeof(UA2PhysicsSyncProcessor) == 0x600, "UA2PhysicsSyncProcessor shipping size 0x600");
#endif
}

// shipping 0x14541bc80 (AddRequirement<FA2PhysicsSyncFragment> inlined)
void UA2PhysicsSyncProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2PhysicsSyncFragment>(EMassFragmentAccess::ReadWrite);
	EntityQuery.AddTagRequirement<FA2PhysicsSyncTickDisabledTag>(EMassFragmentPresence::None);
}

// shipping 0x145422d10
void UA2PhysicsSyncProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	// chunk lambda 0x14540ecd0
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const float DeltaTime = ChunkContext.GetDeltaTimeSeconds();
		const TArrayView<FA2PhysicsSyncFragment> SyncFragments = ChunkContext.GetMutableFragmentView<FA2PhysicsSyncFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			if (UA2PhysicsSync* Sync = SyncFragments[Index].Component)
			{
				Sync->TickComponent(DeltaTime, LEVELTICK_All, nullptr);
			}
		}
	});
}
