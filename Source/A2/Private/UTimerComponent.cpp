// @reconstructed
// NOTE: Done (mc helper #30): ctor 0x14538c950 (default ctor, ictor 0x145348fb0), BeginPlay (slot 118, 0x145396120), TickComponent
// NOTE:   (slot 121, 0x1453c9d60), ULuauBehavior slots 199 (0x145391110, jmp Super), 200 (0x1453989f0), 202 (0x1453a63c0), 203 (0x1453a7280,
// NOTE:   jmp Super), Start 0x1453c3ce0, StartCountUpFromZero 0x1453c3d70, StopAndResetTimer 0x1453c4310, text helper 0x1453a1370.
// NOTE:   Dtor 0x14534a000 is compiler-generated. I-side IImGuiDebuggable (+0x450, I-vtable 0x1485470E8): defaults + UHT thunk only.
// NOTE: Layout: IImGuiDebuggable tail +0x458..+0x46F (I-side state, UImGuiDebuggable.h); timer state +0x4A8..+0x4BA (names from the "timerStartedTime" /
// NOTE:   "countingDown" / "countingUp" / "timerRunning" net vars added by slot 202). Offsets + sizeof 0x4C0 asserted below.
// NOTE: Findings: the vtable call +0x3D8 is UActorComponent::SetComponentTickEnabled (slot 123); UWorld +0x160 = GameState, its vtable
// NOTE:   +0x720 = AGameStateBase::GetServerWorldTimeSeconds (slot 228). 0x14116c580 = CRT snprintf (narrow "%02d"/"%03d", count 4).
// NOTE:   0x143232340 = FMulticastScriptDelegate::ProcessMulticastDelegate<UObject>(nullptr) = Finished.Broadcast().
#include "UTimerComponent.h"
#include "UAxTextRenderComponent.h"
#include "NetworkedVariable.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include <stdio.h>
#include <math.h>

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UTimerComponent, ImGuiRegistration) == 0x458, "UTimerComponent IImGuiDebuggable +0x450: ImGuiRegistration +0x458");
static_assert(STRUCT_OFFSET(UTimerComponent, TimerTextArrayToUpdate) == 0x470, "UTimerComponent::TimerTextArrayToUpdate +0x470");
static_assert(STRUCT_OFFSET(UTimerComponent, bTextIncludeMilliseconds) == 0x480, "UTimerComponent::bTextIncludeMilliseconds +0x480");
static_assert(STRUCT_OFFSET(UTimerComponent, Finished) == 0x488, "UTimerComponent::Finished +0x488");
static_assert(STRUCT_OFFSET(UTimerComponent, Finished2) == 0x498, "UTimerComponent::Finished2 +0x498");
static_assert(STRUCT_OFFSET(UTimerComponent, TimeRemaining) == 0x4A8, "UTimerComponent::TimeRemaining +0x4A8");
static_assert(STRUCT_OFFSET(UTimerComponent, TimerLength) == 0x4AC, "UTimerComponent::TimerLength +0x4AC");
static_assert(STRUCT_OFFSET(UTimerComponent, StartTime) == 0x4B0, "UTimerComponent::StartTime +0x4B0");
static_assert(STRUCT_OFFSET(UTimerComponent, ElapsedMs) == 0x4B4, "UTimerComponent::ElapsedMs +0x4B4");
static_assert(STRUCT_OFFSET(UTimerComponent, bTimerRunning) == 0x4B8, "UTimerComponent::bTimerRunning +0x4B8");
static_assert(STRUCT_OFFSET(UTimerComponent, bCountingUp) == 0x4B9, "UTimerComponent::bCountingUp +0x4B9");
static_assert(STRUCT_OFFSET(UTimerComponent, bCountingDown) == 0x4BA, "UTimerComponent::bCountingDown +0x4BA");
static_assert(sizeof(UTimerComponent) == 0x4C0, "UTimerComponent shipping size 0x4C0");
#endif

// 0x14538c950
UTimerComponent::UTimerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("timer");
}

// slot 118, 0x145396120
void UTimerComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1446cc040

	TArray<USceneComponent*> Children;
	GetChildrenComponents(true, Children); // 0x1437db1e0
	for (USceneComponent* Child : Children)
	{
		if (Child && Child->IsA<UAxTextRenderComponent>()) // StaticClass 0x145301330
		{
			TimerTextArrayToUpdate.Add(static_cast<UAxTextRenderComponent*>(Child));
		}
	}
}

// slot 121, 0x1453c9d60
void UTimerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	if (!bTimerRunning)
	{
		SetComponentTickEnabled(false);
	}
	if (bTimerRunning)
	{
		if (bCountingDown)
		{
			TimeRemaining -= DeltaTime;
			if (TimeRemaining <= 0.0f)
			{
				TimeRemaining = 0.0f;
				bTimerRunning = false;
				Finished.Broadcast();
			}
		}
		else if (bCountingUp)
		{
			const float ServerTime = (float)GetWorld()->GetGameState()->GetServerWorldTimeSeconds();
			ElapsedMs = (ServerTime - StartTime) * 1000.0f;
			for (UAxTextRenderComponent* Text : TimerTextArrayToUpdate)
			{
				Text->SetText(GetTimerText()); // 0x14382e450
			}
		}
	}
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // UActorComponent::TickComponent 0x14372c3c0
}

