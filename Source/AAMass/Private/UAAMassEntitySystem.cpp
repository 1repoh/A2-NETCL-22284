// @reconstructed
// NOTE: The real vtable 0x1482aae38 (vtdiff) overrides the dtor, Initialize and Deinitialize. Initialize depends on UMassEntitySubsystem and creates a thread-safe shared native state object (+0x30).
// NOTE: TODO: identify the state type (0x40 bytes with a critical section) and the rest of Initialize after the allocation (0x144e5db00 onward only assigns the shared ptr).
// NOTE: Done: ExecutePrePhysicsProcessors 0x144e5dcf0, ExecutePostPhysicsProcessors 0x144e5dc60 (FMassProcessingContext + RunProcessorsView).
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the parent ctor/vtable for this class.
#include "UAAMassEntitySystem.h"
#include "MassEntitySubsystem.h"
#include "MassExecutor.h"
#include "MassProcessingTypes.h"

// 0x144e5da10
void UAAMassEntitySystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UMassEntitySubsystem::StaticClass());
	// TODO(ida 0x144e5da5d): State = MakeShareable(new FAAMassEntitySystemState) (0x40 bytes: FCriticalSection, nullptr +0x28/+0x30, false +0x38).
	//   Not constructed here until the type is identified. Shipping does not call Super::Initialize (it is empty).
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
