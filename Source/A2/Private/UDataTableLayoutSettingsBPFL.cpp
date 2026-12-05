// @reconstructed
// NOTE: Complete: all 5 UFUNCTIONs. GenerateRandomLayout = 0x145315fb0 (the thunk 0x145317ae0 move-assigns its result);
// NOTE:   SetColumnFill/SetRowFill share ONE thunk (0x145318c50 -> 0x1453be4b0), so in shipping SetRowFill writes ColumnFill
// NOTE:   (copy-paste bug in the original; its parameter is even named ColumnNumber). Kept faithful.
// NOTE:   SetColumnWidthOverride (0x145319120) / SetRowHeightOverride (0x145319e80) are inlined in their thunks.
// NOTE: Findings: 0x145315e50 = FLayoutSettings size validation (pads Column/RowFill with the defaults, SetNumZeroed on the
// NOTE:   override arrays), mirrored here as the file-static ValidateLayoutSettings (FLayoutSettings is a shared generated struct).
// NOTE:   Shipping's FLayoutSettings default ctor sets DefaultColumnFill = 1.0f and DefaultRowFill = 0 (0x145315ffc); A2Types.h
// NOTE:   initialises both to 0, so GenerateRandomLayout sets DefaultColumnFill explicitly. TODO(theo): struct default in A2Types.h.
#include "UDataTableLayoutSettingsBPFL.h"

namespace
{
	// shipping 0x145315e50
	void ValidateLayoutSettings(FLayoutSettings& Settings)
	{
		for (int32 Index = Settings.ColumnFill.Num(); Index < Settings.NumColumns; ++Index)
		{
			Settings.ColumnFill.Add(Settings.DefaultColumnFill);
		}
		for (int32 Index = Settings.RowFill.Num(); Index < Settings.NumRows; ++Index)
		{
			Settings.RowFill.Add(Settings.DefaultRowFill);
		}
		Settings.ColumnWidthOverride.SetNumZeroed(Settings.NumColumns);
		Settings.RowHeightOverride.SetNumZeroed(Settings.NumRows);
	}
}

// native thunk 0x145317ae0, impl 0x145315fb0
FLayoutSettings UDataTableLayoutSettingsBPFL::GenerateRandomLayout()
{
	FLayoutSettings Layout;
	Layout.DefaultColumnFill = 1.0f; // shipping FLayoutSettings default
	Layout.DefaultRowFill = 0.0f;

	Layout.NumColumns = FMath::RandRange(1, 20);
	Layout.NumRows = FMath::RandRange(1, 20);

	for (int32 Column = 0; Column < Layout.NumColumns; ++Column)
	{
		Layout.ColumnFill.Add(FMath::FRandRange(0.5f, 5.0f));
		if (FMath::RandRange(0, 5) > 4)
		{
			FLayoutGap Gap;
			Gap.TargetIndex = Column;
			Gap.Gap = FMath::FRandRange(10.0f, 200.0f);
			Layout.ColumnGaps.Add(Gap);
		}
	}

	for (int32 Row = 0; Row < Layout.NumRows; ++Row)
	{
		Layout.RowFill.Add(FMath::FRandRange(0.5f, 5.0f));
		if (FMath::RandRange(0, 5) > 4)
		{
			FLayoutGap Gap;
			Gap.TargetIndex = Row;
			Gap.Gap = FMath::FRandRange(10.0f, 200.0f);
			Layout.RowGaps.Add(Gap);
		}
	}

	return Layout;
}

// native thunk 0x145318c50, impl 0x1453be4b0
FLayoutSettings UDataTableLayoutSettingsBPFL::SetColumnFill(const FLayoutSettings& Settings, int32 ColumnNumber, float FillValue)
{
	FLayoutSettings Result = Settings;
	ValidateLayoutSettings(Result);
	if (ColumnNumber >= 0 && ColumnNumber < Result.ColumnFill.Num())
	{
		Result.ColumnFill[ColumnNumber] = FillValue;
	}
	return Result;
}

// native thunk 0x145319120 (body inlined)
FLayoutSettings UDataTableLayoutSettingsBPFL::SetColumnWidthOverride(const FLayoutSettings& Settings, int32 ColumnNumber, float OverrideSize)
{
	FLayoutSettings Result = Settings;
	ValidateLayoutSettings(Result);
	if (ColumnNumber >= 0 && ColumnNumber < Result.ColumnWidthOverride.Num())
	{
		Result.ColumnWidthOverride[ColumnNumber] = OverrideSize;
	}
	return Result;
}

// native thunk 0x145318c50: the SAME folded thunk/impl as SetColumnFill, so shipping writes ColumnFill here (original bug).
FLayoutSettings UDataTableLayoutSettingsBPFL::SetRowFill(const FLayoutSettings& Settings, int32 ColumnNumber, float FillValue)
{
	return SetColumnFill(Settings, ColumnNumber, FillValue);
}

// native thunk 0x145319e80 (body inlined)
FLayoutSettings UDataTableLayoutSettingsBPFL::SetRowHeightOverride(const FLayoutSettings& Settings, int32 RowNumber, float OverrideSize)
{
	FLayoutSettings Result = Settings;
	ValidateLayoutSettings(Result);
	if (RowNumber >= 0 && RowNumber < Result.RowHeightOverride.Num())
	{
		Result.RowHeightOverride[RowNumber] = OverrideSize;
	}
	return Result;
}
