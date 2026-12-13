// @reconstructed
// NOTE: Done: BeginDestroy (slot 22, 0x1446561e0) and its closing memory report (0x144664870 / 0x14466c780).
#include "UNetVarTestingEngine.h"
#include "UNetVarSystem.h"

// 0x149C08320 "NetVarMemoryTrackerLog" (initializer 0x140e9fb60: default verbosity 7)
DEFINE_LOG_CATEGORY_STATIC(NetVarMemoryTrackerLog, VeryVerbose, All);

// slot 22, 0x1446561e0
void UNetVarTestingEngine::BeginDestroy()
{
	if (serverSystem != nullptr) // +0x28
	{
		serverSystem->ConditionalBeginDestroy(); // 0x1412cb070
		serverSystem = nullptr;
	}
	for (UNetVarSystem* Client : clientSystems) // +0x30 (no null check in shipping)
	{
		Client->ConditionalBeginDestroy();
	}
	clientSystems.Empty();
	Super::BeginDestroy(); // UObject::BeginDestroy 0x1412ca8e0
	LogMemoryDifferenceReport(MemoryBaseline); // 0x144664870(this + 0x40)
}

namespace
{
	// The inlined size formatter of 0x14466c780: "%.2f %hs" with {"B", "KB", "MB", "GB", "TB"} (0x14957CCB0), dividing by 1024
	// at most four times. The value is converted as unsigned (a negative difference prints as a huge size, as in shipping).
	FString FormatStatBytes(int64 Value)
	{
		static const ANSICHAR* const Units[] = { "B", "KB", "MB", "GB", "TB" };
		double Size = (double)(uint64)Value;
		int32 Unit = 0;
		for (; Size >= 1024.0 && Unit < 4; ++Unit)
		{
			Size *= 0.0009765625;
		}
		return FString::Printf(TEXT("%.2f %hs"), Size, Units[Unit]);
	}

	// 0x14466c780 (name INFERRED): appends one row for Name (Current against Baseline) then recurses into Current's children,
	// diffing each against the baseline child of the same name (an empty node when the baseline lacks it). Returns true when
	// this row differs or a child is missing from the baseline (the recursive results are otherwise ignored, as in shipping).
	bool AppendMemoryDifferenceRows(const FNetVarMemoryStatNode& Baseline, FName Name, const FNetVarMemoryStatNode& Current, int32 Depth, FString& Out)
	{
		bool bDifferent = false;
		const int64 InclusiveBytesDiff = Current.InclusiveBytes - Baseline.InclusiveBytes;
		const int64 ExactBytesDiff = Current.ExactBytes - Baseline.ExactBytes;
		const int64 InclusiveCountDiff = Current.InclusiveCount - Baseline.InclusiveCount;
		const int64 ExactCountDiff = Current.ExactCount - Baseline.ExactCount;

		FString Row = TEXT("| ");
		for (int32 Index = 0; Index < Depth; ++Index)
		{
			Row += TEXT("  ");
		}
		if (InclusiveBytesDiff != 0)
		{
			Row += FString::Printf(TEXT("%s (%lld)"), *(TEXT("[+") + FormatStatBytes(InclusiveBytesDiff) + TEXT("]")).RightPad(13), InclusiveCountDiff).RightPad(30);
			bDifferent = true;
		}
		else
		{
			Row += FString::Printf(TEXT("%s (-)"), *FString(TEXT("[--------]")).RightPad(13)).RightPad(30);
		}
		Row += Name.ToString().RightPad(25) + TEXT("    ");
		if (ExactBytesDiff != 0)
		{
			Row += FString::Printf(TEXT("%s (%lld)"), *(TEXT("[") + FormatStatBytes(ExactBytesDiff) + TEXT("]")).RightPad(13), ExactCountDiff);
			bDifferent = true;
		}
		else
		{
			Row += FString::Printf(TEXT("%s (-)"), *FString(TEXT("[--------]")).RightPad(13));
		}
		// the per-size column is the BASELINE node's InstanceSize
		Out += Row.RightPad(98) + TEXT("{ ") + FormatStatBytes(Baseline.InstanceSize).RightPad(10) + TEXT("} |\n");

		for (const TPair<FName, TSharedPtr<FNetVarMemoryStatNode>>& Child : Current.Children)
		{
			const TSharedPtr<FNetVarMemoryStatNode>* BaselineChild = Baseline.Children.Find(Child.Key);
			if (BaselineChild == nullptr)
			{
				bDifferent = true;
				const FNetVarMemoryStatNode Empty;
				AppendMemoryDifferenceRows(Empty, Child.Key, *Child.Value, Depth + 1, Out);
			}
			else
			{
				AppendMemoryDifferenceRows(**BaselineChild, Child.Key, *Child.Value, Depth + 1, Out);
			}
		}
		return bDifferent;
	}
}

// 0x144664870
bool UNetVarTestingEngine::LogMemoryDifferenceReport(const FNetVarMemoryStatNode& Baseline)
{
	FString Report = TEXT("==== Net Var Memory Difference Report ====\n");
	Report += TEXT("|========================[[Net Var Memory Difference Report]]===================================================|\n");
	Report += TEXT("| [size Inc. ]  (num Inc)              Type                  [size exact] (num exact)              { Per size } |\n");
	Report += TEXT("|---------------------------------------------------------------------------------------------------------------|\n");
	if (AppendMemoryDifferenceRows(Baseline, FName(TEXT("System")), NetVarMemoryStatsRoot(), 0, Report))
	{
		UE_LOG(NetVarMemoryTrackerLog, Warning, TEXT("%s"), *Report); // record 0x148023000
		return true;
	}
	return false;
}
