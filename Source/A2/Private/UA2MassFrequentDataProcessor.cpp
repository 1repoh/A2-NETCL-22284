// @reconstructed
// NOTE: mc helper #22: ctor 0x1453d79c0 (ictor 0x1452f3ae0), ConfigureQueries 0x1453e6350, Execute 0x1453e8f00 with its two
// NOTE:   chunk lambdas 0x1453db020 (invoker 0x1453e2890) and 0x1453db380 (parallel, invoker 0x1453e28b0) are reconstructed.
// NOTE:   Dtor (slot 0, 0x1452f50e0) is the implicit one.
// NOTE: mc helper #23: per-entity helpers wired: 0x14544ba30 = UA2PlayerEntity::CopyReplicatedFrequentDataToFragment (the float WorldTime
// NOTE:   capture is widened to double at the call, cvtps2pd 0x1453db122), 0x14541ae90 = static UA2PlayerEntity::UpdateExtrapolatedTransforms.
#include "UA2MassFrequentDataProcessor.h"
#include "UA2PlayerEntity.h"
#include "AVRPawn.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"
#include "Engine/World.h"

// shipping 0x1453d79c0
UA2MassFrequentDataProcessor::UA2MassFrequentDataProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(UA2MassFrequentDataProcessor, EntityQuery) == 0x360, "shipping +0x360");
	static_assert(sizeof(UA2MassFrequentDataProcessor) == 0x600, "UA2MassFrequentDataProcessor shipping size 0x600");
#endif
}

// shipping 0x1453e6350 (same body as UA2MassRemotePlayerProcessor::ConfigureQueries; ICF-folded)
void UA2MassFrequentDataProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2EntityFragment>(EMassFragmentAccess::ReadWrite); // 0x1453cdfd0
	EntityQuery.AddRequirement<FA2PlayerTransformsFragment>(EMassFragmentAccess::ReadWrite); // 0x1453ce190
	EntityQuery.AddRequirement<FA2PlayerReplicatedDataFragment>(EMassFragmentAccess::ReadWrite); // 0x1453ce0b0
	EntityQuery.AddTagRequirement<FA2MassLocalPlayerTag>(EMassFragmentPresence::None);
}

// shipping 0x1453e8f00
void UA2MassFrequentDataProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	UWorld* World = GetWorld(); // first call; the result is unused in shipping
	(void)World;
	const float WorldTime = GetWorld()->TimeSeconds;
	double ServerWorldTime = 0.0;
	if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld())) // impl 0x1454eac60
	{
		ServerWorldTime = LocalPawn->GetServerWorldTime(); // 0x1454ec0b0
	}

	// chunk lambda 0x1453db020
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this, ServerWorldTime, WorldTime](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2EntityFragment> EntityFragments = ChunkContext.GetMutableFragmentView<FA2EntityFragment>();
		const TArrayView<FA2PlayerTransformsFragment> TransformFragments = ChunkContext.GetMutableFragmentView<FA2PlayerTransformsFragment>(); // unused in shipping
		(void)TransformFragments;
		const TArrayView<FA2PlayerReplicatedDataFragment> ReplicatedDataFragments = ChunkContext.GetMutableFragmentView<FA2PlayerReplicatedDataFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			UActorComponent* EntityComp = EntityFragments[Index].EntityComp;
			if (!IsValid(EntityComp))
			{
				continue;
			}
			if (UA2PlayerEntity* Entity = Cast<UA2PlayerEntity>(EntityComp))
			{
				Entity->CopyReplicatedFrequentDataToFragment(ReplicatedDataFragments[Index], WorldTime); // 0x14544ba30 (mc helper #23)
			}
		}
	});

	// chunk lambda 0x1453db380, forced parallel
	EntityQuery.ParallelForEachEntityChunk(EntityManager, Context, [this, ServerWorldTime](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2EntityFragment> EntityFragments = ChunkContext.GetMutableFragmentView<FA2EntityFragment>(); // unused in shipping
		(void)EntityFragments;
		const TArrayView<FA2PlayerTransformsFragment> TransformFragments = ChunkContext.GetMutableFragmentView<FA2PlayerTransformsFragment>();
		const TArrayView<FA2PlayerReplicatedDataFragment> ReplicatedDataFragments = ChunkContext.GetMutableFragmentView<FA2PlayerReplicatedDataFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			UA2PlayerEntity::UpdateExtrapolatedTransforms(TransformFragments[Index], ReplicatedDataFragments[Index], ServerWorldTime); // 0x14541ae90 (mc helper #23)
		}
	}, FMassEntityQuery::ForceParallelExecution);
}
