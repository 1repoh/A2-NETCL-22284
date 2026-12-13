// @reconstructed
// NOTE: done: BeginDataTransaction, Clear/SetCell* (4), SetCellText, GetIndex (always 0), GetTest (always nullptr), cell grid helper.
// NOTE: The data travels in three byte fields of gameData: "tableData" (EndDataTransaction), "layoutSettings" (SetLayoutStyle; the
// NOTE:   gap setters rewrite it) and "sharedStyles" (SetSharedStyles). Each blob is a version byte (2, global 0x14b5e0f20) followed by
// NOTE:   the value (0x145380030 / 0x1453df6d0). Slot 199 subscribes all three and applies them to the widget.
// NOTE: slot 206 (0x1453b58a0, the ImGui table editor) is reconstructed in part; see the NOTE above it.
#include "UDataTableComponent.h"
#include "SandboxSerializationVersion.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/MemoryReader.h"
#include "UObject/StructOnScope.h"
#include "UDataTableWidget.h"
#include "Components/WidgetComponent.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetworkedVariable.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "Engine/World.h"

namespace DataTableBytes
{
	constexpr uint8 Version = 2; // global 0x14b5e0f20

	void WriteHeader(FArchive& Ar)
	{
		uint8 Byte = Version;
		Ar << Byte;
	}

	bool ReadHeader(FArchive& Ar)
	{
		uint8 Byte = 0;
		Ar << Byte;
		// Shipping (0x14537f6d0) hands the version byte to the archive (0x14471ba20: UE / engine version of that blob) and decodes
		// regardless. Version-1 blobs (UE 5.1 tagged properties) must not be read as 5.4 data: the property tag format changed.
		SandboxApplySerializationVersion(Ar, Byte);
		return !Ar.IsError();
	}

	// UScriptStruct serialization through the structured-archive slot (vtable +0x2D8 in 0x145380030)
	void SerializeStruct(FArchive& Ar, UScriptStruct* Struct, void* Data)
	{
		FStructuredArchiveFromArchive Structured(Ar);
		Struct->SerializeItem(Structured.GetSlot(), Data, nullptr);
	}

	template<typename T>
	void SerializeOptional(FArchive& Ar, TOptional<T>& Value)
	{
		bool bSet = Value.IsSet();
		Ar << bSet;
		if (Ar.IsLoading())
		{
			Value.Reset();
			if (bSet)
			{
				Value.Emplace();
			}
		}
		if (bSet)
		{
			Ar << Value.GetValue();
		}
	}

	// 0x145313a90: row count, then per row the cell count and every cell's three optional values (0x1453138f0)
	void SerializeCells(FArchive& Ar, TArray<TArray<FDataTableCellValue>>& Cells)
	{
		int32 Rows = Cells.Num();
		Ar << Rows;
		if (Ar.IsLoading())
		{
			Cells.SetNum(FMath::Clamp(Rows, 0, 4096));
		}
		for (TArray<FDataTableCellValue>& Row : Cells)
		{
			int32 Columns = Row.Num();
			Ar << Columns;
			if (Ar.IsLoading())
			{
				Row.SetNum(FMath::Clamp(Columns, 0, 4096));
			}
			for (FDataTableCellValue& Cell : Row)
			{
				SerializeOptional(Ar, Cell.BackgroundColor);
				SerializeOptional(Ar, Cell.TextColor);
				SerializeOptional(Ar, Cell.Text);
			}
		}
	}

	// 0x1453df6d0: the layout from a "layoutSettings" blob (unchanged when the blob is empty or foreign)
	bool ReadLayout(const TArray<uint8>& Bytes, FLayoutSettings& Out)
	{
		if (Bytes.Num() == 0)
		{
			return false;
		}
		FMemoryReader Reader(Bytes, true);
		if (!ReadHeader(Reader))
		{
			return false;
		}
		SerializeStruct(Reader, FLayoutSettings::StaticStruct(), &Out);
		return !Reader.IsError();
	}
}

namespace
{
	// the per-world table registry of copyId -> table (shipping static TMap at 0x14b630a00, keyed by world)
	TMap<TWeakObjectPtr<UWorld>, TMap<FString, TWeakObjectPtr<UDataTableComponent>>> GDataTablesById;

