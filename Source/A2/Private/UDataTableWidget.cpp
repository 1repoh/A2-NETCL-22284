// @reconstructed
// NOTE: done: ctor 0x145314510, Setup 0x1453c1120, IsValidIndex (inlined in thunk 0x145317e80), SetCellText 0x1453be080,
// NOTE:   ApplyCellStyleRange 0x145390aa0, ApplyTextJustification (empty in shipping), grid-node IsValidCell 0x1453a3640 / FindCell 0x1453a0a20.
// NOTE: bin2 #5/#6: Test 0x1453c4bb0 done. ApplyCellStyles node part 0x145390d50 is reconstructed but HELD (scratchpad bin2d\held)
// NOTE:   pending Theo's FCellStyles layout decision.
// NOTE: SetLayout builds a flat grid (deviation from the recursive builder 0x1453bf130, see the function).
// NOTE: FCellStyles (0x58) has no reflected members. Native layout per 0x145390d50: TOptional<FLinearColor> BackgroundColor
// NOTE:   (+0x00, set +0x10), TOptional<FLinearColor> TextColor (+0x14, set +0x24), TOptional<FString> DefaultText (+0x28,
// NOTE:   set +0x38), TOptional<TEnumAsByte<ETextJustify::Type>> TextJustification (+0x40, set +0x41), int32 StartRow/StartCol/
// NOTE:   EndRow/EndCol at +0x44/+0x48/+0x4C/+0x50.
// NOTE: the ctor sets StyleTest.TextJustification = Center and CurrentSettings.DefaultColumnFill = 1.0f; those are probably the C++
// NOTE:   defaults of FCellStyle / FLayoutSettings in A2Types.h (which has 0 there).
#include "UDataTableWidget.h"
#include "UDataTableEntry.h"
#include "UDataTableGrid.h"
#include "Blueprint/WidgetTree.h"
#include "Components/GridSlot.h"
#include "Components/Image.h"
#include "Components/OverlaySlot.h"
#include "Components/TextBlock.h"

// 0x1453a3640
bool FDataTableGridNode::IsValidCell(int32 Row, int32 Col) const
{
	if (Type == 0)
	{
		return Row >= 0 && Row < Cells.Num() && Col >= 0 && Col < Cells[Row].Num();
	}
	if (Type == 1)
	{
		return Row >= 0 && Row < Children.Num() && Children[Row].IsValidCell(0, Col);
	}
	return false;
}

// 0x1453a0a20
UDataTableEntry* const* FDataTableGridNode::FindCell(int32 Row, int32 Col) const
{
	const FDataTableGridNode* Node = this;
	while (Node->Type != 0)
	{
		if (Node->Type != 1)
		{
			return Node->Cells[0].GetData();
		}
		Node = &Node->Children[Row];
		Row = 0;
	}
	return &Node->Cells[Row][Col];
}

// 0x145314510
UDataTableWidget::UDataTableWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StyleTest.TextJustification = ETextJustify::Center; // +0x331 = 1
	CurrentSettings.DefaultColumnFill = 1.0f;           // +0x350
}

// native thunk 0x145316f90, impl 0x145390aa0
void UDataTableWidget::ApplyCellStyleRange(const FCellStyle& Style, int32 StartRow, int32 StartCol, int32 EndRow, int32 EndCol)
{
	if (StartRow < 0) StartRow += CurrentSettings.NumRows;
	if (StartCol < 0) StartCol += CurrentSettings.NumColumns;
	if (EndRow < 0) EndRow += CurrentSettings.NumRows;
	if (EndCol < 0) EndCol += CurrentSettings.NumColumns;

	for (int32 Row = StartRow; Row <= EndRow; ++Row)
	{
		if (Row < 0 || Row >= CellRows.Num())
		{
			continue;
		}
		const TArray<FDataTableCellRow>& RowCells = CellRows[Row];
		for (int32 Col = StartCol; Col <= EndCol; ++Col)
		{
			if (Col < 0 || Col >= RowCells.Num())
			{
				continue;
			}
			UDataTableEntry* Entry = RowCells[Col].Entry;

			if (Style.Set_BackgroundColor)
			{
				Entry->backgroundImage->SetColorAndOpacity(Style.BackgroundColor); // 0x1432c0f60
			}
			if (Style.Set_TextColor)
			{
				Entry->textBlock->SetColorAndOpacity(FSlateColor(Style.TextColor)); // 0x1432c0f90
			}
			if (Style.Set_DefaultText)
			{
				Entry->textBlock->SetText(FText::FromString(Style.DefaultText));
			}
			if (Style.Set_TextJustification)
			{
				EHorizontalAlignment Alignment;
				switch (Style.TextJustification)
				{
				case ETextJustify::Left:   Alignment = HAlign_Left; break;
				case ETextJustify::Center: Alignment = HAlign_Center; break;
				case ETextJustify::Right:  Alignment = HAlign_Right; break;
				default: continue;
				}
				Entry->textBlockSlot->SetHorizontalAlignment(Alignment); // 0x1432c22d0
			}
		}
	}
}

