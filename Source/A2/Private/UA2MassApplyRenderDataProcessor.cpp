// @reconstructed
// NOTE: Done: ctor (ictor 0x1452f3ad0), ConfigureQueries (0x1453e6310), Execute (0x1453e8d50) incl. the round-robin fields on
// NOTE:   UA2PlayerEntitySubsystem (+0x40/+0x44/+0x48) and the per-chunk lambda's loop (0x1453da920, via thunk 0x1453e2860).
// NOTE: Done: the lambda's UA2PlayerEntity calls (IsLocallyControlled 0x145430a40, ApplyRemotePawnTransform 0x14541ae00,
// NOTE:   UpdatePlayerRenderer 0x145416000, IA2LODChild fields +0xD8/+0xDC). Left: the force-all cvar pointer qword_149C5C788.
// NOTE: Findings: 0x1453cdfd0/0x1453ce190/0x1453ce0b0 = AddRequirement<FA2EntityFragment / FA2PlayerTransformsFragment /
// NOTE:   FA2PlayerReplicatedDataFragment>; 0x1447562f0 = FMassEntityQuery::GetNumMatchingEntities; 0x144753fb0 = ForEachEntityChunk.
#include "UA2MassApplyRenderDataProcessor.h"
#include "UA2MassLocalPlayerProcessor.h"
#include "UA2PlayerEntitySubsystem.h"
#include "UA2PlayerEntity.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"

UA2MassApplyRenderDataProcessor::UA2MassApplyRenderDataProcessor()
	: EntityQuery(*this)
{
	bAutoRegisterWithProcessingPhases = false;
	EntitiesPerFrame = 3;
	UnknownFloat604 = 12500.0f; // +0x604 = 0x46435000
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
		// 0x1453daa00: bForceAll = *(bool*)qword_149C5C788 = the value pointer of a second TAutoConsoleVariable<bool>
		// "a2.SpectatorForceCodeLODsOff" (static init 0x140f08ce0, same name/help as UA2LODSubsystem.cpp's; likely a header-static cvar
		// instantiated per TU). Looked up by name here so the variable is registered only once.
		static IConsoleVariable* const CVarSpectatorForceCodeLODsOff = IConsoleManager::Get().FindConsoleVariable(TEXT("a2.SpectatorForceCodeLODsOff"));
		const bool bForceAll = CVarSpectatorForceCodeLODsOff != nullptr && CVarSpectatorForceCodeLODsOff->GetBool();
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
			// IDA-verified (0x1453da920). +0xD8/+0xDC = the IA2LODChild subobject's LODDistance / bLODInView; +0x604 = UnknownFloat604,
			// +0x600 = EntitiesPerFrame. The round-robin counter is only advanced when the two earlier conditions fail (short-circuit).
			if (!Entity->IsLocallyControlled()) // 0x145430a40
			{
				ClosestDistance = FMath::Min(Entity->LODDistance, ClosestDistance);
			}
			const bool bApply = bForceAll
				|| (UnknownFloat604 > Entity->LODDistance && Entity->bLODInView)
				|| (++PlayerEntitySubsystem->RenderUpdateCounter >= PlayerEntitySubsystem->RenderUpdateCursor
					&& PlayerEntitySubsystem->RenderUpdateCounter < PlayerEntitySubsystem->RenderUpdateCursor + EntitiesPerFrame);
			if (bApply)
			{
				Entity->ApplyRemotePawnTransform(TimeSeconds, TransformFragments[Index], ReplicatedDataFragments[Index]); // 0x14541ae00
				Entity->UpdatePlayerRenderer(); // 0x145416000
			}
		}
	});
	PlayerEntitySubsystem->ClosestUnprocessedDistance = ClosestDistance;
}
