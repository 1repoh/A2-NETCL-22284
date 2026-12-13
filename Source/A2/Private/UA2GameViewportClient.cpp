// @reconstructed
// NOTE: Done: ctor (registers console command "a2.ui.EnablePerfHUD", lambda 0x1454fb710), FinalizeViews with the view-cache copy 0x1453e1a40.
// NOTE: Findings: Init (slot 91) is a folded thunk to the parent implementation; Tick (slot 101) is empty in the shipping vtable
// NOTE: (slot name approximate, not overridden here). Slots 120-125 are UCommonGameViewportClient's own HandleReroute*/IsKeyPriorityAboveUI.
#include "UA2GameViewportClient.h"
#include "HAL/IConsoleManager.h"
#include "Engine/LocalPlayer.h"
#include "Engine/GameInstance.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "SceneView.h"
#include "UA2GameInstance.h"

UA2GameViewportClient::UA2GameViewportClient(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("a2.ui.EnablePerfHUD"),
		TEXT("0/1, true/false"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
		{
			// delegate instance vtable 0x148574e30, Execute 0x1454aa680 -> 0x1454fb710 (log category byte 0x1496D89F8, verbosity Error)
			if (Args.Num() <= 0)
			{
				UE_LOG(LogTemp, Error, TEXT("Command a2.ui.EnablePerfHUD was missing an argument."));
				return;
			}
			const FString Arg = Args[0].ToLower(); // 0x140fce8a0
			if (Arg == TEXT("true") || Arg == TEXT("1"))
			{
				bPerfHUDEnabled = true; // +0x430
			}
			else if (Arg == TEXT("false") || Arg == TEXT("0"))
			{
				bPerfHUDEnabled = false;
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Command a2.ui.EnablePerfHUD could not understand argument '%s'."), *Args[0]);
			}
		}),
		ECVF_Default);
}

// 0x1453e1a40 (UA2GameInstance, this = the game instance): the view cache the IsXInViewFrustum helpers read. Written here as a file-local
// helper because the game instance's members it fills are public. Source fields: View +0x1690 ViewFrustum (both plane arrays copied),
// +0xB60 the view origin, +0x1528 FOV, +0x370 the projection matrix (shipping FSceneView offsets).
// NOTE: the +0xB60 / +0x370 fields are taken as ViewMatrices.GetViewOrigin() / GetProjectionMatrix() (the game instance's member names);
// the exact FSceneView members at those shipping offsets were not verified against the engine layout.
static void A2CacheSceneView(UA2GameInstance* GameInstance, const FSceneView* View)
{
	if (View == nullptr)
	{
		return;
	}
	GameInstance->ViewFrustum = View->ViewFrustum;                            // +0x210 <- +0x1690 (Planes / PermutedPlanes)
	GameInstance->ViewOrigin = View->ViewMatrices.GetViewOrigin();            // +0x410 <- +0xB60
	GameInstance->UnknownFloat428 = View->FOV;                                // +0x428 <- +0x1528
	GameInstance->ProjectionMatrix = View->ViewMatrices.GetProjectionMatrix(); // +0xC30 <- +0x370
}

// vtable slot 92, shipping 0x1454ab550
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
			A2CacheSceneView(A2GameInstance, Pair.Value); // 0x1453e1a40
			if (ULocalPlayer* LocalPlayer = Pair.Key)
			{
				if (APlayerController* PC = LocalPlayer->GetPlayerController(GetWorld()))
				{
					if (PC->PlayerCameraManager)
					{
						A2GameInstance->CacheCameraView(PC->PlayerCameraManager->GetCameraCacheView()); // vtable +0x750, 0x1453e1c10
					}
				}
			}
			return;
		}
	}
}
