// @reconstructed
// NOTE: The real vtable 0x1482aae38 (vtdiff) overrides the dtor, Initialize and Deinitialize. Initialize depends on UMassEntitySubsystem and creates a thread-safe shared native state object (+0x30).
// NOTE: The state object is an FMassCommandBuffer (identified from its deleter); Initialize after the allocation only assigns the shared ptr.
// NOTE: Done: ExecutePrePhysicsProcessors 0x144e5dcf0, ExecutePostPhysicsProcessors 0x144e5dc60 (FMassProcessingContext + RunProcessorsView).
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the parent ctor/vtable for this class.
#include "UAAMassEntitySystem.h"
#include "MassEntitySubsystem.h"
#include "MassExecutor.h"
#include "MassCommandBuffer.h"
#include "MassProcessingTypes.h"

// 0x144e5da10
void UAAMassEntitySystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UMassEntitySubsystem::StaticClass());
	// 0x144e5da5d: Malloc(0x40) + inline FMassCommandBuffer() (InitializeCriticalSection/spin 4000, CommandInstances empty,
	// bIsFlushing false), then a thread-safe default-deleter reference controller (vtable 0x14805b600). Shipping does not call
	// Super::Initialize (it is empty).
	State = MakeShareable(new FMassCommandBuffer());
}

// 0x144e5d8e0
void UAAMassEntitySystem::Deinitialize()
{
	State.Reset();
}

// 0x144e5dcf0 (same body as ExecutePostPhysicsProcessors, on PrePhysicsProcessors +0x40)
void UAAMassEntitySystem::ExecutePrePhysicsProcessors(float DeltaSeconds)
{
	if (GetWorld()->GetSubsystem<UAAMassEntitySystem>()) // 0x144e5d860
	{
		UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>(); // 0x144e5d990 (returns the EntityManager)
		FMassProcessingContext ProcessingContext(EntitySubsystem->GetMutableEntityManager(), DeltaSeconds); // 0x144741040
		UE::Mass::Executor::RunProcessorsView(ToRawPtrTArrayUnsafe(PrePhysicsProcessors), ProcessingContext); // 0x14475eaf0; ~FMassProcessingContext 0x144742900
	}
}

// 0x144e5dc60
void UAAMassEntitySystem::ExecutePostPhysicsProcessors(float DeltaSeconds)
{
	if (GetWorld()->GetSubsystem<UAAMassEntitySystem>()) // 0x144e5d860
	{
		UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>(); // 0x144e5d990 (returns the EntityManager)
		FMassProcessingContext ProcessingContext(EntitySubsystem->GetMutableEntityManager(), DeltaSeconds); // 0x144741040
		UE::Mass::Executor::RunProcessorsView(ToRawPtrTArrayUnsafe(PostPhysicsProcessors), ProcessingContext); // 0x14475eaf0; ~FMassProcessingContext 0x144742900
	}
}
