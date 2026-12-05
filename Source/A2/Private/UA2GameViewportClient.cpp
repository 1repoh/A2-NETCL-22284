// @reconstructed
// NOTE: first pass. Done: ctor (registers console command "a2.ui.EnablePerfHUD"), FinalizeViews structure.
// NOTE: Left: perf-HUD command lambda body (delegate instance vtable 0x148574e30), the non-reflected perf-HUD members at +0x3F0..+0x438,
// NOTE: and the UA2GameInstance calls in FinalizeViews (0x1453e1a40, 0x1453e1c10). IDA was down during this pass.
// NOTE: Findings: Init (slot 91) is a folded thunk to the parent implementation; Tick (slot 101) is empty in the shipping vtable
// NOTE: (slot name approximate, not overridden here). Slots 120-125 are UCommonGameViewportClient's own HandleReroute*/IsKeyPriorityAboveUI.
#include "UA2GameViewportClient.h"
#include "HAL/IConsoleManager.h"
#include "Engine/LocalPlayer.h"
#include "Engine/GameInstance.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "UA2GameInstance.h"

UA2GameViewportClient::UA2GameViewportClient(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("a2.ui.EnablePerfHUD"),
		TEXT("0/1, true/false"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
		{
			// TODO(ida 0x148574e30): lambda body (toggles the perf HUD state held in the non-reflected members)
		}),
		ECVF_Default);
}

void UA2GameViewportClient::FinalizeViews(FSceneViewFamily* ViewFamily, const TMap<ULocalPlayer*, FSceneView*>& PlayerViewMap)
{
	UA2GameInstance* A2GameInstance = Cast<UA2GameInstance>(GetGameInstance());
	if (!A2GameInstance)
	{
		return;
	}
	for (const TPair<ULocalPlayer*, FSceneView*>& Pair : PlayerViewMap)
	{
		if (Pair.Value)
		{
			// TODO(ida 0x1453e1a40): A2GameInstance->???(Pair.Value)
			if (ULocalPlayer* LocalPlayer = Pair.Key)
			{
				if (APlayerController* PC = LocalPlayer->GetPlayerController(GetWorld()))
				{
					if (PC->PlayerCameraManager)
					{
						// TODO(ida 0x1453e1c10): A2GameInstance->???(<struct built from PlayerCameraManager vtable +0x750 result>)
					}
				}
			}
			return;
		}
	}
}
