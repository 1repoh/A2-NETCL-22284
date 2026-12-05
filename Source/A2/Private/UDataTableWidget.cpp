// @reconstructed
// NOTE: done: ctor 0x145314510, Setup 0x1453c1120, IsValidIndex (inlined in thunk 0x145317e80), SetCellText 0x1453be080,
// NOTE:   ApplyCellStyleRange 0x145390aa0, ApplyTextJustification (empty in shipping), grid-node IsValidCell 0x1453a3640 / FindCell 0x1453a0a20.
// NOTE: bin2 #5/#6: Test 0x1453c4bb0 done. ApplyCellStyles node part 0x145390d50 is reconstructed but HELD (scratchpad bin2d\held)
// NOTE:   pending Theo's FCellStyles layout decision.
// NOTE: left: grid builder 0x1453bf130 (SetLayout; partial analysis in its TODO), the unknown node/widget arrays, and whatever fills
// NOTE:   CellRows (+0x558, probably the builder).
// NOTE: FCellStyles (0x58) has no reflected members. Native layout per 0x145390d50: TOptional<FLinearColor> BackgroundColor
// NOTE:   (+0x00, set +0x10), TOptional<FLinearColor> TextColor (+0x14, set +0x24), TOptional<FString> DefaultText (+0x28,
// NOTE:   set +0x38), TOptional<TEnumAsByte<ETextJustify::Type>> TextJustification (+0x40, set +0x41), int32 StartRow/StartCol/
// NOTE:   EndRow/EndCol at +0x44/+0x48/+0x4C/+0x50.
// NOTE: the ctor sets StyleTest.TextJustification = Center and CurrentSettings.DefaultColumnFill = 1.0f; those are probably the C++
// NOTE:   defaults of FCellStyle / FLayoutSettings in A2Types.h (which has 0 there).
#include "UDataTableWidget.h"
#include "UDataTableEntry.h"
#include "UDataTableGrid.h"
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
	// TODO(ida 0x145390d50): GridNode.ApplyCellStyles(Style) (by-value copy 0x14538a6d0). Reconstructed in bin2d\held\UDataTableWidget.full.cpp;
	//   held until Theo decides the FCellStyles native layout (binary: TOptional members, ints at +0x44..+0x50).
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
	// TODO(ida 0x1453bf130): GridNode builder, called with a copy of NewSettings (copy 0x145314360; the builder takes it by value).
	//   0xF03 bytes. Read so far (bin2 #5, uncached decomp in scratchpad\bin2c\j4.c line 2821): it first calls 0x1453beaf0(node,
	//   copy of +0x58 ColumnGaps, NumColumns, copy of +0x68 RowGaps, NumRows); Type 0: if the size changed, 0x1453bb310(node, NumRows)
	//   (row resize), 0x1453baf20(node, Row, NumColumns) per new row, then per existing row when NumColumns changed; Type 1:
	//   FLayoutSettings_Validate(Settings), 0x1453bb560(node, NumRows), then one child FLayoutSettings per row (NumColumns copied,
	//   NumRows = 1, ColumnFill/ColumnWidthOverride/ColumnGaps copied, RowFill/RowHeightOverride = { Settings.RowFill[Row] }...).
	//   Helpers still to decompile: 0x1453beaf0 0x1453bb310 0x1453baf20 0x1453bb560 0x1453be910 0x14538d550 0x1453a10d0 0x1411b4320
	//   0x1411c9c50 0x143296220 0x1432c0ff0 0x1432c19e0 0x1432c3d70 0x1432c6090.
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
