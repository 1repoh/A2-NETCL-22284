// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2PlayerEntitySubsystem.generated.h"

class UA2PlayerEntity;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2PlayerEntitySubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1453ee140
	virtual void Deinitialize() override;                                 // slot 89, 0x1453e7a70

	/** shipping 0x1453f2e90 (folded body: plain Add to PlayerEntities, no uniqueness check). Called by UA2PlayerEntity::BeginPlay. */
	void RegisterPlayerEntity(UA2PlayerEntity* PlayerEntity);
	/** shipping 0x145404120 (folded body: Remove every match from PlayerEntities). Called by UA2PlayerEntity::EndPlay. */
	void UnregisterPlayerEntity(UA2PlayerEntity* PlayerEntity);

	// Non-reflected members (shipping offsets), used by UA2MassApplyRenderDataProcessor::Execute
	// +0x30: ctor 0x1452f3b10 zeroes +0x30/+0x38; dtor 0x1452f5230 frees the data pointer at +0x30 (mc helper #23: the
	// registered UA2PlayerEntity pointers, filled by 0x1453f2e90 / emptied by 0x145404120). Was Pad_0030 (layout: nfix #1).
	TArray<UA2PlayerEntity*> PlayerEntities;      // shipping +0x30
	int32 RenderUpdateCursor = 0;                 // shipping +0x40 (advanced by EntitiesPerFrame each frame, wraps)
	int32 RenderUpdateCounter = 0;                // shipping +0x44 (reset each frame)
	float ClosestUnprocessedDistance = FLT_MAX;   // shipping +0x48 (ctor 0x1452f3b10 stores FLT_MAX) (FLT_MAX-seeded minimum from the last frame)
};