	FNetworkedVariable* DataTableLeafNode(const FNetVarRef& Ref)
	{
		return (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
	}
}

FDataTableCellValue& UDataTableComponent::GetOrAddPendingCell(int32& Row, int32& Col)
{
	if (Row < 0)
	{
		Row += Layout.NumRows;
	}
	if (Col < 0)
	{
		Col += Layout.NumColumns;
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
	// (styles / cells blobs carry no version byte: 0x145381ad0 / 0x145313a90 serialize the count straight away; "AAAAAA==" = no entries)
	DataTableBytes::SerializeCells(Writer, PendingCells); // 0x145313a90 (rows via 0x1453138f0)
	WriteBytes(TEXT("tableData"), Bytes);                  // 0x1446b1ee0 + 0x145313c30
	IsInDataTransaction = true;                            // shipping writes 1 here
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
	// 0x1453be520: the current layoutSettings with new column gaps, through SetLayoutStyle
	FLayoutSettings Settings = Layout;
	DataTableBytes::ReadLayout(ReadBytes(TEXT("layoutSettings")), Settings);
	Settings.ColumnGaps = ColumnGaps;
	SetLayoutStyle(Settings);
}

// native thunk 0x145319a10, impl 0x1453c0090
void UDataTableComponent::SetLayoutStyle(const FLayoutSettings& Settings)
{
	// 0x1453c0090: the blob goes to gameData "layoutSettings", the settings are cached (+0x460, copy 0x14538d550)
	TArray<uint8> Bytes;
	FMemoryWriter Writer(Bytes, true);
	DataTableBytes::WriteHeader(Writer);
	DataTableBytes::SerializeStruct(Writer, FLayoutSettings::StaticStruct(), const_cast<FLayoutSettings*>(&Settings));
	WriteBytes(TEXT("layoutSettings"), Bytes);
	Layout = Settings;
}

// native thunk 0x145319d90, impl 0x1453c04d0
void UDataTableComponent::SetRowGaps(const TArray<FLayoutGap>& RowGaps)
{
	// 0x1453c04d0: as SetColumnGaps, for the row gaps
	FLayoutSettings Settings = Layout;
	DataTableBytes::ReadLayout(ReadBytes(TEXT("layoutSettings")), Settings);
	Settings.RowGaps = RowGaps;
	SetLayoutStyle(Settings);
}

// native thunk 0x14531a340, impl 0x1453c0830
void UDataTableComponent::SetSharedStyles(const TArray<FStyleOverRange>& Styles)
{
	// 0x1453c0830: the styles go to gameData "sharedStyles" and are cached (+0x4D8)
	TArray<uint8> Bytes;
	FMemoryWriter Writer(Bytes, true);
	// (styles / cells blobs carry no version byte: 0x145381ad0 / 0x145313a90 serialize the count straight away; "AAAAAA==" = no entries)
	int32 Count = Styles.Num();
	Writer << Count;
	for (const FStyleOverRange& Style : Styles)
	{
		DataTableBytes::SerializeStruct(Writer, FStyleOverRange::StaticStruct(), const_cast<FStyleOverRange*>(&Style));
	}
	WriteBytes(TEXT("sharedStyles"), Bytes);
	SharedStyles = Styles;
}

// 0x145313c30: a new type-6 node with Bytes replaces the leaf when the bytes differ (or the pending replacement is updated)
void UDataTableComponent::WriteBytes(const TCHAR* Field, const TArray<uint8>& Bytes)
{
	if (GameDataRef.Holder == nullptr)
	{
		return;
	}
	TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(FName(Field), false); // 0x1446b1ee0
	if (!Leaf.IsSet())
	{
		return;
	}
	const FNetVarRef& Ref = Leaf.GetValue();
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	if (Data->HasPendingReplacement(Index))
	{
		const uint16 PendingIndex = Data->PendingReplacements.FindChecked(Index);
		if (Data->Observer != nullptr)
		{
			Data->Observer->OnPendingValueSet(Index, Data->Records0.GetData()[PendingIndex]->Node, PendingIndex);
		}
		static_cast<FNetworkedBytes*>(Data->Records0.GetData()[PendingIndex]->Node)->Value = Bytes;
		return;
	}
	FNetworkedVariable* Node = DataTableLeafNode(Ref);
	if (Node->Type == GNetVarTypeId_Type6 && static_cast<FNetworkedBytes*>(Node)->Value == Bytes)
	{
		return;
	}
	FNetVarNodePtr NewNode(new FNetworkedBytes(Node->Name, Bytes)); // Malloc 0x50, type 6
	NetVarTrackBytesAllocation(NewNode.Get());
	const FNetVarIndex PendingIndex = Data->AddPendingNode(NewNode);
	Data->QueueReplacement(Index, PendingIndex.Value);
}

TArray<uint8> UDataTableComponent::ReadBytes(const TCHAR* Field) const
{
	if (GameDataRef.Holder == nullptr)
	{
		return TArray<uint8>();
	}
	TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(FName(Field), false);
	FNetworkedVariable* Node = Leaf.IsSet() ? DataTableLeafNode(Leaf.GetValue()) : nullptr;
	return Node != nullptr && Node->Type == GNetVarTypeId_Type6 ? static_cast<FNetworkedBytes*>(Node)->Value : TArray<uint8>();
}

// 0x1453a1290
UDataTableWidget* UDataTableComponent::GetTableWidget() const
{
	return WidgetComponent != nullptr ? Cast<UDataTableWidget>(WidgetComponent->GetWidget()) : nullptr; // +0x6E0
}

void UDataTableComponent::ApplyToWidget(UDataTableWidget* Widget) const
{
	if (Widget == nullptr)
	{
		return;
	}
	Widget->SetLayout(Layout); // 0x145380040
	for (const FStyleOverRange& Style : SharedStyles)
	{
		Widget->ApplyCellStyleRange(Style.Style, Style.StartRow, Style.StartCol, Style.EndRow, Style.EndCol); // 0x145390fb0
	}
	for (int32 Row = 0; Row < CommittedCells.Num(); ++Row) // 0x1453bdf40 per cell
	{
		for (int32 Col = 0; Col < CommittedCells[Row].Num(); ++Col)
		{
			const FDataTableCellValue& Cell = CommittedCells[Row][Col];
			FCellStyle Style;
			Style.Set_BackgroundColor = Cell.BackgroundColor.IsSet();
			Style.BackgroundColor = Cell.BackgroundColor.Get(FLinearColor::Transparent);
			Style.Set_TextColor = Cell.TextColor.IsSet();
			Style.TextColor = Cell.TextColor.Get(FLinearColor::White);
			Style.Set_DefaultText = Cell.Text.IsSet();
			Style.DefaultText = Cell.Text.Get(FString());
			Widget->ApplyCellStyleRange(Style, Row, Col, Row, Col);
		}
	}
}

// 0x1453bdf40: one committed cell applied to a widget (its three optional values as a single-cell style range).
static void DataTableApplyCell(UDataTableWidget* Widget, const FDataTableCellValue& Cell, int32 Row, int32 Col)
{
	if (Widget == nullptr)
	{
		return;
	}
	FCellStyle Style;
	Style.Set_BackgroundColor = Cell.BackgroundColor.IsSet();
	Style.BackgroundColor = Cell.BackgroundColor.Get(FLinearColor::Transparent);
	Style.Set_TextColor = Cell.TextColor.IsSet();
	Style.TextColor = Cell.TextColor.Get(FLinearColor::White);
	Style.Set_DefaultText = Cell.Text.IsSet();
	Style.DefaultText = Cell.Text.Get(FString());
	Widget->ApplyCellStyleRange(Style, Row, Col, Row, Col);
}

// 0x145390200 / 0x14539020c / 0x145390218: subscription callbacks, each a tail jump to vtable slot 209 / 210 / 211 with the field's bytes.
void UDataTableComponent::OnLayoutBytes()
{
	ApplyLayoutBytes(ReadBytes(TEXT("layoutSettings")));
}

void UDataTableComponent::OnStylesBytes()
{
	ApplyStylesBytes(ReadBytes(TEXT("sharedStyles")));
}

void UDataTableComponent::OnTableBytes()
{
	ApplyTableBytes(ReadBytes(TEXT("tableData")));
}

// slot 209, 0x1453afac0: the layout blob is decoded (0x14537f6d0); only with this table's widget is it applied, first to every mirror
// table's widget, then cached (+0x460) and applied to this widget, then the widget component redraws (vtable +0xAB0).
// NOTE: shipping applies the layout to the widgets' grid node (+0x3B0) through 0x1453bf130; UDataTableWidget::SetLayout is used here.
void UDataTableComponent::ApplyLayoutBytes(const TArray<uint8>& Bytes)
{
	FLayoutSettings NewLayout;
	DataTableBytes::ReadLayout(Bytes, NewLayout);
	UDataTableWidget* Widget = GetTableWidget();
	if (Widget == nullptr)
	{
		return;
	}
	for (UDataTableComponent* Mirror : TablesToCopyToo) // +0x6B8
	{
		if (UDataTableWidget* MirrorWidget = Mirror != nullptr ? Mirror->GetTableWidget() : nullptr)
		{
			MirrorWidget->SetLayout(NewLayout);
		}
	}
	Layout = NewLayout;
	Widget->SetLayout(Layout);
	WidgetComponent->RequestRedraw();
}

// slot 210, 0x1453b0d80: the styles blob is decoded (0x145381ad0); with this table's widget the styles are cached (+0x4D8) and each
// range is applied to every mirror widget and then to this one (grid node apply 0x145390d50); then the redraw.
void UDataTableComponent::ApplyStylesBytes(const TArray<uint8>& Bytes)
{
	TArray<FStyleOverRange> NewStyles;
	FMemoryReader Reader(Bytes, true);
	if (Bytes.Num() > 0) // 0x145381ad0: no version byte
	{
		int32 Count = 0;
		Reader << Count;
		NewStyles.SetNum(FMath::Clamp(Count, 0, 1024));
		for (FStyleOverRange& Style : NewStyles)
		{
			DataTableBytes::SerializeStruct(Reader, FStyleOverRange::StaticStruct(), &Style);
		}
	}
	UDataTableWidget* Widget = GetTableWidget();
	if (Widget == nullptr)
	{
		return;
	}
	SharedStyles = NewStyles;
	for (const FStyleOverRange& Style : NewStyles)
	{
		for (UDataTableComponent* Mirror : TablesToCopyToo)
		{
			if (UDataTableWidget* MirrorWidget = Mirror != nullptr ? Mirror->GetTableWidget() : nullptr)
			{
				MirrorWidget->ApplyCellStyleRange(Style.Style, Style.StartRow, Style.StartCol, Style.EndRow, Style.EndCol);
			}
		}
		Widget->ApplyCellStyleRange(Style.Style, Style.StartRow, Style.StartCol, Style.EndRow, Style.EndCol);
	}
	WidgetComponent->RequestRedraw();
}

// slot 211, 0x1453b1320: the cells blob is decoded straight into the committed cells (+0x450, 0x145313a90); with this table's widget
// every cell is applied (0x1453bdf40) to each mirror widget and then to this one; then the redraw.
void UDataTableComponent::ApplyTableBytes(const TArray<uint8>& Bytes)
{
	FMemoryReader Reader(Bytes, true);
	if (Bytes.Num() > 0) // 0x145313a90: no version byte
	{
		DataTableBytes::SerializeCells(Reader, CommittedCells);
	}
	UDataTableWidget* Widget = GetTableWidget();
	if (Widget == nullptr)
	{
		return;
	}
	for (int32 Row = 0; Row < CommittedCells.Num(); ++Row)
	{
		for (int32 Col = 0; Col < CommittedCells[Row].Num(); ++Col)
		{
			for (UDataTableComponent* Mirror : TablesToCopyToo)
			{
				DataTableApplyCell(Mirror != nullptr ? Mirror->GetTableWidget() : nullptr, CommittedCells[Row][Col], Row, Col);
			}
			DataTableApplyCell(Widget, CommittedCells[Row][Col], Row, Col);
		}
	}
	WidgetComponent->RequestRedraw();
}

// slot 192, 0x1453a8f90: the version-3 upgrade prefixes the serverData "default__layoutSettings" blob with a byte 1 (the blob version the
// reader 0x14537f6d0 then consumes), then the base upgrade (0x1446eb170).
bool UDataTableComponent::LuauSlot192_UpgradeObjectData(int32 NewVersion, FNetworkedObject* ObjectData)
{
	if (NewVersion == 3)
	{
		FNetworkedBytes* Node = static_cast<FNetworkedBytes*>(ObjectData->FindChildByName(FName("default__layoutSettings"))); // 0x1446fe400
		TArray<uint8> Upgraded;
		Upgraded.Add(1);
		Upgraded.Append(Node->Value);
		Node->Value = MoveTemp(Upgraded);
	}
	return Super::LuauSlot192_UpgradeObjectData(NewVersion, ObjectData);
}

// slot 197, 0x1453c0f40: Super (0x1446fa440); with a table widget: Setup, then the serverData default layout and styles blobs go through
// slots 209 / 210.
void UDataTableComponent::LuauSlot197_BindServerData()
{
	Super::LuauSlot197_BindServerData();
	if (WidgetComponent != nullptr && Cast<UDataTableWidget>(WidgetComponent->GetWidget()) != nullptr)
	{
		GetTableWidget()->Setup(); // 0x1453c1120
		auto ServerBytes = [this](const TCHAR* Field)
		{
			TOptional<FNetVarRef> Leaf = ServerDataRef.Holder != nullptr ? ServerDataRef.FindLeaf(FName(Field), false) : TOptional<FNetVarRef>(); // 0x144711ee0
			FNetworkedVariable* Node = Leaf.IsSet() ? DataTableLeafNode(Leaf.GetValue()) : nullptr;
			return Node != nullptr && Node->Type == GNetVarTypeId_Type6 ? static_cast<FNetworkedBytes*>(Node)->Value : TArray<uint8>();
		};
		ApplyLayoutBytes(ServerBytes(TEXT("default__layoutSettings")));
		ApplyStylesBytes(ServerBytes(TEXT("default__sharedStyles")));
	}
}

// slot 203, 0x1453a6990 (no Super call): the three serverData byte defaults: a 4x4 layout (0x145380030), an empty style list
// (0x145381ad0) and an empty cell grid (0x145313a90).
void UDataTableComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	auto AddBytes = [Defaults](const char* Name, const TArray<uint8>& Bytes)
	{
		FNetworkedBytes* Node = new FNetworkedBytes(FName(Name), Bytes); // Malloc 0x50, type 6
		NetVarTrackBytesAllocation(Node);                                 // 0x1446bc830
		const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node));
		Defaults->ChildIndices.Add(Node->Name, Index);
	};
	{
		FLayoutSettings DefaultLayout;
		DefaultLayout.NumColumns = 4;
		DefaultLayout.NumRows = 4;
		TArray<uint8> Bytes;
		FMemoryWriter Writer(Bytes, true);
		DataTableBytes::WriteHeader(Writer);
		DataTableBytes::SerializeStruct(Writer, FLayoutSettings::StaticStruct(), &DefaultLayout);
		AddBytes("default__layoutSettings", Bytes);
	}
	{
		TArray<uint8> Bytes;
		FMemoryWriter Writer(Bytes, true);
		// (styles / cells blobs carry no version byte: 0x145381ad0 / 0x145313a90 serialize the count straight away; "AAAAAA==" = no entries)
		int32 Count = 0;
		Writer << Count;
		AddBytes("default__sharedStyles", Bytes);
	}
	{
		TArray<TArray<FDataTableCellValue>> NoCells;
		TArray<uint8> Bytes;
		FMemoryWriter Writer(Bytes, true);
		// (styles / cells blobs carry no version byte: 0x145381ad0 / 0x145313a90 serialize the count straight away; "AAAAAA==" = no entries)
		DataTableBytes::SerializeCells(Writer, NoCells);
		AddBytes("default__tableData", Bytes);
	}
}