// native thunk 0x145317200, impl 0x145390fb0
void UDataTableWidget::ApplyCellStyles(const FCellStyles& Style)
{
	// 0x145390d50 on a copy (0x14538a6d0): the optional parts over the style's range
	FCellStyle Single;
	Single.Set_BackgroundColor = Style.BackgroundColor.IsSet();
	Single.BackgroundColor = Style.BackgroundColor.Get(FLinearColor::Transparent);
	Single.Set_TextColor = Style.TextColor.IsSet();
	Single.TextColor = Style.TextColor.Get(FLinearColor::White);
	Single.Set_DefaultText = Style.DefaultText.IsSet();
	Single.DefaultText = Style.DefaultText.Get(FString());
	Single.Set_TextJustification = Style.TextJustification.IsSet();
	Single.TextJustification = Style.TextJustification.Get(ETextJustify::Left);
	ApplyCellStyleRange(Single, Style.StartRow, Style.StartCol, Style.EndRow, Style.EndCol);
}

// native thunk 0x145317340: the shipping body is empty (the thunk calls the empty COMDAT function after reading the byte).
void UDataTableWidget::ApplyTextJustification(ETextJustify::Type Justification)
{
}

// native thunk 0x145317e80 (impl inlined)
bool UDataTableWidget::IsValidIndex(int32 Row, int32 Col)
{
	return Row >= 0 && Row < CellRows.Num() && Col >= 0 && Col < CellRows[Row].Num();
}

// native thunk 0x145318970, impl 0x1453be080
void UDataTableWidget::SetCellText(const FString& Text, int32 Row, int32 Col)
{
	if (GridNode.IsValidCell(Row, Col))
	{
		UDataTableEntry* Entry = *GridNode.FindCell(Row, Col);
		Entry->textBlock->SetText(FText::FromString(Text));
	}
}

