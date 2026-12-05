// NOTE: mc helper #14: every own function is real except ONE call in UpdateFade (TODO below). Original file A2\Private\Game\A2TransitionSubsystem.cpp.
// NOTE:   Real: EnterLoadingScreen 0x1453e1920, FadeToBlack (thunk 0x14530a040 calls the same ICF-folded body), FadeFromBlack 0x1453e9810,
// NOTE:   LoadTransitionMap (thunk 0x1452e3e80 calls the empty COMDAT 0x140f9a450), Initialize (slot 88, 0x1453ee460), PullUpGame 0x1453f2530,
// NOTE:   Tick 0x1453f9430 (FTSTicker callback; inlines FadeFromBlack, OnFadedToBlack, OnFadedFromBlack), UpdateFade 0x145404c30.
// NOTE:   Ctor: none declared. Ictor 0x145307b30 calls the default UEngineSubsystem ctor 0x143f6ec30 and only sets member defaults
// NOTE:   (+0x6C = 500, +0x88 = 1.0f, the rest zero), which are the in-class initializers. Dtor 0x145308b90 (slot 0) is compiler-generated
// NOTE:   (TArray<FString> +0x78, TWeakPtr ticker handle +0x50, IImGuiDebuggable tail); it does NOT remove the ticker.
// NOTE: LEFT: UpdateFade's UOculusXRFunctionLibrary::SetColorScaleAndOffset call (0x144f16f50): the A2 module does not depend on OculusXRHMD
// NOTE:   (A2Stubs stand-in). Needs "OculusXRHMD" in A2's deps (extra_module_deps.json + A2.Build.cs, Theo's call), then uncomment.
// NOTE: Findings: 0x1499BAD80 = GUsingNullRHI (GRHIGlobals.UsingNullRHI; only writer is RHIInit's "NullRHI" path 0x142cb83b5).
// NOTE:   GEngine+0xE40 = XRSystem. 0x14735CB70 = FLinearColor::Black (White/Gray/Black/Transparent at 0x14735CB50..80).
// NOTE:   0x1452ee240 = A2LoadingPlayer::OnTick UHT caller. 0x1453cf740 = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>().
#include "UA2TransitionSubsystem.h"
#include "A2LoadingPlayer.h"
#include "Engine/Engine.h"
#include "IXRTrackingSystem.h"
#include "RHIGlobals.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, ImGuiRegistration) == 0x38, "UA2TransitionSubsystem IImGuiDebuggable +0x30: ImGuiRegistration +0x38");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, TickerHandle) == 0x50, "UA2TransitionSubsystem::TickerHandle +0x50");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, Pad_0060) == 0x60, "UA2TransitionSubsystem::Pad_0060 +0x60");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, BlackoutTicksRemaining) == 0x6C, "UA2TransitionSubsystem::BlackoutTicksRemaining +0x6C");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, LocalLoadingPlayer) == 0x70, "UA2TransitionSubsystem::LocalLoadingPlayer +0x70");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, UnknownStrings_0078) == 0x78, "UA2TransitionSubsystem::UnknownStrings_0078 +0x78");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, FadeColorScale) == 0x88, "UA2TransitionSubsystem::FadeColorScale +0x88");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, bFading) == 0x8C, "UA2TransitionSubsystem::bFading +0x8C");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, bFadingToBlack) == 0x8D, "UA2TransitionSubsystem::bFadingToBlack +0x8D");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, bFadingFromBlack) == 0x8E, "UA2TransitionSubsystem::bFadingFromBlack +0x8E");
static_assert(sizeof(UA2TransitionSubsystem) == 0x90, "UA2TransitionSubsystem size 0x90");
#endif

// slot 88 (USubsystem::Initialize), 0x1453ee460. No parent call in the binary (USubsystem::Initialize is an empty inline).
void UA2TransitionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	// FTickerDelegate::CreateUObject (instance vtable 0x147A54010, method 0x1453f9430); AddTicker 0x140fc0a90 with delay 0.0f (xmm3 = 0).
	TickerHandle = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this, &UA2TransitionSubsystem::Tick));
}

