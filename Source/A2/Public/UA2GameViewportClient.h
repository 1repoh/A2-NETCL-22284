// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "CommonGameViewportClient.h"
#include "UA2GameViewportClient.generated.h"


// shipping size 0x438
UCLASS(Blueprintable, BlueprintType, Config=Engine, Transient)
class A2_API UA2GameViewportClient : public UCommonGameViewportClient
{
	GENERATED_BODY()

public:
	UA2GameViewportClient(const FObjectInitializer& ObjectInitializer);

	virtual void FinalizeViews(FSceneViewFamily* ViewFamily, const TMap<ULocalPlayer*, FSceneView*>& PlayerViewMap) override;

	// Non-reflected members (shipping +0x3F0..+0x438): a secondary interface vtable at +0x3F0 (the engine base), then +0x408 TArray
	// (12 zeroed entries), +0x418 TArray (+8 zeroed entries), +0x428 heap block of 12 bytes. NOTE: those three have no identified user in
	// this class and are not modelled.
	// +0x430: set by the "a2.ui.EnablePerfHUD" command (lambda 0x1454fb710). Name INFERRED.
	bool bPerfHUDEnabled = false;
};
