// @reconstructed
// NOTE: done: all 21 UFUNCTIONs (BindLuauClasses is empty in shipping) and the clock helpers 0x1453a0960 / 0x1453a10f0 / 0x1453a11d0.
// NOTE: The clock fields (ClockStartedAt, ...) are Luau-replicated: the C++ writes go through the ULuauBehavior property bag by name, and
// NOTE: reads use the mirrored UPROPERTYs. SetLuauNumber/SetLuauBool are TODO: the bag lookup (0x14463fe20) and the setters
// NOTE: (0x144643f30 number, 0x1446443b0 bool) aren't declared by the SandboxEngine/NetVars stubs yet.
// NOTE: Server time = GameState->GetServerWorldTimeSeconds() (AGameStateBase slot 228) * 1000, truncated to float as in shipping.
// NOTE: No virtuals file (the ctor/vtable were not dumped).
#include "UGameTimeComponent.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"

double UGameTimeComponent::GetServerTimeMs() const
{
	return (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0);
}

double UGameTimeComponent::GetElapsedGameMs() const
{
	if (ClockStartedAt == 0.0)
	{
		return ClockProgress;
	}
	const double Elapsed = GetServerTimeMs() - ClockStartedAt;
	if (ClockPunishment == 0.0)
	{
		return Elapsed + ClockProgress;
	}
	if (Elapsed >= ClockPunishment)
	{
		return (Elapsed - ClockPunishment) + ClockProgress;
	}
	return ClockProgress;
}

double UGameTimeComponent::GetCountdownElapsedMs(float NowMs) const
{
	if (SecondaryStartedAt == 0.0)
	{
		return ClockProgress;
	}
	const float Now = (NowMs == 0.f) ? (float)GetServerTimeMs() : NowMs;
	return (double)Now - SecondaryStartedAt;
}

double UGameTimeComponent::GetGameClockMs(float NowMs) const
{
	const double Elapsed = (NowMs == 0.f) ? GetElapsedGameMs() : (double)NowMs;
	if (IsMainCountdown)
	{
		if (Elapsed > ClockEndLength)
		{
			return ShouldClockBounce ? Elapsed - ClockEndLength : 0.0;
		}
		return ClockEndLength - Elapsed;
	}
	if (ClockEndLength != 0.0 && Elapsed > ClockEndLength)
	{
		return ClockEndLength;
	}
	return Elapsed;
}

void UGameTimeComponent::SetLuauNumber(FName Field, float Value)
{
	// TODO(ida 0x14463fe20 + 0x144643f30): property bag (ULuauBehavior) number write
}

void UGameTimeComponent::SetLuauBool(FName Field, bool Value)
{
	// TODO(ida 0x14463fe20 + 0x1446443b0): property bag (ULuauBehavior) bool write
}

// native thunk 0x145322790 (empty body)
void UGameTimeComponent::BindLuauClasses(ULuauVM* LuauVM)
{
}

// native thunk 0x145322960, impl 0x1453a07e0
FText UGameTimeComponent::GetCountdownMinutes()
{
	const double Elapsed = GetCountdownElapsedMs();
	double Remaining = SecondaryEndLength;
	if (IsSecondaryCountdown)
	{
		Remaining = (Elapsed > SecondaryEndLength) ? 0.0 : SecondaryEndLength - Elapsed;
	}
	else if (SecondaryEndLength == 0.0 || Elapsed <= SecondaryEndLength)
	{
		Remaining = Elapsed;
	}
	const float Minutes = FMath::Fmod(Remaining * 0.00001666666666666667, 99.0);
	return FText::FromString(FString::Printf(TEXT("%02d"), (int32)Minutes));
}

// native thunk 0x1453229b0, impl 0x1453a08a0
FText UGameTimeComponent::GetCountdownSeconds()
{
	const double Elapsed = GetCountdownElapsedMs();
	double Remaining = SecondaryEndLength;
	if (IsSecondaryCountdown)
	{
		Remaining = (Elapsed > SecondaryEndLength) ? 0.0 : SecondaryEndLength - Elapsed;
	}
	else if (SecondaryEndLength == 0.0 || Elapsed <= SecondaryEndLength)
	{
		Remaining = Elapsed;
	}
	const float Seconds = FMath::Fmod(Remaining * 0.001, 60.0);
	return FText::FromString(FString::Printf(TEXT("%02d"), (int32)Seconds));
}

// native thunk 0x145322a00, impl 0x1453a0a90
FText UGameTimeComponent::GetGameMinutes()
{
	const float Minutes = FMath::Fmod(GetGameClockMs() * 0.00001666666666666667, 99.0);
	return FText::FromString(FString::Printf(TEXT("%02d"), (int32)Minutes));
}

// native thunk 0x145322a50, impl 0x1453a0b10
FText UGameTimeComponent::GetGameSeconds()
{
	const float Seconds = FMath::Fmod(GetGameClockMs() * 0.001, 60.0);
	return FText::FromString(FString::Printf(TEXT("%02d"), (int32)Seconds));
}