// 0x1453f9430
bool UA2TransitionSubsystem::Tick(float DeltaTime)
{
	const float ClampedDeltaTime = FMath::Min(DeltaTime, 0.05f); // minss 0x14741C018 (0x3D4CCCCD)

	if (LocalLoadingPlayer)
	{
		LocalLoadingPlayer->OnTick(ClampedDeltaTime); // UHT caller 0x1452ee240
	}

	if (FadeColorScale == 0.0f)
	{
		if (BlackoutTicksRemaining-- <= 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Faded from black because the game hit loading blackout time limit"));
			FadeFromBlack(); // inlined
		}
	}

	if (bFading)
	{
		if (bFadingFromBlack)
		{
			FadeColorScale += ClampedDeltaTime * 2.0f; // emitted as (d + d) + FadeColorScale
			if (FadeColorScale >= 1.0f)
			{
				FadeColorScale = 1.0f;
				bFading = false;
				bFadingFromBlack = false;
				OnFadedFromBlack(); // inlined
			}
		}
		if (bFadingToBlack)
		{
			FadeColorScale -= ClampedDeltaTime * 2.0f;
			if (FadeColorScale <= 0.0f) // comiss/ja: !(FadeColorScale > 0)
			{
				FadeColorScale = 0.0f;
				bFading = false;
				bFadingToBlack = false;
				OnFadedToBlack(); // inlined
			}
		}
		UpdateFade();
	}
	return true;
}

// inlined into Tick 0x1453f9578 (A2TransitionSubsystem.cpp:118)
void UA2TransitionSubsystem::OnFadedToBlack()
{
	UE_LOG(LogTemp, Warning, TEXT("OnFadedToBlack"));
	BlackoutTicksRemaining = 900;
}

// inlined into Tick 0x1453f9523 (A2TransitionSubsystem.cpp:154)
void UA2TransitionSubsystem::OnFadedFromBlack()
{
	UE_LOG(LogTemp, Warning, TEXT("OnFadedFromBlack"));
}

// 0x145404c30
void UA2TransitionSubsystem::UpdateFade()
{
	if (GEngine && GEngine->XRSystem.IsValid() && !GUsingNullRHI)
	{
		// TODO(ida 0x145404c53): the A2 module does not depend on OculusXRHMD, so this call can't be linked yet. Shipping code:
		// UOculusXRFunctionLibrary::SetColorScaleAndOffset(FLinearColor(FadeColorScale, FadeColorScale, FadeColorScale, 1.0f), FLinearColor::Black, false); // 0x144f16f50
	}
}

// native thunk 0x14530a040, impl 0x1453e1920
void UA2TransitionSubsystem::EnterLoadingScreen()
{
	bFading = true;
	bFadingToBlack = true;
	bFadingFromBlack = false;
	UpdateFade();
}

// 0x1453e9810
void UA2TransitionSubsystem::FadeFromBlack()
{
	if (!bFadingFromBlack)
	{
		UE_LOG(LogTemp, Log, TEXT("FadeFromBlack"));
	}
	bFading = true;
	bFadingToBlack = false;
	bFadingFromBlack = true;
	UpdateFade();
}

// native thunk 0x14530a040: same body as EnterLoadingScreen (the linker folded the identical bodies into 0x1453e1920).
void UA2TransitionSubsystem::FadeToBlack()
{
	bFading = true;
	bFadingToBlack = true;
	bFadingFromBlack = false;
	UpdateFade();
}

// native thunk 0x1452e3e80: calls the empty COMDAT 0x140f9a450, so the body is empty.
void UA2TransitionSubsystem::LoadTransitionMap()
{
}

// 0x1453f2530
void UA2TransitionSubsystem::PullUpGame()
{
	UE_LOG(LogTemp, Log, TEXT("PullUpGame"));
	FadeFromBlack(); // inlined
}
