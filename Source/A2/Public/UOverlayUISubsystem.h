// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UOverlayUISubsystem.generated.h"

class UWebBrowser;

// shipping size 0xA0
UCLASS(Blueprintable, BlueprintType)
class A2_API UOverlayUISubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	// +0x40 non-reflected: Tick 0x1454885d0 only runs while set; Initialize 0x14546a630 and HideOverlay 0x145468e20 clear it,
	// OnOverlayServerUp 0x145459f70 sets it. Name INFERRED.
	bool bOverlayActive = false;

	UPROPERTY(Instanced)
	TObjectPtr<UWebBrowser> Browser; // 0x0048

	// +0x50 non-reflected: the frame buffer of Tick (ctor 0x14532f3e0 -> FReplayFrame ctor 0x145454e10).
	FReplayFrame LatestFrame;

	UFUNCTION()
	void HandleOnConsoleMessage(const FString& Message, const FString& Source, int32 Line); // thunk 0x145330710

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	// Overlay control used by the spectator pawn's UI toggles (0x1454d1110 / 0x1454d10a0). Names INFERRED.
	void ReloadOverlay();      // 0x14547b280: Browser->LoadURL(Browser->GetUrl())
	void ShowOverlay();        // 0x145484750: probes the overlay URL (HTTP GET), OnOverlayServerUp when it answers
	void HideOverlay();        // 0x145468e20
	void OnOverlayServerUp();  // 0x145459f70: creates/points the browser widget at the overlay URL and shows it
};