// slot 199, 0x145391570
void UDataTableComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	if (UDataTableWidget* Widget = GetTableWidget())
	{
		Widget->Setup(); // 0x1453c1120
	}
	if (GameDataRef.Holder != nullptr)
	{
		FNetVarSubscriptionManager* Subscriptions = GameDataRef.Holder->SubscriptionManager;
		const TPair<const TCHAR*, void (UDataTableComponent::*)()> Fields[] = {
			{ TEXT("layoutSettings"), &UDataTableComponent::OnLayoutBytes },
			{ TEXT("sharedStyles"), &UDataTableComponent::OnStylesBytes },
			{ TEXT("tableData"), &UDataTableComponent::OnTableBytes } };
		for (const TPair<const TCHAR*, void (UDataTableComponent::*)()>& Field : Fields)
		{
			if (TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(FName(Field.Key), false))
			{
				Subscriptions->Subscribe(Leaf.GetValue(), this, Field.Value); // 0x1453e32c0, then called once now
				(this->*Field.Value)();
			}
		}
	}
	// serverData "copyFrom": mirror that table; "copyId": register this one under the id (per world)
	const FString CopyFrom = [this]() { TOptional<FNetVarRef> Leaf = ServerDataRef.Holder ? ServerDataRef.FindLeaf(FName("copyFrom"), false) : TOptional<FNetVarRef>(); FNetworkedVariable* Node = Leaf.IsSet() ? DataTableLeafNode(Leaf.GetValue()) : nullptr; return Node != nullptr && Node->Type == GNetVarTypeId_String ? static_cast<FNetworkedString*>(Node)->Value : FString(); }();
	const FString CopyId = [this]() { TOptional<FNetVarRef> Leaf = ServerDataRef.Holder ? ServerDataRef.FindLeaf(FName("copyId"), false) : TOptional<FNetVarRef>(); FNetworkedVariable* Node = Leaf.IsSet() ? DataTableLeafNode(Leaf.GetValue()) : nullptr; return Node != nullptr && Node->Type == GNetVarTypeId_String ? static_cast<FNetworkedString*>(Node)->Value : FString(); }();
	TMap<FString, TWeakObjectPtr<UDataTableComponent>>& Registry = GDataTablesById.FindOrAdd(GetWorld());
	if (!CopyFrom.IsEmpty())
	{
		if (UDataTableComponent* Host = Registry.FindRef(CopyFrom).Get())
		{
			HostTable = Host;                  // +0x6B0
			Host->TablesToCopyToo.Add(this);   // host +0x6B8
			Layout = Host->Layout;
			SharedStyles = Host->SharedStyles;
			CommittedCells = Host->CommittedCells;
			ApplyToWidget(GetTableWidget());
		}
	}
	if (WidgetComponent != nullptr)
	{
		if (TOptional<FNetVarRef> Distance = ServerDataRef.Holder ? ServerDataRef.FindLeaf(FName("temporary__tableVisibleDistance"), false) : TOptional<FNetVarRef>())
		{
			FNetworkedVariable* Node = DataTableLeafNode(Distance.GetValue());
			if (Node != nullptr && Node->Type == GNetVarTypeId_Number)
			{
				WidgetComponent->SetCullDistance(static_cast<FNetworkedNumber*>(Node)->Value);
			}
		}
		WidgetComponent->RequestRedraw(); // vtable +0xAB0
	}
	if (!CopyId.IsEmpty())
	{
		Registry.Add(CopyId, this);
	}
}

// ctor 0x14538ae70 (shipping; ULuauBehavior() 0x1446c0250 first)
UDataTableComponent::UDataTableComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("dataTable"); // +0x360
	DefaultNetVarNames = { FName("default__layoutSettings"), FName("default__sharedStyles"), FName("default__tableData") }; // +0x370
	// The other non-zero shipping defaults (+0x478 1.0f, +0x51C 0.5f, +0x524 / +0x638..+0x63F / +0x699 = 1) are layout/style struct
	// members, covered by those structs' default initializers.
}

// ---------------------------------------------------------------------------------------------------------------------
// ImGui table editor (slot 206, 0x1453b58a0, and its helpers)
// ---------------------------------------------------------------------------------------------------------------------
// NOTE: partial reconstruction. Done after shipping: the serverData copyFrom / copyId controls, "Edit Table" / "Setup" (working copies
//   from the cached layout and styles, selections reset), the "Table Editor" window with AutoUpdate / Update (layout + styles to the
//   widget, then the gameData and serverData-default blobs), the edit rollback (+0x524), Scale, the Layout / Styles / Data tabs
//   (0x1445c5920), the row / column add / remove buttons, MoveBlocker, Absolute / Relative, Edit Gaps, the style range overlay with
//   its edge handles, the gap filters and the cell preview 0x1453b4ac0.
// NOTE: deviations: the per-axis editor 0x14539afa0 (0x367d bytes) is reduced to its controls (lock / unlock, fill or pixel inputs,
//   absolute / relative conversion, gap size / delete / add, the style list and the selected style's properties, the style range
//   edges); the mouse drag-resizing of cells and gaps is not reconstructed, and gaps are added with a button per boundary instead of
//   being dragged in. The axis layout calculator 0x1453ffeb0 (its result has seven arrays and six floats) is modelled by
//   FTableAxisLayout below (fills share what overrides and gaps leave, all lengths scaled by Scale). Exact control positions of the
//   axis editor are approximations.
#include "imgui.h"
#include "imgui_internal.h"
#include "UImGuiManager.h"
#include "UNetVarsManager.h"
#include "UDataTableGrid.h"

namespace
{
	ImU32 TableEditorColor(const FLinearColor& Color)
	{
		return IM_COL32((int32)(Color.R * 255.f), (int32)(Color.G * 255.f), (int32)(Color.B * 255.f), (int32)(Color.A * 255.f));
	}

	FCellStyles ToCellStyles(const FStyleOverRange& Range)
	{
		FCellStyles Out;
		if (Range.Style.Set_BackgroundColor) { Out.BackgroundColor = Range.Style.BackgroundColor; }
		if (Range.Style.Set_TextColor) { Out.TextColor = Range.Style.TextColor; }
		if (Range.Style.Set_DefaultText) { Out.DefaultText = Range.Style.DefaultText; }
		if (Range.Style.Set_TextJustification) { Out.TextJustification = Range.Style.TextJustification; }
		Out.StartRow = Range.StartRow;
		Out.StartCol = Range.StartCol;
		Out.EndRow = Range.EndRow;
		Out.EndCol = Range.EndCol;
		return Out;
	}

	// 0x14537f400 (the element conversion of 0x1453df400)
	FStyleOverRange ToStyleOverRange(const FCellStyles& Styles)
	{
		FStyleOverRange Out;
		Out.Style.Set_BackgroundColor = Styles.BackgroundColor.IsSet();
		Out.Style.BackgroundColor = Styles.BackgroundColor.Get(FLinearColor(ForceInit));
		Out.Style.Set_TextColor = Styles.TextColor.IsSet();
		Out.Style.TextColor = Styles.TextColor.Get(FLinearColor(ForceInit));
		Out.Style.Set_DefaultText = Styles.DefaultText.IsSet();
		Out.Style.DefaultText = Styles.DefaultText.Get(FString());
		Out.Style.Set_TextJustification = Styles.TextJustification.IsSet();
		Out.Style.TextJustification = Styles.TextJustification.Get(TEnumAsByte<ETextJustify::Type>());
		Out.StartRow = Styles.StartRow;
		Out.StartCol = Styles.StartCol;
		Out.EndRow = Styles.EndRow;
		Out.EndCol = Styles.EndCol;
		return Out;
	}

