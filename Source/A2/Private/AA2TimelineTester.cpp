// @reconstructed
// NOTE: (mc helper #17) all own code real: ctor 0x14535dab0, BeginPlay 0x1453629b0, Tick 0x14537ab00, GetAlpha 0x14536fba0,
// NOTE:   GetPlaybackPos 0x145370fd0, HandleTimelineUpdate 0x145372470, PlayBw/PlayFw (thunks inline FTimeline::Reverse 0x143fd74d0 / Play 0x143fd1520).
// NOTE:   dtor 0x145302a10 is implicit (~FTimeline 0x1434ca1b0, then ~AActor).
// NOTE: Findings: the tester does NOT use UASimpleTimelineComponent. It owns its own FTimeline at +0x2B0. With bUseCurve and curve set, BeginPlay
// NOTE:   binds HandleTimelineUpdate via FTimeline::AddInterpFloat 0x143fb07d0, which stores the curve value in CurveEventValue (+0x2A8).
// NOTE:   Tick's debug strings are built every frame, but their consumer (a debug print/draw call) is compiled out of shipping. Only its argument
// NOTE:   calls survive (GetPlaybackPosition, GetWorld), and they are kept 1:1 below.
#include "AA2TimelineTester.h"
#include "Curves/CurveFloat.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(AActor) == 0x298, "AActor shipping size 0x298");
static_assert(STRUCT_OFFSET(AA2TimelineTester, duration) == 0x298, "shipping 0x298");
static_assert(STRUCT_OFFSET(AA2TimelineTester, bUseCurve) == 0x29C, "shipping 0x29C");
static_assert(STRUCT_OFFSET(AA2TimelineTester, curve) == 0x2A0, "shipping 0x2A0");
static_assert(STRUCT_OFFSET(AA2TimelineTester, CurveEventValue) == 0x2A8, "shipping 0x2A8");
static_assert(STRUCT_OFFSET(AA2TimelineTester, Timeline) == 0x2B0, "shipping 0x2B0");
static_assert(sizeof(AA2TimelineTester) == 0x348, "AA2TimelineTester shipping size 0x348");
#endif

// ctor 0x14535dab0
AA2TimelineTester::AA2TimelineTester(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	duration = 5.0f;
	bUseCurve = false;
	curve = nullptr;
	CurveEventValue = 0.f;
	// Timeline: FTimeline default ctor (LengthMode TL_LastKeyFrame, Length 5, PlayRate 1).
	PrimaryActorTick.bCanEverTick = true;
}

// slot 114, 0x1453629b0
void AA2TimelineTester::BeginPlay()
{
	Super::BeginPlay();
	Timeline.SetTimelineLength(duration);
	Timeline.SetLooping(false);
	Timeline.SetTimelineLengthMode(TL_TimelineLength);
	if (bUseCurve && curve)
	{
		FOnTimelineFloat UpdateFunc;
		UpdateFunc.BindUFunction(this, FName("HandleTimelineUpdate"));
		Timeline.AddInterpFloat(curve, UpdateFunc);
	}
}

// slot 158, 0x14537ab00
void AA2TimelineTester::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Timeline.TickTimeline(DeltaSeconds);

	const FString CurveText = FString::Printf(TEXT("Curve Event-based value: %f"), CurveEventValue);
	(void)GetWorld(); // compiled-out debug output consumer: argument calls only
	const FString PosText = FString::Printf(TEXT("Playback Pos: %f"), Timeline.GetPlaybackPosition());
	(void)Timeline.GetPlaybackPosition();
	(void)GetWorld();
	const FString AlphaText = FString::Printf(TEXT("Alpha: %f"), GetAlpha());
	(void)Timeline.GetPlaybackPosition();
	(void)GetWorld();
}

// native thunk 0x145303780, impl 0x14536fba0
float AA2TimelineTester::GetAlpha() const
{
	return FMath::Clamp(FMath::GetRangePct(0.f, duration, Timeline.GetPlaybackPosition()), 0.f, 1.f);
}

// native thunk 0x145303a30, impl 0x145370fd0
float AA2TimelineTester::GetPlaybackPos() const
{
	return Timeline.GetPlaybackPosition();
}

// native thunk 0x145303b50, impl 0x145372470
void AA2TimelineTester::HandleTimelineUpdate(float curVal)
{
	CurveEventValue = curVal;
}

// native thunk 0x145304520 (FTimeline::Reverse 0x143fd74d0 inlined into the thunk)
void AA2TimelineTester::PlayBw()
{
	Timeline.Reverse();
}

// native thunk 0x145304540 (FTimeline::Play 0x143fd1520 inlined into the thunk)
void AA2TimelineTester::PlayFw()
{
	Timeline.Play();
}
