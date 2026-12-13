// @reconstructed
// NOTE: mc helper #22: ctor 0x1453d7ae0 (ictor 0x1452f3b00), ConfigureQueries 0x1453e6350, Execute 0x1453e9120 with its two
// NOTE:   chunk lambdas 0x1453db150 (parallel, invoker 0x1453e28a0) and 0x1453db460 (invoker 0x1453e28c0) are reconstructed.
// NOTE:   Dtor (slot 0, 0x1452f51c0) is the implicit one.
// NOTE: mc helper #34: per-entity calls wired. Lambda 0x1453db150 calls 0x14541ba50 = UA2PlayerEntity::UpdateUnclimbedRemoteTransforms
// NOTE:   unconditionally (call 0x1453db200). Lambda 0x1453db460 runs IsClimbDriven 0x145430a20 -> UpdateClimbDrivenRemoteTransforms 0x14541b480.
// NOTE:   Both callees also check the gate themselves.
// NOTE: Findings: 0x1453e6350 is shared by Remote and FrequentData ConfigureQueries (identical bodies).
#include "UA2MassRemotePlayerProcessor.h"
#include "UA2PlayerEntity.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"
#include "Engine/World.h"

// shipping 0x1453d7ae0
UA2MassRemotePlayerProcessor::UA2MassRemotePlayerProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(UA2MassRemotePlayerProcessor, EntityQuery) == 0x360, "shipping +0x360");
	static_assert(sizeof(UA2MassRemotePlayerProcessor) == 0x600, "UA2MassRemotePlayerProcessor shipping size 0x600");
#endif
}

// shipping 0x1453e6350
void UA2MassRemotePlayerProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2EntityFragment>(EMassFragmentAccess::ReadWrite); // 0x1453cdfd0
	EntityQuery.AddRequirement<FA2PlayerTransformsFragment>(EMassFragmentAccess::ReadWrite); // 0x1453ce190
	EntityQuery.AddRequirement<FA2PlayerReplicatedDataFragment>(EMassFragmentAccess::ReadWrite); // 0x1453ce0b0
	EntityQuery.AddTagRequirement<FA2MassLocalPlayerTag>(EMassFragmentPresence::None);
}

// shipping 0x1453e9120
void UA2MassRemotePlayerProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	const float DeltaTime = Context.GetDeltaTimeSeconds();
	const double TimeSeconds = GetWorld()->TimeSeconds;
	UWorld* World = GetWorld(); // second call; the result is unused in shipping
	(void)World;

	// chunk lambda 0x1453db150, forced parallel
	EntityQuery.ParallelForEachEntityChunk(EntityManager, Context, [this, DeltaTime, TimeSeconds](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2PlayerTransformsFragment> TransformFragments = ChunkContext.GetMutableFragmentView<FA2PlayerTransformsFragment>();
		const TArrayView<FA2PlayerReplicatedDataFragment> ReplicatedDataFragments = ChunkContext.GetMutableFragmentView<FA2PlayerReplicatedDataFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			UA2PlayerEntity::UpdateUnclimbedRemoteTransforms(TransformFragments[Index], DeltaTime, TimeSeconds, ReplicatedDataFragments[Index]); // 0x14541ba50
		}
	}, FMassEntityQuery::ForceParallelExecution);

	// chunk lambda 0x1453db460
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this, DeltaTime, TimeSeconds](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2EntityFragment> EntityFragments = ChunkContext.GetMutableFragmentView<FA2EntityFragment>(); // unused in shipping
		(void)EntityFragments;
		const TArrayView<FA2PlayerTransformsFragment> TransformFragments = ChunkContext.GetMutableFragmentView<FA2PlayerTransformsFragment>();
		const TArrayView<FA2PlayerReplicatedDataFragment> ReplicatedDataFragments = ChunkContext.GetMutableFragmentView<FA2PlayerReplicatedDataFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			if (UA2PlayerEntity::IsClimbDriven(TransformFragments[Index], ReplicatedDataFragments[Index])) // 0x145430a20
			{
				UA2PlayerEntity::UpdateClimbDrivenRemoteTransforms(TransformFragments[Index], DeltaTime, TimeSeconds, ReplicatedDataFragments[Index]); // 0x14541b480
			}
		}
	});
}