// slot 199, 0x145391110: tail jump to ULuauBehavior's body.
void UTimerComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
}

// slot 200, 0x1453989f0
void UTimerComponent::LuauSlot200_UnbindNetVars()
{
	Super::LuauSlot200_UnbindNetVars(); // 0x1446cd5e0
	SetComponentTickEnabled(false);
	TimeRemaining = 0.0f;
	bTimerRunning = false;
	bCountingUp = false;
	bCountingDown = false;
	StartTime = 0.0f;
	TimerTextArrayToUpdate.Empty(); // Num = 0; ResizeTo(0) 0x140fb5740 when Max != 0
}

// slot 202, 0x1453a63c0: Super, then 4 net vars are added to Properties.
void UTimerComponent::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot202_ApplyDefaults(Defaults, Properties); // 0x1446e4b00
	{
		// Malloc 0x48 (null-checked new): 0x14464c150 type 3, vtable 0x148021310, +0x38 = 0.0f, +0x3C = 0.
		FNetworkedNumber* Node = new FNetworkedNumber(FName("timerStartedTime"), 0.0f);
		NetVarTrackNumberAllocation(Node); // 0x144647db0
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index); // 0x141031ca0
	}
	{
		// Malloc 0x40 (null-checked new): 0x14464c150 type 2, vtable 0x148021308, +0x38 = false, +0x3C = 0.
		FNetworkedBool* Node = new FNetworkedBool(FName("countingDown"), false);
		NetVarTrackBoolAllocation(Node); // 0x144647ed0
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index);
	}
	{
		FNetworkedBool* Node = new FNetworkedBool(FName("countingUp"), false);
		NetVarTrackBoolAllocation(Node);
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index);
	}
	{
		FNetworkedBool* Node = new FNetworkedBool(FName("timerRunning"), false);
		NetVarTrackBoolAllocation(Node);
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index);
	}
}

// slot 203, 0x1453a7280: tail jump to ULuauBehavior's body.
void UTimerComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot203_BuildDefaults(Defaults); // 0x1446e56d0
}

// 0x1453a1370. Shipping repeats the formatting code in each of the 3 branches; only the minutes/seconds source differs.
FText UTimerComponent::GetTimerText() const
{
	float MinutesSource;
	float SecondsSource;
	if (bCountingDown)
	{
		MinutesSource = TimerLength - ElapsedMs;
		SecondsSource = TimerLength - ElapsedMs;
	}
	else if (bCountingUp)
	{
		MinutesSource = ElapsedMs + TimerLength;
		SecondsSource = TimerLength + ElapsedMs;
	}
	else
	{
		MinutesSource = ElapsedMs;
		SecondsSource = ElapsedMs;
	}

	char Buffer[4];
	snprintf(Buffer, 4, "%02d", (int32)fmodf(MinutesSource * 0.000016666667f, 99.0f));
	const FString Minutes(Buffer);
	snprintf(Buffer, 4, "%02d", (int32)fmodf(SecondsSource * 0.001f, 60.0f));
	const FString Seconds(Buffer);

	FString TimeString;
	if (bTextIncludeMilliseconds)
	{
		snprintf(Buffer, 4, "%03d", (int32)fmodf(TimerLength + ElapsedMs, 1000.0f));
		const FString Milliseconds(Buffer);
		const FString Hundredths = FString::Printf(TEXT("%02d"), FCString::Atoi(*Milliseconds) / 10);
		TimeString = Minutes + FString(TEXT(":")) + Seconds + FString(".") + Hundredths;
	}
	else
	{
		TimeString = Minutes + FString(TEXT(":")) + Seconds;
	}
	return FText::FromString(TimeString); // 0x1410502c0
}

// native thunk 0x145355890, impl 0x1453c3ce0
void UTimerComponent::Start(float length)
{
	SetComponentTickEnabled(true);
	TimeRemaining = length;
	TimerLength = length;
	if (!bTimerRunning)
	{
		bTimerRunning = true;
		bCountingUp = false;
		bCountingDown = true;
	}
	StartTime = (float)GetWorld()->GetGameState()->GetServerWorldTimeSeconds();
}

// native thunk 0x145355910, impl 0x1453c3d70
void UTimerComponent::StartCountUpFromZero()
{
	SetComponentTickEnabled(true);
	const float ServerTime = (float)GetWorld()->GetGameState()->GetServerWorldTimeSeconds();
	bTimerRunning = true;
	bCountingUp = true;
	TimeRemaining = 0.0f;
	ElapsedMs = 0.0f;
	bCountingDown = false;
	StartTime = ServerTime;
}

// native thunk 0x145355930, impl 0x1453c4310
void UTimerComponent::StopAndResetTimer()
{
	StartTime = 0.0f;
	ElapsedMs = 0.0f;
	TimeRemaining = 0.0f;
	bTimerRunning = false;
	bCountingUp = false;
	bCountingDown = false;
	for (UAxTextRenderComponent* Text : TimerTextArrayToUpdate)
	{
		Text->SetText(GetTimerText()); // 0x14382e450
	}
}
