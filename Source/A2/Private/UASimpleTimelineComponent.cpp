// @reconstructed
// NOTE: (mc helper #17) all own code real: ctor 0x1453d7e30, BeginPlay 0x1453de870, TickComponent 0x1453fc450, GetAlpha 0x1453ea2b0,
// NOTE:   GetPlaybackPos 0x1453eb280, PlayBw (thunk inlines FTimeline::Reverse 0x143fd74d0), PlayFw (thunk inlines FTimeline::Play 0x143fd1520),
// NOTE:   TickManual 0x145402800. dtor 0x14530d9f0 is implicit (~FTimeline 0x1434ca1b0, then ~UActorComponent).
// NOTE: Findings: the component wraps a plain (non-reflected) FTimeline at +0xB0. Engine helpers: 0x141f77e80 FTimeline::GetPlaybackPosition,
// NOTE:   0x143fdcc30 FTimeline::TickTimeline, 0x143fda400 SetTimelineLength, 0x143fd8ee0 SetLooping, 0x143fda470 SetTimelineLengthMode.
// NOTE:   GetAlpha = Clamp(GetRangePct(0, duration, pos), 0, 1) (IsNearlyZero 1e-8 branch, Min-then-Max, verified at 0x1453ea2b0).
// NOTE:   bDebug output: the strings are built, but their consumer (a debug print/draw call) is compiled out of shipping. Only its argument
// NOTE:   calls survive (GetPlaybackPosition, GetWorld), and they are kept 1:1 below.
#include "UASimpleTimelineComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UActorComponent) == 0xA8, "UActorComponent shipping size 0xA8");
static_assert(sizeof(FTimeline) == 0x98, "FTimeline shipping size 0x98");
static_assert(STRUCT_OFFSET(UASimpleTimelineComponent, duration) == 0xA8, "shipping 0xA8");
static_assert(STRUCT_OFFSET(UASimpleTimelineComponent, bManualTick) == 0xAC, "shipping 0xAC");
static_assert(STRUCT_OFFSET(UASimpleTimelineComponent, bDebug) == 0xAD, "shipping 0xAD");
static_assert(STRUCT_OFFSET(UASimpleTimelineComponent, Timeline) == 0xB0, "shipping 0xB0");
static_assert(sizeof(UASimpleTimelineComponent) == 0x148, "UASimpleTimelineComponent shipping size 0x148");
#endif

// ctor 0x1453d7e30
UASimpleTimelineComponent::UASimpleTimelineComponent()
{
	duration = 0.5f;
	bManualTick = true;
	bDebug = false;
	// Timeline: FTimeline default ctor (LengthMode TL_LastKeyFrame, Length 5, PlayRate 1).
	PrimaryComponentTick.bCanEverTick = !bManualTick;
}

// slot 118, 0x1453de870
void UASimpleTimelineComponent::BeginPlay()
{
	Super::BeginPlay();
	Timeline.SetTimelineLength(duration);
	Timeline.SetLooping(false);
	Timeline.SetTimelineLengthMode(TL_TimelineLength);
}

// slot 121, 0x1453fc450
void UASimpleTimelineComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	if (!bManualTick)
	{
		Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
		Timeline.TickTimeline(DeltaTime);
		if (bDebug)
		{
			const FString PosText = FString::Printf(TEXT("Playback Pos: %f"), Timeline.GetPlaybackPosition());
			(void)Timeline.GetPlaybackPosition(); // compiled-out debug output consumer: argument calls only
			(void)GetWorld();
			const FString AlphaText = FString::Printf(TEXT("Alpha: %f"), GetAlpha());
			(void)Timeline.GetPlaybackPosition();
			(void)GetWorld();
		}
	}
}

// native thunk 0x14530f100, impl 0x1453ea2b0
float UASimpleTimelineComponent::GetAlpha() const
{
	return FMath::Clamp(FMath::GetRangePct(0.f, duration, Timeline.GetPlaybackPosition()), 0.f, 1.f);
}

// native thunk 0x14530f200, impl 0x1453eb280
float UASimpleTimelineComponent::GetPlaybackPos() const
{
	return Timeline.GetPlaybackPosition();
}

// native thunk 0x14530f830 (FTimeline::Reverse 0x143fd74d0 inlined into the thunk)
void UASimpleTimelineComponent::PlayBw()
{
	Timeline.Reverse();
}

// native thunk 0x14530f850 (FTimeline::Play 0x143fd1520 inlined into the thunk)
void UASimpleTimelineComponent::PlayFw()
{
	Timeline.Play();
}

// native thunk 0x1453104c0, impl 0x145402800
void UASimpleTimelineComponent::TickManual(float DeltaTime)
{
	Timeline.TickTimeline(DeltaTime);
	if (bDebug)
	{
		const FString PosText = FString::Printf(TEXT("Playback Pos: %f"), Timeline.GetPlaybackPosition());
		(void)Timeline.GetPlaybackPosition(); // compiled-out debug output consumer: argument calls only
		(void)GetWorld();
		const FString AlphaText = FString::Printf(TEXT("Alpha: %f"), GetAlpha());
		(void)Timeline.GetPlaybackPosition();
		(void)GetWorld();
	}
}
