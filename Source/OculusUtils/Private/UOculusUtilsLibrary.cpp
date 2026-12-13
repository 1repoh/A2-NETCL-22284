// @reconstructed
// NOTE: All three functions are reconstructed. Source: OculusUtilsLibrary.cpp (plugin OculusUtils). Log category LogOculusUtils (byte_149C641B8); the messages are Display (verbosity 4).
// NOTE: SortComponentsByName: shipping uses an inlined Algo::Sort with a case-sensitive wide compare of FName::ToString (pred 0x144743370).
// NOTE: TickUntil: the latent action (vtable 0x14864ED40, 32 bytes) fires its output link every frame until the Break pin sets bBreak (+0x1C).
#include "UOculusUtilsLibrary.h"
#include "UBuildInfo.h"
#include "Components/ActorComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "LatentActions.h"
#include "Algo/Sort.h"

DEFINE_LOG_CATEGORY_STATIC(LogOculusUtils, Log, All);

namespace
{
	// vtable 0x14864ED40: dtor 0x143a07180, UpdateOperation 0x14575a440
	class FTickUntilAction : public FPendingLatentAction
	{
	public:
		FName ExecutionFunction;      // +0x08
		int32 OutputLink;             // +0x10
		FWeakObjectPtr CallbackTarget; // +0x14
		bool bBreak = false;          // +0x1C

		explicit FTickUntilAction(const FLatentActionInfo& LatentInfo)
			: ExecutionFunction(LatentInfo.ExecutionFunction)
			, OutputLink(LatentInfo.Linkage)
			, CallbackTarget(LatentInfo.CallbackTarget)
		{
		}

		virtual void UpdateOperation(FLatentResponse& Response) override
		{
			if (bBreak)
			{
				Response.DoneIf(true);
				return;
			}
			Response.TriggerLink(ExecutionFunction, OutputLink, CallbackTarget);
		}
	};
}

// native thunk 0x14575a4d0 (impl 0x14575a080)
bool UOculusUtilsLibrary::GetOculusBuildInfo(FString& SourceControlChangelist, FString& BuildDateTimeString)
{
	const UBuildInfo* BuildInfo = GetDefault<UBuildInfo>();
	if (!BuildInfo)
	{
		SourceControlChangelist = TEXT("Unknown Changelist");
		BuildDateTimeString = TEXT("Unknown Build Time");
		return false;
	}

	SourceControlChangelist = BuildInfo->PackageChangelist;
	UE_LOG(LogOculusUtils, Display, TEXT("Build Info - source control changelist: \"%s\""), *SourceControlChangelist);

	FString DatePart, TimePart;
	int32 Date = 0, Time = 0;
	const bool bParsed = BuildInfo->PackageDateAndTime.Split(TEXT(" "), &DatePart, &TimePart)
		&& LexTryParseString(Date, *DatePart)
		&& LexTryParseString(Time, *TimePart);

	if (bParsed)
	{
		UE_LOG(LogOculusUtils, Display, TEXT("Build Info - parsed package date %d and time %d"), Date, Time);
		// Date is YYYYMMDD and Time is HHMMSS.
		const FDateTime BuildTime(Date / 10000, (Date / 100) % 100, Date % 100, Time / 10000, (Time / 100) % 100, Time % 100, 0);
		BuildDateTimeString = BuildTime.ToString(TEXT("%Y-%m-%d %H:%M:%S PT"));
	}
	else
	{
		UE_LOG(LogOculusUtils, Display, TEXT("Build Info - cannot parse package date and time: \"%s\""), *BuildInfo->PackageDateAndTime);
		BuildDateTimeString = BuildInfo->PackageDateAndTime;
	}

	return !SourceControlChangelist.IsEmpty() || !BuildDateTimeString.IsEmpty();
}

// native thunk 0x14575a5f0 (impl 0x145759d80)
TArray<UActorComponent*> UOculusUtilsLibrary::SortComponentsByName(const TArray<UActorComponent*>& Components)
{
	TArray<UActorComponent*> Sorted = Components;
	Algo::Sort(Sorted, [](const UActorComponent* A, const UActorComponent* B)
	{
		return FCString::Strcmp(*A->GetFName().ToString(), *B->GetFName().ToString()) < 0;
	});
	return Sorted;
}

// native thunk 0x14575a750
void UOculusUtilsLibrary::TickUntil(const UObject* WorldContextObject, ETickUntilInputPin InputPin, const FLatentActionInfo& LatentInfo)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		return;
	}

	FLatentActionManager& LatentManager = World->GetLatentActionManager();
	FTickUntilAction* Action = LatentManager.FindExistingAction<FTickUntilAction>(LatentInfo.CallbackTarget, LatentInfo.UUID);
	if (InputPin == ETickUntilInputPin::Start)
	{
		if (!Action)
		{
			LatentManager.AddNewAction(LatentInfo.CallbackTarget, LatentInfo.UUID, new FTickUntilAction(LatentInfo));
		}
	}
	else if (InputPin == ETickUntilInputPin::Break && Action)
	{
		Action->bBreak = true;
	}
}