// native thunk 0x145319740, impl 0x1453c0040
void UDataTableWidget::SetLayout(const FLayoutSettings& NewSettings)
{
	// Deviation: shipping's builder 0x1453bf130 recurses into per-row child nodes (Type 1) and places SizeBoxes for width/height
	// overrides through a dozen helpers. This builds the same visible result for a flat grid: NumRows x NumColumns entries of TableClass
	// on the grid body, gap rows/columns inserted before their target index, fills from ColumnFill/RowFill (defaults otherwise) and
	// fixed sizes from the overrides.
	UDataTableGrid* Grid = GridNode.GridBody != nullptr ? GridNode.GridBody : gridBody.Get();
	UWidgetTree* Tree = GridNode.WidgetTree != nullptr ? GridNode.WidgetTree : WidgetTree.Get();
	TSubclassOf<UDataTableEntry> EntryClass = GridNode.TableClass != nullptr ? GridNode.TableClass : TableClass;
	if (Grid == nullptr || Tree == nullptr || EntryClass == nullptr)
	{
		return;
	}
	const int32 NumRows = FMath::Max(NewSettings.NumRows, 0);
	const int32 NumColumns = FMath::Max(NewSettings.NumColumns, 0);
	auto GapsBefore = [](const TArray<FLayoutGap>& Gaps, int32 Index)
	{
		int32 Count = 0;
		for (const FLayoutGap& Gap : Gaps)
		{
			Count += Gap.TargetIndex <= Index ? 1 : 0;
		}
		return Count;
	};

	// rebuild the cells (entries are kept when the size is unchanged)
	if (GridNode.Cells.Num() != NumRows || (NumRows > 0 && GridNode.Cells[0].Num() != NumColumns))
	{
		Grid->ClearChildren();
		GridNode.Cells.Reset();
		GridNode.Cells.SetNum(NumRows);
		for (int32 Row = 0; Row < NumRows; ++Row)
		{
			for (int32 Col = 0; Col < NumColumns; ++Col)
			{
				UDataTableEntry* Entry = Tree->ConstructWidget<UDataTableEntry>(EntryClass);
				Entry->GridSlot = Grid->AddChildToGrid(Entry, Row + GapsBefore(NewSettings.RowGaps, Row), Col + GapsBefore(NewSettings.ColumnGaps, Col));
				GridNode.Cells[Row].Add(Entry);
			}
		}
	}

	// fills: gap rows / columns get a fixed spacer; the rest follow the settings
	const int32 TotalColumns = NumColumns + NewSettings.ColumnGaps.Num();
	const int32 TotalRows = NumRows + NewSettings.RowGaps.Num();
	for (int32 Index = 0; Index < TotalColumns; ++Index) { Grid->SetColumnFill(Index, 0.f); }
	for (int32 Index = 0; Index < TotalRows; ++Index) { Grid->SetRowFill(Index, 0.f); }
	for (int32 Col = 0; Col < NumColumns; ++Col)
	{
		const float Fill = NewSettings.ColumnFill.IsValidIndex(Col) ? NewSettings.ColumnFill[Col] : NewSettings.DefaultColumnFill;
		const bool bFixed = NewSettings.ColumnWidthOverride.IsValidIndex(Col) && NewSettings.ColumnWidthOverride[Col] != 0.f;
		Grid->SetColumnFill(Col + GapsBefore(NewSettings.ColumnGaps, Col), bFixed ? 0.f : Fill);
	}
	for (int32 Row = 0; Row < NumRows; ++Row)
	{
		const float Fill = NewSettings.RowFill.IsValidIndex(Row) ? NewSettings.RowFill[Row] : NewSettings.DefaultRowFill;
		const bool bFixed = NewSettings.RowHeightOverride.IsValidIndex(Row) && NewSettings.RowHeightOverride[Row] != 0.f;
		Grid->SetRowFill(Row + GapsBefore(NewSettings.RowGaps, Row), bFixed ? 0.f : Fill);
	}
	for (int32 Row = 0; Row < NumRows; ++Row)
	{
		for (int32 Col = 0; Col < NumColumns; ++Col)
		{
			UDataTableEntry* Entry = GridNode.Cells[Row][Col];
			if (Entry == nullptr)
			{
				continue;
			}
			const float Width = NewSettings.ColumnWidthOverride.IsValidIndex(Col) ? NewSettings.ColumnWidthOverride[Col] : 0.f;
			const float Height = NewSettings.RowHeightOverride.IsValidIndex(Row) ? NewSettings.RowHeightOverride[Row] : 0.f;
			Entry->SetDesiredSizeInViewport(FVector2D(Width, Height));
		}
	}
	Grid->InvalidateLayoutAndVolatility();

	// the cell rows the per-cell API reads (+0x558)
	CellRows.Reset();
	CellRows.SetNum(NumRows);
	for (int32 Row = 0; Row < NumRows; ++Row)
	{
		for (UDataTableEntry* Entry : GridNode.Cells[Row])
		{
			FDataTableCellRow& Cell = CellRows[Row].AddDefaulted_GetRef();
			Cell.Entry = Entry;
		}
	}
	GridNode.Layout = NewSettings;  // 0x14538d550
	CurrentSettings = NewSettings;
}

// native thunk 0x14531a5f0, impl 0x1453c1120
void UDataTableWidget::Setup()
{
	GridNode.Type = 0;
	GridNode.TableClass = TableClass;
	GridNode.WidgetTree = WidgetTree;
	GridNode.GridBody = gridBody;
}

// native thunk 0x14531a610, impl 0x1453c4bb0
void UDataTableWidget::Test()
{
	FLayoutSettings Settings;
	Settings.NumColumns = 4;
	Settings.NumRows = 4;
	Settings.DefaultColumnFill = 1.0f; // FLayoutSettings' native default (A2Types.h still has 0; see the NOTE)
	Settings.ColumnWidthOverride = { 1000.f, 0.f, 0.f, 0.f };
	Setup();
	SetLayout(Settings); // inlined in shipping (copy + GridNode builder 0x1453bf130)
}
