// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/EngineSubsystem.h"
#include "UImGuiDebuggable.h"
#include "Containers/Ticker.h"
#include "UA2TransitionSubsystem.generated.h"

class A2LoadingPlayer;

// shipping size 0x90
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2TransitionSubsystem : public UEngineSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// Layout (mc helper #14): UEngineSubsystem ends +0x30; IImGuiDebuggable base +0x30..+0x4F (I-vtable 0x1484C1670, no slot overridden;
	// its I-side state is written by the inlined IImGuiDebuggable ctor/dtor (ictor 0x145307b30, dtor 0x145308b90), see UImGuiDebuggable.h).
	FTSTicker::FDelegateHandle TickerHandle;           // shipping +0x50 (Initialize 0x1453ee460; only released by the dtor)
	// +0x60..+0x6B: not written by the ctor and not touched by any function of this class.
	uint8 Pad_0060[0x0C];
	int32 BlackoutTicksRemaining = 500;                // shipping +0x6C (ctor 500; Tick decrements it at full black, OnFadedToBlack sets 900)

	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<A2LoadingPlayer> LocalLoadingPlayer; // 0x0070

	UFUNCTION(BlueprintCallable, Category="A2")
	void EnterLoadingScreen(); // thunk 0x14530a040
	UFUNCTION(BlueprintCallable, Category="A2")
	void FadeFromBlack(); // thunk 0x14530a060
	UFUNCTION(BlueprintCallable, Category="A2")
	void FadeToBlack(); // thunk 0x14530a040
	UFUNCTION(BlueprintCallable, Category="A2")
	void LoadTransitionMap(); // thunk 0x1452e3e80

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88 0x1453ee460

	// Non-reflected natives (mc helper #14).
	void PullUpGame();            // 0x1453f2530 (log "PullUpGame", A2TransitionSubsystem.cpp:239); called by AVRPawn::FinishLoadingScreen 0x1454e84b0
	bool Tick(float DeltaTime);   // 0x1453f9430, FTSTicker callback bound in Initialize
	void OnFadedToBlack();        // inlined into Tick (log "OnFadedToBlack", A2TransitionSubsystem.cpp:118)
	void OnFadedFromBlack();      // inlined into Tick (log "OnFadedFromBlack", A2TransitionSubsystem.cpp:154)
	void UpdateFade();            // 0x145404c30 (name inferred): pushes FadeColorScale to the HMD compositor

	TArray<FString> UnknownStrings_0078;               // shipping +0x78 (ctor zeroes it; only the dtor touches it: stride 0x10, frees +0x00 per element)
	float FadeColorScale = 1.0f;                       // shipping +0x88 (1 = fully visible, 0 = black)
	bool bFading = false;                              // shipping +0x8C
	bool bFadingToBlack = false;                       // shipping +0x8D
	bool bFadingFromBlack = false;                     // shipping +0x8E
};
