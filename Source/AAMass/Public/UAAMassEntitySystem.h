// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAMassTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UAAMassEntitySystem.generated.h"

class UMassProcessor;
struct FMassCommandBuffer;

// shipping size 0x60
UCLASS(Blueprintable, BlueprintType)
class AAMASS_API UAAMassEntitySystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UMassProcessor>> PrePhysicsProcessors; // 0x0040
	UPROPERTY(Transient)
	TArray<TObjectPtr<UMassProcessor>> PostPhysicsProcessors; // 0x0050

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 0x144e5da10
	virtual void Deinitialize() override;                                 // 0x144e5d8e0

	// 0x144e5dcf0 (caller 0x1453e9570): runs PrePhysicsProcessors on the world's Mass entity manager.
	void ExecutePrePhysicsProcessors(float DeltaSeconds);
	// 0x144e5dc60 (caller AAxGameState::Tick 0x1453f8eb0): runs PostPhysicsProcessors on the world's Mass entity manager.
	void ExecutePostPhysicsProcessors(float DeltaSeconds);

private:
	// +0x30: FMassCommandBuffer (0x40 bytes: AppendingCommandsCS +0x00, CommandInstances +0x28, bIsFlushing +0x38). Identified from
	// the shared-ptr deleter 0x144751900 -> ~FMassCommandBuffer 0x1447420e0 (deletes each CommandInstances entry, frees the array,
	// DeleteCriticalSection).
	TSharedPtr<FMassCommandBuffer, ESPMode::ThreadSafe> State;
};