	TArray<uint8> MakeLayoutBytes(const FLayoutSettings& Settings) // 0x145380030
	{
		TArray<uint8> Bytes;
		FMemoryWriter Writer(Bytes, true);
		DataTableBytes::WriteHeader(Writer);
		DataTableBytes::SerializeStruct(Writer, FLayoutSettings::StaticStruct(), const_cast<FLayoutSettings*>(&Settings));
		return Bytes;
	}

	TArray<uint8> MakeStylesBytes(const TArray<FCellStyles>& Styles) // 0x1453df400 + 0x145381ad0
	{
		TArray<uint8> Bytes;
		FMemoryWriter Writer(Bytes, true);
		// (styles / cells blobs carry no version byte: 0x145381ad0 / 0x145313a90 serialize the count straight away; "AAAAAA==" = no entries)
		int32 Count = Styles.Num();
		Writer << Count;
		for (const FCellStyles& Style : Styles)
		{
			FStyleOverRange Range = ToStyleOverRange(Style);
			DataTableBytes::SerializeStruct(Writer, FStyleOverRange::StaticStruct(), &Range);
		}
		return Bytes;
	}

	// 0x145315e50: the fills grow to the counts (new entries take the defaults), the overrides are resized (new entries 0).
	void NormalizeLayout(FLayoutSettings& Settings)
	{
		while (Settings.ColumnFill.Num() < Settings.NumColumns) { Settings.ColumnFill.Add(Settings.DefaultColumnFill); }
		while (Settings.RowFill.Num() < Settings.NumRows) { Settings.RowFill.Add(Settings.DefaultRowFill); }
		Settings.ColumnWidthOverride.SetNumZeroed(FMath::Max(Settings.NumColumns, 0));
		Settings.RowHeightOverride.SetNumZeroed(FMath::Max(Settings.NumRows, 0));
	}

	// Stand-in for the axis calculator 0x1453ffeb0 (see the NOTE above): positions relative to the table rect's min edge.
	struct FTableAxisLayout
	{
		TArray<float> Start;
		TArray<float> End;
		TArray<int32> GapIndex; // per cell: the gap placed before it, or INDEX_NONE
		float SumFill = 0.f;
		float PixelsPerFill = 0.f; // unscaled pixels per fill unit
	};

	FTableAxisLayout ComputeAxis(const FLayoutSettings& Settings, bool bRows, float Length, float Scale)
	{
		FTableAxisLayout Out;
		const int32 Count = FMath::Max(bRows ? Settings.NumRows : Settings.NumColumns, 0);
		const TArray<float>& Fill = bRows ? Settings.RowFill : Settings.ColumnFill;
		const TArray<float>& Overrides = bRows ? Settings.RowHeightOverride : Settings.ColumnWidthOverride;
		const TArray<FLayoutGap>& Gaps = bRows ? Settings.RowGaps : Settings.ColumnGaps;
		const float DefaultFill = bRows ? Settings.DefaultRowFill : Settings.DefaultColumnFill;
		Out.GapIndex.Init(INDEX_NONE, Count);
		float Fixed = 0.f;
		for (int32 GapIdx = 0; GapIdx < Gaps.Num(); ++GapIdx)
		{
			if (Gaps[GapIdx].TargetIndex >= 0 && Gaps[GapIdx].TargetIndex < Count)
			{
				Out.GapIndex[Gaps[GapIdx].TargetIndex] = GapIdx;
				Fixed += Gaps[GapIdx].Gap * Scale;
			}
		}
		for (int32 Index = 0; Index < Count; ++Index)
		{
			const float Override = Overrides.IsValidIndex(Index) ? Overrides[Index] : 0.f;
			if (Override != 0.f)
			{
				Fixed += Override * Scale;
			}
			else
			{
				Out.SumFill += Fill.IsValidIndex(Index) ? Fill[Index] : DefaultFill;
			}
		}
		const float Free = FMath::Max(Length - Fixed, 0.f);
		Out.PixelsPerFill = Out.SumFill > 0.f && Scale > 0.f ? Free / Scale / Out.SumFill : 0.f;
		float Cursor = 0.f;
		for (int32 Index = 0; Index < Count; ++Index)
		{
			if (Out.GapIndex[Index] != INDEX_NONE)
			{
				Cursor += Gaps[Out.GapIndex[Index]].Gap * Scale;
			}
			const float Override = Overrides.IsValidIndex(Index) ? Overrides[Index] : 0.f;
			const float CellFill = Fill.IsValidIndex(Index) ? Fill[Index] : DefaultFill;
			const float Size = Override != 0.f ? Override * Scale : (Out.SumFill > 0.f ? Free * CellFill / Out.SumFill : 0.f);
			Out.Start.Add(Cursor);
			Cursor += Size;
			Out.End.Add(Cursor);
		}
		return Out;
	}

	// 0x1445c5920 (A2ImGui, name INFERRED): one button per label on a line, the current one drawn with ImGuiCol_ButtonActive; true
	// when a button was pressed (Current is then its index).
	bool TabButtons(const TArray<FString>& Labels, int32& Current)
	{
		bool bChanged = false;
		for (int32 Index = 0; Index < Labels.Num(); ++Index)
		{
			if (Index != 0)
			{
				ImGui::SameLine();
			}
			const bool bActive = Current == Index;
			if (bActive)
			{
				ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive)); // (21, GetStyleColorVec4(23))
			}
			if (ImGui::Button(TCHAR_TO_UTF8(*Labels[Index])))
			{
				Current = Index;
				bChanged = true;
			}
			if (bActive)
			{
				ImGui::PopStyleColor(1);
			}
		}
		return bChanged;
	}

	// FontAwesome glyphs of the editor buttons (shipping UTF-8 literals)
	const char* const IconPlus = "\xef\x81\xa7";   // U+F067 (0x147fd5600)
	const char* const IconTrash = "\xef\x87\xb8";  // U+F1F8 (0x147fd59c8)
	const char* const IconLock = "\xef\x80\xa3";   // U+F023 (0x147fd5410)
	const char* const IconUnlock = "\xef\x8f\x81"; // U+F3C1 (0x147fd5414)
	const char* const IconWand = "\xef\x83\x90";   // U+F0D0 (0x147fd5438)

	// the serverData string leaf Name as an editable field with its Enable / Disable buttons (the copyFrom / copyId blocks of slot 206)
	void DrawServerStringField(UDataTableComponent* Table, const char* Name, const char* InputLabel, const char* EnableLabel, const char* DisableLabel)
	{
		if (Table->ServerDataRef.Holder == nullptr)
		{
			return;
		}
		auto Commit = [Table]()
		{
			// 0x144664960 + 0x144671850(Manager, copy of ServerDataRef, false): netVarSystem->Commit
			UNetVarsManager* Manager = Table->GetWorld() != nullptr ? UNetVarsManager::Get(Table->GetWorld()) : nullptr;
			if (Manager != nullptr && Manager->netVarSystem != nullptr)
			{
				Manager->netVarSystem->Commit();
			}
		};
		TOptional<FNetVarRef> Leaf = Table->ServerDataRef.FindLeaf(FName(Name), false); // 0x14469fe20
		if (Leaf.IsSet())
		{
			FNetworkedVariable* Node = DataTableLeafNode(Leaf.GetValue());
			FString Value = Node != nullptr && Node->Type == GNetVarTypeId_String ? static_cast<FNetworkedString*>(Node)->Value : FString();
			if (ImGui::InputText(InputLabel, 32, Value)) // 0x1445c56b0
			{
				NetVarSetString(Leaf.GetValue(), Value); // 0x1446a4120
			}
			if (ImGui::Button(DisableLabel))
			{
				// 0x1446bbe70: the leaf's removal is queued on its store, then committed
				Leaf.GetValue().Id.StoreData->QueuePendingRemove(Table->ServerDataRef.Id.Local.Index, Leaf.GetValue().Id.Local.Index);
				Commit();
			}
		}
		else if (ImGui::Button(EnableLabel))
		{
			FNetworkedString* Node = new FNetworkedString(FName(Name), FString()); // 0x1446a3350
			NetVarTrackStringAllocation(Node);
			FNetVarRef::AddChild(Table->ServerDataRef, FNetVarNodePtr(Node)); // 0x14469bd40
			Commit();
		}
	}
}

