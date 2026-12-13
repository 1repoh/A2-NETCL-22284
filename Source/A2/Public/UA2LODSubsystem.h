// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2LODSubsystem.generated.h"

class APawn;
class UA2GameInstance;
class UA2LODComponent;

// Non-reflected 16-byte entry of UA2LODSubsystem::LODEntries (shipping +0x50).
struct FA2LODSubsystemEntry
{
	UA2LODComponent* Component = nullptr; // +0x0
	float UpdateAccumulator = 0.f;        // +0x8 (an update runs when it reaches 1)
	float UpdateRate = 1.f;               // +0xC (updates per second, 2..46 by distance)
};

// shipping size 0x70
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2LODSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TWeakObjectPtr<APawn> Pawn; // 0x0044
	UPROPERTY()
	TObjectPtr<UA2GameInstance> GameInstance; // 0x0068

	virtual void OnWorldBeginPlay(UWorld& InWorld) override; // slot 91, 0x1454ba8c0
	virtual void Tick(float DeltaTime) override; // FTickableGameObject slot 0, 0x1454cd820
	virtual TStatId GetStatId() const override;

	// 0x1454a47a0: refreshes one component's distance/visibility and the entry's update rate.
	void UpdateLODComponent(FA2LODSubsystemEntry& Entry, const FVector& ViewerLocation, bool bForceVisible);

	// Public because UA2LODComponent::BeginPlay/EndPlay (inlined in shipping) add/remove their entries directly.
	bool bIsListenServer = false; // shipping +0x40
	TArray<FA2LODSubsystemEntry> LODEntries; // shipping +0x50
	int32 NextEntryIndex = 0; // shipping +0x60 (round-robin cursor)
};