// native thunk 0x145322aa0, impl 0x1453a0b90
FText UGameTimeComponent::GetGameTime()
{
	const double ClockMs = GetGameClockMs();
	const float Minutes = FMath::Fmod(ClockMs * 0.00001666666666666667, 99.0);
	const FString MinutesString = FString::Printf(TEXT("%02d"), (int32)Minutes);
	const float Seconds = FMath::Fmod(ClockMs * 0.001, 60.0);
	const FString SecondsString = FString::Printf(TEXT("%02d"), (int32)Seconds);
	const float Milliseconds = FMath::Fmod(ClockMs, 1000.0);
	const FString MillisecondsString = FString::Printf(TEXT("%03d"), (int32)Milliseconds);
	const FString CentisecondsString = FString::Printf(TEXT("%02d"), FCString::Atoi(*MillisecondsString) / 10);
	return FText::FromString(MinutesString + TEXT(":") + SecondsString + TEXT(".") + CentisecondsString);
}

// native thunk 0x145322af0, impl 0x1453a10b0
float UGameTimeComponent::GetMsInGameClock()
{
	return (float)GetGameClockMs();
}

// native thunk 0x145322b70, impl 0x1453a35f0
bool UGameTimeComponent::IsCountdownRunning()
{
	if (SecondaryStartedAt == 0.0)
	{
		return false;
	}
	if (SecondaryEndLength == 0.0)
	{
		return true;
	}
	return GetCountdownElapsedMs() < SecondaryEndLength;
}

// native thunk 0x145322be0, impl 0x1453a8ef0
void UGameTimeComponent::LuaSetGameBegun(bool HasBegun)
{
	SetLuauBool(FName("HasGameBegunTemp"), HasBegun);
}

// native thunk 0x145323290, impl 0x1453b2e20
void UGameTimeComponent::PauseTimer()
{
	const double Progress = GetElapsedGameMs();
	SetLuauNumber(FName("ClockStartedAt"), 0.f);
	SetLuauNumber(FName("SecondaryStartedAt"), 0.f);
	SetLuauNumber(FName("ClockPunishment"), 0.f);
	SetLuauNumber(FName("ClockProgress"), (float)Progress);
}

// native thunk 0x1453236e0, impl 0x1453bacb0
void UGameTimeComponent::ResetTimer()
{
	SetLuauNumber(FName("ClockStartedAt"), 0.f);
	SetLuauNumber(FName("SecondaryStartedAt"), 0.f);
	SetLuauNumber(FName("ClockPunishment"), 0.f);
	SetLuauNumber(FName("ClockProgress"), 0.f);
}

// native thunk 0x145323700, impl 0x1453be150
void UGameTimeComponent::SetClockBounce(bool HasBegun)
{
	SetLuauBool(FName("ShouldClockBounce"), HasBegun);
}

// native thunk 0x145323bc0, impl 0x1453c0410
void UGameTimeComponent::SetRoundTime(double ms)
{
	SetLuauNumber(FName("ClockEndLength"), (float)ms);
}

// native thunk 0x145323c40
void UGameTimeComponent::SetTimer10Min()
{
	SetRoundTime(600000.0);
}

// native thunk 0x145323c70
void UGameTimeComponent::SetTimer1Min()
{
	SetRoundTime(60000.0);
}

// native thunk 0x145323ca0
void UGameTimeComponent::SetTimer5Min()
{
	SetRoundTime(300000.0);
}

// native thunk 0x145323d30, impl 0x1453c17b0
void UGameTimeComponent::SkipCountdown()
{
	SetLuauNumber(FName("ClockStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("SecondaryStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0) - SecondaryEndLength);
	SetLuauNumber(FName("ClockPunishment"), 0.f);
	SetLuauNumber(FName("ClockProgress"), (float)GetElapsedGameMs());
}

// native thunk 0x145323d70, impl 0x1453c1a20
void UGameTimeComponent::SkipTimerToEnd()
{
	SetLuauNumber(FName("ClockStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("SecondaryStartedAt"), 0.f);
	SetLuauNumber(FName("ClockPunishment"), 0.f);
	SetLuauNumber(FName("ClockProgress"), (float)ClockEndLength);
}

// native thunk 0x145323db0, impl 0x1453c3de0
void UGameTimeComponent::StartCountdown(double ms)
{
	SetLuauNumber(FName("SecondaryStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("SecondaryEndLength"), (float)ms);
}

// native thunk 0x145323e30, impl 0x1453c3f80
void UGameTimeComponent::StartTimer()
{
	SetLuauNumber(FName("ClockStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
}

// native thunk 0x145323e50, impl 0x1453c4060
void UGameTimeComponent::StartTimerWithCountdown(double ms)
{
	SetLuauNumber(FName("ClockStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("SecondaryStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("ClockPunishment"), (float)ms);
	SetLuauNumber(FName("ClockProgress"), (float)GetElapsedGameMs());
	SetLuauNumber(FName("SecondaryEndLength"), (float)ms);
}