// 0x145313c30 on any root (WriteBytes is the gameData form)
void UDataTableComponent::WriteBytesTo(const FNetVarRef& Root, const TCHAR* Field, const TArray<uint8>& Bytes)
{
	if (Root.Holder == nullptr)
	{
		return;
	}
	TOptional<FNetVarRef> Leaf = Root.FindLeaf(FName(Field), false); // 0x1446b1ee0
	if (!Leaf.IsSet())
	{
		return;
	}
	const FNetVarRef& Ref = Leaf.GetValue();
	FNetVarStoreData* Data = Ref.Id.StoreData;
	const uint16 Index = Ref.Id.Local.Index;
	if (Data->HasPendingReplacement(Index))
	{
		const uint16 PendingIndex = Data->PendingReplacements.FindChecked(Index);
		if (Data->Observer != nullptr)
		{
			Data->Observer->OnPendingValueSet(Index, Data->Records0.GetData()[PendingIndex]->Node, PendingIndex);
		}
		static_cast<FNetworkedBytes*>(Data->Records0.GetData()[PendingIndex]->Node)->Value = Bytes;
		return;
	}
	FNetworkedVariable* Node = DataTableLeafNode(Ref);
	if (Node->Type == GNetVarTypeId_Type6 && static_cast<FNetworkedBytes*>(Node)->Value == Bytes)
	{
		return;
	}
	FNetVarNodePtr NewNode(new FNetworkedBytes(Node->Name, Bytes)); // Malloc 0x50, type 6
	NetVarTrackBytesAllocation(NewNode.Get());
	const FNetVarIndex PendingIndex = Data->AddPendingNode(NewNode);
	Data->QueueReplacement(Index, PendingIndex.Value);
}

// "Edit Table" / "Setup" in slot 206: Layout (+0x460) -> EditLayout (+0x588, 0x14538d550), SharedStyles (+0x4D8) -> EditStyles (+0x600,
// 0x14538d4b0), the selected style (+0x634) and the two optionals +0x56C / +0x54C cleared.
void UDataTableComponent::EditorResetFromTable()
{
	Editor.EditLayout = Layout;
	Editor.EditStyles.Reset();
	for (const FStyleOverRange& Style : SharedStyles)
	{
		Editor.EditStyles.Add(ToCellStyles(Style));
	}
	Editor.SelectedStyle.Reset();
	Editor.RowGapDrag.Reset();
	Editor.RowHovered.Reset();
}

// "Update" in slot 206: EditLayout -> Layout and the widget grid (0x1453bf130 on widget +0x3B0), each style applied (0x145390fb0), the
// redraw (vtable +0xAB0), then with gameData the "sharedStyles" / "layoutSettings" blobs and the serverData "default__sharedStyles" /
// "default__layoutSettings" blobs (0x145313c30; shipping stops at the first missing gameData leaf).
void UDataTableComponent::EditorApply()
{
	Layout = Editor.EditLayout; // 0x14538d550
	UDataTableWidget* Widget = GetTableWidget(); // 0x1453a1290
	if (Widget != nullptr)
	{
		Widget->SetLayout(Layout);
		for (const FCellStyles& Style : Editor.EditStyles)
		{
			const FStyleOverRange Range = ToStyleOverRange(Style);
			Widget->ApplyCellStyleRange(Range.Style, Range.StartRow, Range.StartCol, Range.EndRow, Range.EndCol); // 0x145390fb0
		}
	}
	if (WidgetComponent != nullptr)
	{
		WidgetComponent->RequestRedraw(); // vtable +0xAB0
	}
	const TArray<uint8> StyleBytes = MakeStylesBytes(Editor.EditStyles);
	const TArray<uint8> LayoutBytes = MakeLayoutBytes(Editor.EditLayout);
	if (GameDataRef.Holder != nullptr) // +0x2C0
	{
		if (!GameDataRef.FindLeaf(FName("sharedStyles"), false).IsSet())
		{
			return;
		}
		WriteBytesTo(GameDataRef, TEXT("sharedStyles"), StyleBytes);
		if (!GameDataRef.FindLeaf(FName("layoutSettings"), false).IsSet())
		{
			return;
		}
		WriteBytesTo(GameDataRef, TEXT("layoutSettings"), LayoutBytes);
	}
	WriteBytesTo(ServerDataRef, TEXT("default__sharedStyles"), StyleBytes);
	WriteBytesTo(ServerDataRef, TEXT("default__layoutSettings"), LayoutBytes);
}

// 0x1453b4ac0: the working copies drawn as cells over the table rect (channel 1 of the splitter): every style range is resolved into a
// NumColumns x NumRows grid of FCellStyle-like entries (72 bytes in shipping), then each cell's background is filled and its text centred
// in its text colour (TextColored "%s").
void UDataTableComponent::EditorDrawPreview()
{
	FLayoutSettings& Settings = Editor.EditLayout;
	ImDrawList* DrawList = ImGui::GetWindowDrawList();
	const ImVec2 WindowPos = ImGui::GetWindowPos(); // GImGui->CurrentWindow->Pos (shipping also sets WriteAccessed)
	NormalizeLayout(Settings);
	const FVector4f& Rect = Editor.TableRect;
	const FTableAxisLayout Rows = ComputeAxis(Settings, true, Rect.W - Rect.Y, Editor.Scale);
	const FTableAxisLayout Columns = ComputeAxis(Settings, false, Rect.Z - Rect.X, Editor.Scale);
	if (Editor.Splitter.IsValid())
	{
		Editor.Splitter->SetCurrentChannel(DrawList, 1); // 0x144529ff0
	}
	const int32 NumColumns = FMath::Max(Settings.NumColumns, 0);
	const int32 NumRows = FMath::Max(Settings.NumRows, 0);
	TArray<TArray<FCellStyles>> Cells;
	Cells.SetNum(NumColumns);
	for (TArray<FCellStyles>& Column : Cells)
	{
		Column.SetNum(NumRows);
	}
	for (const FCellStyles& Style : Editor.EditStyles)
	{
		const int32 StartCol = Style.StartCol < 0 ? Style.StartCol + NumColumns : Style.StartCol;
		const int32 EndCol = Style.EndCol < 0 ? Style.EndCol + NumColumns : Style.EndCol;
		const int32 StartRow = Style.StartRow < 0 ? Style.StartRow + NumRows : Style.StartRow;
		const int32 EndRow = Style.EndRow < 0 ? Style.EndRow + NumRows : Style.EndRow;
		for (int32 Col = FMath::Max(StartCol, 0); Col <= EndCol && Col < NumColumns; ++Col)
		{
			for (int32 Row = FMath::Max(StartRow, 0); Row <= EndRow && Row < NumRows; ++Row)
			{
				FCellStyles& Cell = Cells[Col][Row];
				if (Style.BackgroundColor.IsSet()) { Cell.BackgroundColor = Style.BackgroundColor; }
				if (Style.TextColor.IsSet()) { Cell.TextColor = Style.TextColor; }
				if (Style.DefaultText.IsSet()) { Cell.DefaultText = Style.DefaultText; }
				if (Style.TextJustification.IsSet()) { Cell.TextJustification = Style.TextJustification; }
			}
		}
	}
	for (int32 Col = 0; Col < NumColumns; ++Col)
	{
		for (int32 Row = 0; Row < NumRows; ++Row)
		{
			const FCellStyles& Cell = Cells[Col][Row];
			const float X0 = Rect.X + Columns.Start[Col];
			const float X1 = Rect.X + Columns.End[Col];
			const float Y0 = Rect.Y + Rows.Start[Row];
			const float Y1 = Rect.Y + Rows.End[Row];
			if (Cell.BackgroundColor.IsSet())
			{
				DrawList->AddRectFilled(ImVec2(X0 + WindowPos.x, Y0 + WindowPos.y), ImVec2(X1 + WindowPos.x, Y1 + WindowPos.y), TableEditorColor(Cell.BackgroundColor.GetValue()), 0.f, 0); // 0x144426790
			}
			if (Cell.DefaultText.IsSet())
			{
				const FTCHARToUTF8 Text(*Cell.DefaultText.GetValue());
				const ImVec2 Size = ImGui::CalcTextSize(Text.Get(), Text.Get() + Text.Length(), false, -1.f); // 0x144443580
				ImGui::SetCursorPos(ImVec2((X0 + X1) * 0.5f - Size.x * 0.5f, (Y0 + Y1) * 0.5f - Size.y * 0.5f));
				const ImU32 TextColor = Cell.TextColor.IsSet() ? TableEditorColor(Cell.TextColor.GetValue()) : 0xFFFFFFFFu;
				ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(TextColor), "%s", Text.Get()); // 0x144586d70
			}
		}
	}
}

