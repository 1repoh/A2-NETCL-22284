// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UInstantReplaySubsystem.generated.h"

class AActor;
class AInstantReplaySubsystemBridge;
class APlayerRenderer;

/** Non-reflected parameter block of StartInstantReplay 0x145484b00 (built on the stack by StartInstantReplayFromBP 0x145484d80). */
struct FInstantReplayParams
{
	double SecondsBefore = 0.0; // +0x00 (BP: 4.0)
	double SecondsAfter = 0.0;  // +0x08 (BP: 1.0)
	float StartDelay = 0.f;     // +0x10 (BP: 0.5f) -> FInstantReplayPlayback +0x00
	float EndDelay = 0.f;       // +0x14 (BP: 0.0f) -> FInstantReplayPlayback +0x04
	int32 Arena = 0;            // +0x18 -> FInstantReplayPlayback +0x78
};

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType)
class A2_API UInstantReplaySubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual TStatId GetStatId() const override
	{
		RETURN_QUICK_DECLARE_CYCLE_STAT(UInstantReplaySubsystem, STATGROUP_Tickables);
	}

public:
	UInstantReplaySubsystem(); // ctor 0x14532a920

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x14546a540
	virtual void OnWorldBeginPlay(UWorld& InWorld) override; // slot 91, 0x145472a80
	virtual void Tick(float DeltaTime) override; // FTickableGameObject::Tick (this+0x30 vtable), 0x145487810

	// Non-reflected: pointers into the UA2Config value block (instantReplaySettings), set in the ctor.
	const float* CfgNotablePlayerDistance = nullptr; // shipping +0x48 (key global 0x149C54FAC)
	const bool* CfgEnabled = nullptr; // shipping +0x50 (key global 0x149C54FB4)
	const bool* CfgPlayOnGoal = nullptr; // shipping +0x58 (key global 0x149C54FB0; gates StartInstantReplay)
	const bool* CfgHighQuality = nullptr; // shipping +0x60 (key global 0x149C54FB8; HQ vs LQ player renderer class in Tick)

	// Non-reflected, copied from the UReplaySubsystemSettings CDO in Initialize.
	TSubclassOf<APlayerRenderer> InstantReplayPlayerRendererClassLQ; // shipping +0x78 (settings +0x58)
	TSubclassOf<APlayerRenderer> InstantReplayPlayerRendererClass; // shipping +0x80 (settings +0x50)
	TSubclassOf<AActor> InstantReplayBallRendererClass; // shipping +0xA0 (settings +0x60)

	// Non-reflected: renderers handed out this frame (pool sizes for the next frame's resize).
	int32 NumPlayerRenderersUsed = 0; // shipping +0x98
	int32 NumBallRenderersUsed = 0; // shipping +0x9C

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AInstantReplaySubsystemBridge> Bridge; // 0x0040
	UPROPERTY()
	TArray<FInstantReplayPlayback> InstantReplays; // 0x0068
	UPROPERTY()
	TArray<TObjectPtr<APlayerRenderer>> PlayerRenderers; // 0x0088
	UPROPERTY()
	TArray<TObjectPtr<AActor>> BallRenderers; // 0x00A8

	UFUNCTION(BlueprintCallable, Category="A2")
	void StartInstantReplayFromBP(int32 Arena); // thunk 0x14532d490

	/** shipping 0x145482a40 (thunk: 0x145482840(this, 30.0f)); bound by AVRPlayerController::SetupInputComponent to inputSaveInstantReplay (Triggered). */
	void SaveInstantReplay();

	/** 0x145484b00 (InstantReplaySubsystem.cpp:46). Shipping also receives an unused pointer in rdx (the caller passes an uninitialized 0x78-byte stack buffer). */
	void StartInstantReplay(const FInstantReplayParams& Params);

private:
	/** 0x145482840: writes the live replay buffer to <replay dir>/InstantReplays/<UtcNow>.a2replay. Seconds (30.0f from the thunk) is unused. Name inferred. */
	void SaveLiveReplay(float Seconds);
	/** 0x145473880: refills Playback.NotablePlayerIndices with players near a ball of Playback.Arena, in 1 s steps. Name inferred. */
	void FindNotablePlayers(FInstantReplayPlayback& Playback);
};
