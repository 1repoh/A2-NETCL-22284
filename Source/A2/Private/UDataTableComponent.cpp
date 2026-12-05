// @reconstructed
// NOTE: done: BeginDataTransaction, Clear/SetCell* (4), SetCellText, GetIndex (always 0), GetTest (always nullptr), cell grid helper.
// NOTE: left: EndDataTransaction, SetColumnGaps, SetRowGaps, SetLayoutStyle, SetSharedStyles: each serializes its data with an
// NOTE:   FMemoryWriter and pushes the bytes into a Luau network-table field of ULuauBehavior (+0x288 ref) named "tableData",
// NOTE:   "layoutSettings", ... (sub_1446b1ee0 = get field ref, sub_145313c30 = write bytes). Needs the Luau ref type from
// NOTE:   SandboxEngine (not reconstructed). ColumnCount/RowCount (+0x460/+0x464) are written elsewhere (Luau side?).
// NOTE: finding: there is no ctor/vtable entry for this class in vtables.json.
#include "UDataTableComponent.h"
#include "Serialization/MemoryWriter.h"

FDataTableCellValue& UDataTableComponent::GetOrAddPendingCell(int32& Row, int32& Col)
{
	if (Row < 0)
	{
		Row += RowCount;
	}
	if (Col < 0)
	{
		Col += ColumnCount;
	}
	if (PendingCells.Num() <= Row)
	{
		PendingCells.SetNum(Row + 1);
	}
	TArray<FDataTableCellValue>& RowCells = PendingCells[Row];
	if (RowCells.Num() <= Col)
	{
		RowCells.SetNum(Col + 1);
	}
	return RowCells[Col];
}

// native thunk 0x1453173c0 (body inlined in the thunk)
void UDataTableComponent::BeginDataTransaction()
{
	if (&PendingCells != &CommittedCells)
	{
		PendingCells = CommittedCells;
	}
	IsInDataTransaction = true;
}

// native thunk 0x145317520
void UDataTableComponent::ClearCellBackgroundColor(const FLinearColor& Text, int32 Row, int32 Col)
{
	GetOrAddPendingCell(Row, Col).BackgroundColor.Reset();
}

// native thunk 0x145317670
void UDataTableComponent::ClearCellTextColor(const FLinearColor& Text, int32 Row, int32 Col)
{
	GetOrAddPendingCell(Row, Col).TextColor.Reset();
}

// native thunk 0x1453178b0
void UDataTableComponent::EndDataTransaction()
{
	TArray<uint8> Bytes;
	FMemoryWriter Writer(Bytes, true);
	// TODO(ida 0x145313a90): serializes PendingCells (count + per-row cell arrays via sub_1453138f0) into Writer.
	// TODO(ida 0x1446b1ee0 / 0x145313c30): if the Luau network field "tableData" (ULuauBehavior +0x288) resolves,
	// write Bytes into it and set IsInDataTransaction = true (shipping writes 1 here, not 0).
	IsInDataTransaction = true;
}

// native thunk 0x145317ca0 (the impl ignores the argument)
int32 UDataTableComponent::GetIndex(const FString& Test)
{
	return 0;
}

// native thunk 0x143a4dc10
UDataTableWidget* UDataTableComponent::GetTest()
{
	return nullptr;
}

// native thunk 0x145318650
void UDataTableComponent::SetCellBackgroundColor(const FLinearColor& Text, int32 Row, int32 Col)
{
	GetOrAddPendingCell(Row, Col).BackgroundColor = Text;
}

// native thunk 0x1453187b0
void UDataTableComponent::SetCellText(const FString& Text, int32 Row, int32 Col)
{
	GetOrAddPendingCell(Row, Col).Text = Text;
}

// native thunk 0x145318af0
void UDataTableComponent::SetCellTextColor(const FLinearColor& Text, int32 Row, int32 Col)
{
	GetOrAddPendingCell(Row, Col).TextColor = Text;
}

// native thunk 0x145319030, impl 0x1453be520
void UDataTableComponent::SetColumnGaps(const TArray<FLayoutGap>& ColumnGaps)
{
	// TODO(ida 0x1453be520): serialize ColumnGaps and push to the Luau network field (see NOTE).
}

// native thunk 0x145319a10, impl 0x1453c0090
void UDataTableComponent::SetLayoutStyle(const FLayoutSettings& Settings)
{
	// TODO(ida 0x1453c0090): serializes Settings (sub_14538d550) and writes it to the Luau network field "layoutSettings".
}

// native thunk 0x145319d90, impl 0x1453c04d0
void UDataTableComponent::SetRowGaps(const TArray<FLayoutGap>& RowGaps)
{
	// TODO(ida 0x1453c04d0): serialize RowGaps and push to the Luau network field (see NOTE).
}

// native thunk 0x14531a340, impl 0x1453c0830
void UDataTableComponent::SetSharedStyles(const TArray<FStyleOverRange>& Styles)
{
	// TODO(ida 0x1453c0830): serialize Styles and push to the Luau network field (see NOTE).
}