// 0x14539afa0 (this, rect, bRows): one axis of the editor (see the NOTE above for what is reduced).
void UDataTableComponent::EditorDrawAxis(bool bRows)
{
	FLayoutSettings& Settings = Editor.EditLayout;
	const bool bMouseDown = ImGui::IsMouseDown(ImGuiMouseButton_Left); // GImGui IO +0xE48
	const bool bMouseClicked = ImGui::IsMouseClicked(ImGuiMouseButton_Left);
	ImDrawList* DrawList = ImGui::GetWindowDrawList();
	const ImVec2 WindowPos = ImGui::GetWindowPos(); // GImGui->CurrentWindow->Pos (shipping also sets WriteAccessed)
	const ImVec2 Mouse(ImGui::GetMousePos().x - WindowPos.x, ImGui::GetMousePos().y - WindowPos.y);
	if (Editor.Splitter.IsValid())
	{
		Editor.Splitter->SetCurrentChannel(DrawList, 4);
	}
	NormalizeLayout(Settings);
	const int32 Count = bRows ? Settings.NumRows : Settings.NumColumns;
	if (Count <= 0)
	{
		return;
	}
	TArray<float>& Fill = bRows ? Settings.RowFill : Settings.ColumnFill;
	TArray<float>& Overrides = bRows ? Settings.RowHeightOverride : Settings.ColumnWidthOverride;
	TArray<FLayoutGap>& Gaps = bRows ? Settings.RowGaps : Settings.ColumnGaps;
	TArray<bool>& Locked = bRows ? Editor.RowLocked : Editor.ColumnLocked;
	if (bRows)
	{
		ImGui::PushID("Rows"); // shipping PushID(0x147a3f110)
	}
	Locked.SetNumZeroed(Count);
	bool bAllLocked = true;
	bool bNoneLocked = true;
	for (bool bLocked : Locked)
	{
		bAllLocked &= bLocked;
		bNoneLocked &= !bLocked;
	}
	const FVector4f Table = Editor.TableRect;
	const FVector4f Controls = Editor.ControlsRect;
	// the axis' control strip: left of the table for rows, above it for columns
	const FVector4f Strip = bRows ? FVector4f(Controls.X, Table.Y, Table.X, Table.W) : FVector4f(Table.X, Controls.Y, Table.Z, Table.Y);

	if (Editor.Tab == 0)
	{
		ImGui::BeginDisabled(bAllLocked); // 0x144433f00
		ImGui::SetCursorPos(bRows ? ImVec2(Strip.X, Strip.Y - 30.f) : ImVec2(Strip.X - 35.f, Strip.Y));
		if (ImGui::Button(IconLock))
		{
			for (bool& bLocked : Locked) { bLocked = true; }
		}
		ImGui::EndDisabled(); // 0x14448d8c0
		ImGui::SetCursorPos(bRows ? ImVec2(Strip.X + 40.f, Strip.Y - 30.f) : ImVec2(Strip.X - 35.f, Strip.Y + 30.f));
		ImGui::BeginDisabled(bNoneLocked);
		if (ImGui::Button(IconUnlock))
		{
			for (bool& bLocked : Locked) { bLocked = false; }
		}
		ImGui::EndDisabled();
	}

	const FTableAxisLayout Axis = ComputeAxis(Settings, bRows, bRows ? Table.W - Table.Y : Table.Z - Table.X, Editor.Scale);
	const float Origin = bRows ? Table.Y : Table.X;

	// gaps (channel 3): grey bars, lighter when hovered; in Edit Gaps mode each has a delete button and a size input
	if (Editor.Splitter.IsValid())
	{
		Editor.Splitter->SetCurrentChannel(DrawList, 3);
	}
	int32 GapToRemove = INDEX_NONE;
	for (int32 Index = 0; Index < Count; ++Index)
	{
		const int32 GapIdx = Axis.GapIndex[Index];
		if (GapIdx == INDEX_NONE)
		{
			continue;
		}
		const float GapEnd = Origin + Axis.Start[Index];
		const float GapStart = GapEnd - Gaps[GapIdx].Gap * Editor.Scale;
		const FVector4f GapRect = bRows ? FVector4f(Table.X, GapStart, Table.Z, GapEnd) : FVector4f(GapStart, Table.Y, GapEnd, Table.W);
		ImU32 Color = (ImU32)0xC8282828; // -936892376
		if (Editor.bEditGaps)
		{
			ImGui::PushID(Index + 1000);
			ImGui::SetCursorPos(bRows ? ImVec2(GapRect.X - 150.f, GapRect.Y) : ImVec2(GapRect.X, GapRect.Y - 60.f));
			if (ImGui::Button(IconTrash))
			{
				GapToRemove = GapIdx;
			}
			ImGui::SameLine();
			ImGui::SetNextItemWidth(80.f);
			ImGui::InputFloat("", &Gaps[GapIdx].Gap, 0.f, 0.f, "%.2f px", 0);
			ImGui::PopID();
			if (Mouse.x >= GapRect.X - 4.f && Mouse.y >= GapRect.Y - 4.f && Mouse.x < GapRect.Z + 4.f && Mouse.y < GapRect.W + 4.f)
			{
				Color = (ImU32)0xC8323232; // -936234446
			}
		}
		DrawList->AddRectFilled(ImVec2(GapRect.X + WindowPos.x, GapRect.Y + WindowPos.y), ImVec2(GapRect.Z + WindowPos.x, GapRect.W + WindowPos.y), Color, 0.f, 0);
	}
	if (GapToRemove != INDEX_NONE)
	{
		Gaps.RemoveAt(GapToRemove);
	}
	if (Editor.Splitter.IsValid())
	{
		Editor.Splitter->SetCurrentChannel(DrawList, 4);
	}

	// Styles tab: the row strip lists the styles ("Style" buttons + add); the column strip edits the selected one
	if (Editor.Tab == 1)
	{
		if (bRows)
		{
			float Offset = 0.f;
			for (int32 Index = 0; Index < Editor.EditStyles.Num(); ++Index)
			{
				ImGui::PushID(Index);
				ImGui::SetCursorPos(ImVec2(Strip.X, Strip.Y + Offset));
				if (ImGui::Button("Style", ImVec2(Strip.Z - Strip.X, 0.f)))
				{
					Editor.SelectedStyle = Index;
				}
				Offset += 30.f;
				ImGui::PopID();
			}
			ImGui::SetCursorPos(ImVec2(Strip.X, Strip.Y + Offset));
			if (ImGui::Button(IconPlus, ImVec2(Strip.Z - Strip.X, 0.f)))
			{
				Editor.EditStyles.AddDefaulted();
			}
		}
		else if (Editor.SelectedStyle.IsSet() && Editor.EditStyles.IsValidIndex(Editor.SelectedStyle.GetValue()))
		{
			FCellStyles& Style = Editor.EditStyles[Editor.SelectedStyle.GetValue()];
			bool bBackground = Style.BackgroundColor.IsSet();
			bool bText = Style.TextColor.IsSet();
			bool bDefaultText = Style.DefaultText.IsSet();
			bool bJustify = Style.TextJustification.IsSet();
			ImGui::SetCursorPos(ImVec2(Strip.X, Strip.Y));
			if (ImGui::Checkbox("BackgroundColor", &bBackground))
			{
				if (bBackground) { Style.BackgroundColor = FLinearColor(0.f, 0.f, 0.f, 1.f); } else { Style.BackgroundColor.Reset(); } // 0x1479672f0
			}
			ImGui::SetCursorPos(ImVec2(Strip.X + 200.f, Strip.Y));
			if (ImGui::Checkbox("TextColor", &bText))
			{
				if (bText) { Style.TextColor = FLinearColor(ForceInit); } else { Style.TextColor.Reset(); }
			}
			ImGui::SetCursorPos(ImVec2(Strip.X + 400.f, Strip.Y));
			if (ImGui::Checkbox("DefaultText", &bDefaultText))
			{
				if (bDefaultText) { Style.DefaultText = FString(); } else { Style.DefaultText.Reset(); }
			}
			ImGui::SetCursorPos(ImVec2(Strip.X + 600.f, Strip.Y));
			if (ImGui::Checkbox("TextJustification", &bJustify))
			{
				// shipping stores the word 0x101 (value 1, set)
				if (bJustify) { Style.TextJustification = TEnumAsByte<ETextJustify::Type>(ETextJustify::Center); } else { Style.TextJustification.Reset(); }
			}
			if (Style.BackgroundColor.IsSet())
			{
				ImGui::SetCursorPos(ImVec2(Strip.X, Strip.Y + 40.f));
				ImGui::ColorEdit4("##BgColor", &Style.BackgroundColor.GetValue().R, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel); // flags 160
			}
			if (Style.TextColor.IsSet())
			{
				ImGui::SetCursorPos(ImVec2(Strip.X + 200.f, Strip.Y + 40.f));
				ImGui::ColorEdit4("##FgColor", &Style.TextColor.GetValue().R, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel);
			}
			if (Style.DefaultText.IsSet())
			{
				ImGui::SetCursorPos(ImVec2(Strip.X + 400.f, Strip.Y + 40.f));
				ImGui::SetNextItemWidth(150.f);
				FString Text = Style.DefaultText.GetValue();
				ImGui::InputText("", 255, Text); // 0x1445c56b0
				Style.DefaultText = Text;
			}
		}

		// this axis' extent of every style range (shipping fills the 32-byte entries of +0x610 / +0x620)
		Editor.StyleColumnRects.SetNumZeroed(Editor.EditStyles.Num() + 1);
		Editor.StyleRowRects.SetNumZeroed(Editor.EditStyles.Num() + 1);
		Editor.StyleCells.SetNumZeroed(Editor.EditStyles.Num() + 1);
		for (int32 Index = 0; Index < Editor.EditStyles.Num(); ++Index)
		{
			const FCellStyles& Style = Editor.EditStyles[Index];
			int32 First = bRows ? Style.StartRow : Style.StartCol;
			int32 Last = bRows ? Style.EndRow : Style.EndCol;
			First = First < 0 ? First + Count : First;
			Last = Last < 0 ? Last + Count : Last;
			if (First < 0 || First >= Count || Last < 0 || Last >= Count)
			{
				continue;
			}
			if (bRows)
			{
				Editor.StyleRowRects[Index] = FVector4f(Table.X, Origin + Axis.Start[First], Table.Z, Origin + Axis.End[Last]);
				Editor.StyleCells[Index].Min.Y = First;
				Editor.StyleCells[Index].Max.Y = Last;
			}
			else
			{
				Editor.StyleColumnRects[Index] = FVector4f(Origin + Axis.Start[First], Table.Y, Origin + Axis.End[Last], Table.W);
				Editor.StyleCells[Index].Min.X = First;
				Editor.StyleCells[Index].Max.X = Last;
			}
		}

		// the selected range's edges on this axis: hover (+0x63C..), grab on click (+0x638..), moved to the cell under the mouse while held
		const int32 Selected = Editor.SelectedStyle.Get(INDEX_NONE);
		if (Editor.EditStyles.IsValidIndex(Selected))
		{
			FCellStyles& Style = Editor.EditStyles[Selected];
			const FVector4f Range = bRows ? Editor.StyleRowRects[Selected] : Editor.StyleColumnRects[Selected];
			const float MouseAxis = bRows ? Mouse.y : Mouse.x;
			const int32 FirstEdge = bRows ? 2 : 0; // left / right for columns, top / bottom for rows
			Editor.EdgeHovered[FirstEdge] = FMath::Abs(MouseAxis - (bRows ? Range.Y : Range.X)) < 10.f;
			Editor.EdgeHovered[FirstEdge + 1] = FMath::Abs(MouseAxis - (bRows ? Range.W : Range.Z)) < 10.f;
			if (bMouseClicked)
			{
				Editor.EdgeDragging[FirstEdge] = Editor.EdgeHovered[FirstEdge];
				Editor.EdgeDragging[FirstEdge + 1] = Editor.EdgeHovered[FirstEdge + 1];
			}
			if (bMouseDown)
			{
				int32& Start = bRows ? Style.StartRow : Style.StartCol;
				int32& End = bRows ? Style.EndRow : Style.EndCol;
				for (int32 Index = 0; Index < Count; ++Index)
				{
					const float Low = Index == 0 ? -TNumericLimits<float>::Max() : Origin + (Axis.Start[Index - 1] + Axis.End[Index - 1]) * 0.5f;
					const float High = Index + 1 == Count ? TNumericLimits<float>::Max() : Origin + (Axis.Start[Index] + Axis.End[Index]) * 0.5f;
					if (MouseAxis < Low || MouseAxis >= High)
					{
						continue;
					}
					// a negative (from-the-end) index stays negative, as in shipping
					if (Editor.EdgeDragging[FirstEdge]) { Start = Start < 0 ? Index - Count : Index; }
					if (Editor.EdgeDragging[FirstEdge + 1]) { End = End < 0 ? Index - Count : Index; }
				}
			}
		}
	}

	// per cell (Layout tab): fill ("%.2f x") or pixel override ("%.2f px") input, the absolute / relative conversion, lock / unlock
	if (Editor.Tab == 0)
	{
		const bool bAbsolute = Editor.bAbsolute;
		for (int32 Index = 0; Index < Count; ++Index)
		{
			ImGui::PushID(Index); // 0x144511090
			const bool bHasOverride = Overrides[Index] != 0.f;
			const bool bLocked = Locked[Index];
			const float CellStart = Origin + Axis.Start[Index];
			ImGui::SetCursorPos(bRows ? ImVec2(Strip.X, CellStart) : ImVec2(CellStart, Strip.Y - 30.f));
			ImGui::BeginDisabled(bLocked || bAbsolute != bHasOverride);
			ImGui::SetNextItemWidth(80.f);
			if (bHasOverride)
			{
				ImGui::InputFloat("", &Overrides[Index], 0.f, 0.f, "%.2f px", 0);
			}
			else
			{
				ImGui::InputFloat("", &Fill[Index], 0.f, 0.f, "%.2f x", 0);
			}
			ImGui::EndDisabled();
			if (bAbsolute != bHasOverride && !bLocked)
			{
				ImGui::SameLine();
				if (ImGui::Button(IconWand))
				{
					if (bAbsolute)
					{
						Overrides[Index] = Axis.PixelsPerFill * Fill[Index];
					}
					else
					{
						Fill[Index] = Axis.PixelsPerFill == 0.f ? 1.f : Overrides[Index] / Axis.PixelsPerFill;
						Overrides[Index] = 0.f;
					}
				}
			}
			ImGui::SetCursorPos(bRows ? ImVec2(Strip.X + 170.f, CellStart) : ImVec2(CellStart, Strip.Y - 60.f));
			if (ImGui::Button(bLocked ? IconUnlock : IconLock))
			{
				Locked[Index] = !bLocked;
			}
			if (Editor.bEditGaps && Index > 0 && Axis.GapIndex[Index] == INDEX_NONE)
			{
				// deviation: shipping drags new gaps in; here a button at the boundary adds a 40px one
				ImGui::SameLine();
				if (ImGui::Button(IconPlus))
				{
					FLayoutGap Gap;
					Gap.TargetIndex = Index;
					Gap.Gap = 40.f;
					Gaps.Add(Gap);
				}
			}
			ImGui::PopID();
		}
	}
	if (bRows)
	{
		ImGui::PopID();
	}
}

