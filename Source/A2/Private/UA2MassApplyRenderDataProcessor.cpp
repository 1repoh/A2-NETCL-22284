// @reconstructed
// NOTE: Done: ctor (ictor 0x1452f3ad0), ConfigureQueries (0x1453e6310), Execute (0x1453e8d50) incl. the round-robin fields on
// NOTE:   UA2PlayerEntitySubsystem (+0x40/+0x44/+0x48) and the per-chunk lambda's loop (0x1453da920, via thunk 0x1453e2860).
// NOTE: Left: the lambda's UA2PlayerEntity calls (0x145430a40, 0x14541ae00, 0x145416000, fields +0xD8/+0xDC), not declared by the
// NOTE:   UA2PlayerEntity owner; the force-all cvar pointer qword_149C5C788.
// NOTE: Findings: 0x1453cdfd0/0x1453ce190/0x1453ce0b0 = AddRequirement<FA2EntityFragment / FA2PlayerTransformsFragment /
// NOTE:   FA2PlayerReplicatedDataFragment>; 0x1447562f0 = FMassEntityQuery::GetNumMatchingEntities; 0x144753fb0 = ForEachEntityChunk.
#include "UA2MassApplyRenderDataProcessor.h"
#include "UA2MassLocalPlayerProcessor.h"
#include "UA2PlayerEntitySubsystem.h"
#include "UA2PlayerEntity.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"
#include "Engine/World.h"

UA2MassApplyRenderDataProcessor::UA2MassApplyRenderDataProcessor()
	: EntityQuery(*this)
{
	bAutoRegisterWithProcessingPhases = false;
	EntitiesPerFrame = 3;
	UnknownFloat604 = 12480.0f;
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	ExecutionOrder.ExecuteAfter.Add(UA2MassLocalPlayerProcessor::StaticClass()->GetFName());
	bRequiresGameThreadExecution = true;
}

// shipping 0x1453e6310
void UA2MassApplyRenderDataProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2EntityFragment>(EMassFragmentAccess::ReadWrite);
	EntityQuery.AddRequirement<FA2PlayerTransformsFragment>(EMassFragmentAccess::ReadOnly);
	EntityQuery.AddRequirement<FA2PlayerReplicatedDataFragment>(EMassFragmentAccess::ReadOnly);
}

// shipping 0x1453e8d50
void UA2MassApplyRenderDataProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	const double TimeSeconds = GetWorld()->TimeSeconds;
	float ClosestDistance = FLT_MAX;
	UA2PlayerEntitySubsystem* PlayerEntitySubsystem = GetWorld()->GetSubsystem<UA2PlayerEntitySubsystem>();
	if (PlayerEntitySubsystem == nullptr)
	{
		return;
	}
	PlayerEntitySubsystem->RenderUpdateCursor += EntitiesPerFrame;
	if (PlayerEntitySubsystem->RenderUpdateCursor > EntityQuery.GetNumMatchingEntities(EntityManager))
	{
		PlayerEntitySubsystem->RenderUpdateCursor = 0;
	}
	PlayerEntitySubsystem->RenderUpdateCounter = 0;
	// per-chunk lambda 0x1453da920 (std::function thunk 0x1453e2860)
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this, TimeSeconds, &ClosestDistance, PlayerEntitySubsystem](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2EntityFragment> EntityFragments = ChunkContext.GetMutableFragmentView<FA2EntityFragment>();
		const TConstArrayView<FA2PlayerTransformsFragment> TransformFragments = ChunkContext.GetFragmentView<FA2PlayerTransformsFragment>();
		const TConstArrayView<FA2PlayerReplicatedDataFragment> ReplicatedDataFragments = ChunkContext.GetFragmentView<FA2PlayerReplicatedDataFragment>();
		// TODO(ida 0x1453da920): bForceAll = *(bool*)qword_149C5C788 (a console-variable value pointer, not identified).
		const bool bForceAll = false;
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			UActorComponent* EntityComp = EntityFragments[Index].EntityComp;
			if (!EntityComp || !IsValid(EntityComp))
			{
				continue;
			}
			UA2PlayerEntity* Entity = Cast<UA2PlayerEntity>(EntityComp);
			if (!Entity)
			{
				continue;
			}
			// TODO(ida 0x1453da920): UA2PlayerEntity internals are not declared on UA2PlayerEntity (owner):
			//   if (!Entity->0x145430a40()) ClosestDistance = FMath::Min(Entity-><float +0xD8>, ClosestDistance);
			//   bApply = bForceAll
			//         || (UnknownFloat604 > Entity-><float +0xD8> && Entity-><bool +0xDC>)
			//         || (++Subsystem->RenderUpdateCounter >= Subsystem->RenderUpdateCursor
			//             && Subsystem->RenderUpdateCounter < Subsystem->RenderUpdateCursor + EntitiesPerFrame);
			//   if (bApply) { 0x14541ae00(Entity, TimeSeconds, TransformFragments[Index], ReplicatedDataFragments[Index]); 0x145416000(Entity); }
			(void)bForceAll;
			(void)TransformFragments;
			(void)ReplicatedDataFragments;
			(void)TimeSeconds;
		}
	});
	PlayerEntitySubsystem->ClosestUnprocessedDistance = ClosestDistance;
}