// slot 206, 0x1453b58a0
void UDataTableComponent::LuauSlot206_DrawImGuiDebug()
{
	DrawServerStringField(this, "copyFrom", "Copying From ID", "Enable Copy From", "Disable Copy From");
	DrawServerStringField(this, "copyId", "Copy ID", "Enable Copy ID", "Disable Copy ID");
	if (ImGui::Button("Edit Table"))
	{
		Editor.bWindowOpen = true; // +0x640
		EditorResetFromTable();
	}
	if (!Editor.bWindowOpen)
	{
		return;
	}
	if (ImGui::Begin("Table Editor", &Editor.bWindowOpen, 0)) // 0x14442cec0
	{
		if (ImGui::Button("Setup"))
		{
			EditorResetFromTable();
		}
		ImGui::SameLine(); // 0x144523be0
		ImGui::Checkbox("AutoUpdate##Test", &Editor.bAutoUpdate); // 0x144446650
		Editor.EdgeHovered[0] = Editor.EdgeHovered[1] = Editor.EdgeHovered[2] = Editor.EdgeHovered[3] = false; // +0x63C = 0
		if (Editor.bAutoUpdate || ImGui::Button("Update"))
		{
			EditorApply();
		}

		ImDrawList* DrawList = ImGui::GetWindowDrawList(); // 0x1444dad20
		if (!Editor.Splitter.IsValid())
		{
			Editor.Splitter = MakeShared<ImDrawListSplitter>();
		}
		Editor.Splitter->Split(DrawList, 5); // 0x1445696e0
		Editor.bKeepEdits = true;
		const FLayoutSettings Snapshot = Editor.EditLayout; // 0x145314360
		ImGui::SameLine();
		ImGui::InputFloat("Scale", &Editor.Scale, 0.f, 0.f, "%.3f", 0); // 0x1444e75d0

		// the table widget's absolute size (gridBody's cached geometry: size * scale)
		Editor.WidgetSize = FVector2f(2000.f, 2000.f);
		if (UDataTableWidget* Widget = GetTableWidget())
		{
			if (Widget->gridBody != nullptr)
			{
				const FGeometry& Geometry = Widget->gridBody->GetCachedGeometry();
				Editor.WidgetSize = FVector2f(Geometry.GetLocalSize() * Geometry.Scale);
			}
		}
		const bool bMouseDown = ImGui::IsMouseDown(ImGuiMouseButton_Left);
		NormalizeLayout(Editor.EditLayout); // 0x145315e50
		const ImVec2 WindowPos = ImGui::GetWindowPos(); // GImGui->CurrentWindow->Pos (shipping also sets WriteAccessed)

		Editor.ControlsMargin = FVector2f(250.f, 100.f);
		Editor.TableRect = FVector4f(300.f, 300.f, Editor.Scale * Editor.WidgetSize.X + 300.f, Editor.Scale * Editor.WidgetSize.Y + 300.f);
		Editor.ControlsRect = FVector4f(Editor.TableRect.X - Editor.ControlsMargin.X, Editor.TableRect.Y - Editor.ControlsMargin.Y, Editor.TableRect.Z, Editor.TableRect.W);
		const FVector4f Table = Editor.TableRect;
		DrawList->AddRect(ImVec2(WindowPos.x + Table.X, WindowPos.y + Table.Y), ImVec2(WindowPos.x + Table.Z, WindowPos.y + Table.W), (ImU32)0xBEA0BEC8, 0.f, 0, 1.f); // 0x144426480

		ImGui::SetCursorPos(ImVec2(Editor.ControlsRect.X, Editor.ControlsRect.Y - 50.f)); // 0x14452a4f0
		TabButtons({ TEXT("Layout"), TEXT("Styles"), TEXT("Data") }, Editor.Tab); // 0x1445c5920

		// Layout tab: add / remove a column (right of the table) or a row (below it)
		if (!Editor.bEditGaps && Editor.Tab == 0)
		{
			ImGui::SetCursorPos(ImVec2(Table.Z, Table.Y));
			if (ImGui::Button(IconPlus, ImVec2(30.f, Table.W - Table.Y)))
			{
				++Editor.EditLayout.NumColumns;
				NormalizeLayout(Editor.EditLayout);
			}
			ImGui::SetCursorPos(ImVec2(Table.X, Table.W));
			ImGui::PushID("RowAdd"); // 0x1445110f0
			if (ImGui::Button(IconPlus, ImVec2(Table.Z - Table.X, 30.f)))
			{
				++Editor.EditLayout.NumRows;
				NormalizeLayout(Editor.EditLayout);
			}
			ImGui::PopID(); // 0x14450c950
			ImGui::SetCursorPos(ImVec2(Table.Z + 40.f, Table.Y));
			if (ImGui::Button(IconTrash, ImVec2(30.f, Table.W - Table.Y)) && Editor.EditLayout.NumColumns > 0)
			{
				--Editor.EditLayout.NumColumns;
				NormalizeLayout(Editor.EditLayout);
			}
			ImGui::SetCursorPos(ImVec2(Table.X, Table.W + 40.f));
			ImGui::PushID("RowRemove");
			if (ImGui::Button(IconTrash, ImVec2(Table.Z - Table.X, 30.f)) && Editor.EditLayout.NumRows > 0)
			{
				--Editor.EditLayout.NumRows;
				NormalizeLayout(Editor.EditLayout);
			}
			ImGui::PopID();
		}
		// keeps clicks on the table from dragging the window
		ImGui::SetCursorPos(ImVec2(Table.X, Table.Y));
		ImGui::InvisibleButton("MoveBlocker", ImVec2(FMath::Max(Table.Z - Table.X, 1.f), FMath::Max(Table.W - Table.Y, 1.f)), 0); // 0x1444ee5c0

		if (Editor.Tab == 0)
		{
			const ImVec2 Corner(Editor.ControlsRect.X, Editor.ControlsRect.Y);
			const bool bAbsolute = Editor.bAbsolute;
			ImGui::SetCursorPos(Corner);
			ImGui::BeginDisabled(bAbsolute);
			if (ImGui::Button("Absolute"))
			{
				Editor.bAbsolute = true;
			}
			ImGui::EndDisabled();
			ImGui::SetCursorPos(ImVec2(Corner.x, Corner.y + 30.f));
			ImGui::BeginDisabled(!bAbsolute);
			if (ImGui::Button("Relative"))
			{
				Editor.bAbsolute = false;
			}
			ImGui::EndDisabled();
			ImGui::SetCursorPos(ImVec2(Corner.x + 80.f, Corner.y));
			if (Editor.bEditGaps ? ImGui::Button("Stop Editing Gaps") : ImGui::Button("Edit Gaps"))
			{
				Editor.bEditGaps = !Editor.bEditGaps;
			}
		}

		// the selected style's bounds (InputInt StartCol / StartRow / EndCol / EndRow beside the controls rect)
		if (Editor.SelectedStyle.IsSet() && Editor.EditStyles.IsValidIndex(Editor.SelectedStyle.GetValue()))
		{
			FCellStyles& Style = Editor.EditStyles[Editor.SelectedStyle.GetValue()];
			const ImVec2 Base(Editor.ControlsRect.Z, Editor.ControlsRect.Y);
			ImGui::SetCursorPos(Base);
			ImGui::InputInt("StartCol", &Style.StartCol, 1, 100, 0); // 0x1444e77b0
			ImGui::SetCursorPos(ImVec2(Base.x, Base.y + 20.f));
			ImGui::InputInt("StartRow", &Style.StartRow, 1, 100, 0);
			ImGui::SetCursorPos(ImVec2(Base.x, Base.y + 40.f));
			ImGui::InputInt("EndCol", &Style.EndCol, 1, 100, 0);
			ImGui::SetCursorPos(ImVec2(Base.x, Base.y + 60.f));
			ImGui::InputInt("EndRow", &Style.EndRow, 1, 100, 0);
		}

		EditorDrawAxis(false); // 0x14539afa0(this, rect, 0)
		EditorDrawAxis(true);  // 0x14539afa0(this, rect, 1)

		// Styles tab: every range outlined, or only the selected one with its four edge handles (yellow; white when hovered / grabbed)
		if (Editor.Tab == 1)
		{
			for (int32 Index = 0; Index < Editor.EditStyles.Num() && Index < Editor.StyleColumnRects.Num() && Index < Editor.StyleRowRects.Num(); ++Index)
			{
				const FVector4f& A = Editor.StyleColumnRects[Index];
				const FVector4f& B = Editor.StyleRowRects[Index];
				const float X0 = WindowPos.x + FMath::Max(A.X, B.X);
				const float Y0 = WindowPos.y + FMath::Max(A.Y, B.Y);
				const float X1 = WindowPos.x + FMath::Min(A.Z, B.Z);
				const float Y1 = WindowPos.y + FMath::Min(A.W, B.W);
				if (!Editor.SelectedStyle.IsSet())
				{
					DrawList->AddRect(ImVec2(X0, Y0), ImVec2(X1, Y1), (ImU32)0x3200FFFF, 4.f, 0, 3.f);
					continue;
				}
				if (Editor.SelectedStyle.GetValue() != Index)
				{
					continue;
				}
				const FCellStyles& Style = Editor.EditStyles[Index];
				ImU32 Colors[4];
				for (int32 Edge = 0; Edge < 4; ++Edge)
				{
					Colors[Edge] = Editor.EdgeHovered[Edge] || Editor.EdgeDragging[Edge] ? 0xFFFFFFFFu : 0xFF00FFFFu;
				}
				DrawList->AddLine(ImVec2(X0, Y0), ImVec2(X0, Y1), Colors[0], 2.f); // left (0x144422bb0)
				DrawList->AddLine(ImVec2(X1, Y0), ImVec2(X1, Y1), Colors[1], 2.f); // right
				DrawList->AddLine(ImVec2(X0, Y0), ImVec2(X1, Y0), Colors[2], 2.f); // top
				DrawList->AddLine(ImVec2(X0, Y1), ImVec2(X1, Y1), Colors[3], 2.f); // bottom
				// arrows (0x144428b30): pointing in for a from-the-start index, out for a from-the-end (negative) one
				const float MidX = (X0 + X1) * 0.5f;
				const float MidY = (Y0 + Y1) * 0.5f;
				auto Arrow = [DrawList](ImVec2 Tip, ImVec2 BaseA, ImVec2 BaseB, ImU32 Color) { DrawList->AddTriangle(Tip, BaseA, BaseB, Color, 1.f); };
				if (Style.StartCol < 0) { Arrow(ImVec2(X0 + 10.f, MidY), ImVec2(X0 + 40.f, MidY - 20.f), ImVec2(X0 + 40.f, MidY + 20.f), Colors[0]); }
				else { Arrow(ImVec2(X0 + 40.f, MidY), ImVec2(X0 + 10.f, MidY - 20.f), ImVec2(X0 + 10.f, MidY + 20.f), Colors[0]); }
				if (Style.EndCol < 0) { Arrow(ImVec2(X1 - 40.f, MidY), ImVec2(X1 - 10.f, MidY - 20.f), ImVec2(X1 - 10.f, MidY + 20.f), Colors[1]); }
				else { Arrow(ImVec2(X1 - 10.f, MidY), ImVec2(X1 - 40.f, MidY - 20.f), ImVec2(X1 - 40.f, MidY + 20.f), Colors[1]); }
				if (Style.StartRow < 0) { Arrow(ImVec2(MidX, Y0 + 10.f), ImVec2(MidX - 20.f, Y0 + 40.f), ImVec2(MidX + 20.f, Y0 + 40.f), Colors[2]); }
				else { Arrow(ImVec2(MidX, Y0 + 40.f), ImVec2(MidX - 20.f, Y0 + 10.f), ImVec2(MidX + 20.f, Y0 + 10.f), Colors[2]); }
				if (Style.EndRow < 0) { Arrow(ImVec2(MidX, Y1 - 40.f), ImVec2(MidX - 20.f, Y1 - 10.f), ImVec2(MidX + 20.f, Y1 - 10.f), Colors[3]); }
				else { Arrow(ImVec2(MidX, Y1 - 10.f), ImVec2(MidX - 20.f, Y1 - 40.f), ImVec2(MidX + 20.f, Y1 - 40.f), Colors[3]); }
			}
		}
		if (!bMouseDown)
		{
			Editor.EdgeDragging[0] = Editor.EdgeDragging[1] = Editor.EdgeDragging[2] = Editor.EdgeDragging[3] = false; // +0x638 = 0
		}
		// gaps whose target fell outside the table are dropped (stable compaction of +0x5E0 / +0x5F0)
		const int32 NumColumns = Editor.EditLayout.NumColumns;
		const int32 NumRows = Editor.EditLayout.NumRows;
		Editor.EditLayout.ColumnGaps.RemoveAll([NumColumns](const FLayoutGap& Gap) { return Gap.TargetIndex >= NumColumns; });
		Editor.EditLayout.RowGaps.RemoveAll([NumRows](const FLayoutGap& Gap) { return Gap.TargetIndex >= NumRows; });
		if (!Editor.bKeepEdits)
		{
			Editor.EditLayout = Snapshot;
		}
		EditorDrawPreview(); // 0x1453b4ac0
		Editor.Splitter->Merge(DrawList); // 0x1444f7ad0
	}
	ImGui::End(); // 0x14448c820
}
