// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UDataTableComponent.generated.h"

class UDataTableWidget;

// Non-reflected cell value (shipping layout 0x40 bytes; the reflected FCellData stand-in has no properties).
struct FDataTableCellValue
{
	TOptional<FLinearColor> BackgroundColor; // +0x00 (set flag +0x10)
	TOptional<FLinearColor> TextColor;       // +0x14 (set flag +0x24)
	TOptional<FString> Text;                 // +0x28 (set flag +0x38)
};
class UWidgetComponent;
struct ImDrawListSplitter;

// Non-reflected state of UDataTableComponent's ImGui table editor (slot 206, 0x1453b58a0). Shipping offsets in the component; the ctor
// 0x14538ae70 sets the 0.5f / true defaults noted below.
struct FDataTableEditorState
{
	FVector2f WidgetSize = FVector2f(2000.f, 2000.f);       // +0x4E8 the table widget's absolute size (reset to 2000x2000 each frame)
	FVector4f ControlsRect = FVector4f(0.f, 0.f, 0.f, 0.f); // +0x4F0 TableRect grown by ControlsMargin to the top-left
	FVector2f ControlsMargin = FVector2f(250.f, 100.f);     // +0x500
	FVector4f TableRect = FVector4f(0.f, 0.f, 0.f, 0.f);    // +0x508 (min x, min y, max x, max y) in window space
	bool bAutoUpdate = false;                                // +0x518 "AutoUpdate##Test"
	float Scale = 0.5f;                                      // +0x51C "Scale" (ctor default 0.5)
	bool bAbsolute = false;                                  // +0x520 Absolute (pixel overrides) / Relative (fills)
	bool bEditGaps = false;                                  // +0x521
	bool bKeepEdits = true;                                  // +0x524 cleared to roll this frame's edits back
	int32 Tab = 0;                                           // +0x528 0 Layout, 1 Styles, 2 Data
	TOptional<int32> ColumnHovered;                          // +0x52C
	TArray<bool> ColumnLocked;                               // +0x538
	TOptional<int32> RowHovered;                             // +0x548
	TArray<bool> RowLocked;                                  // +0x550
	TOptional<int32> ColumnGapDrag;                          // +0x560
	TOptional<int32> RowGapDrag;                             // +0x568
	TSharedPtr<ImDrawListSplitter> Splitter;                 // +0x570 (ImDrawListSplitter inline in shipping)
	FLayoutSettings EditLayout;                              // +0x588 working copy of Layout
	TArray<FCellStyles> EditStyles;                          // +0x600 working copy of SharedStyles
	TArray<FVector4f> StyleColumnRects;                      // +0x610 (shipping: one 32-byte {column rect, row rect} per style)
	TArray<FVector4f> StyleRowRects;
	TArray<FIntRect> StyleCells;                             // +0x620 {StartCol, StartRow, EndCol, EndRow} per style
	TOptional<int32> SelectedStyle;                          // +0x630
	bool EdgeDragging[4] = { true, true, true, true };       // +0x638 left / right / top / bottom edge of the selected style
	bool EdgeHovered[4] = { true, true, true, true };        // +0x63C
	bool bWindowOpen = false;                                // +0x640 "Table Editor"
};

// shipping size 0x6F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UDataTableComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UDataTableComponent(); // ctor 0x14538ae70
	UPROPERTY()
	TArray<FStyleOverRange> Test3; // 0x0648
	UPROPERTY()
	FStyleOverRange Test2; // 0x0658
	UPROPERTY(Instanced)
	TObjectPtr<UDataTableComponent> HostTable; // 0x06B0
	UPROPERTY()
	TArray<TObjectPtr<UDataTableComponent>> TablesToCopyToo; // 0x06B8
	UPROPERTY()
	bool IsInDataTransaction = false; // 0x06D8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> WidgetComponent; // 0x06E0

	UFUNCTION()
	void BeginDataTransaction(); // thunk 0x1453173c0
	UFUNCTION()
	void ClearCellBackgroundColor(const FLinearColor& Text, int32 Row, int32 Col); // thunk 0x145317520
	UFUNCTION()
	void ClearCellTextColor(const FLinearColor& Text, int32 Row, int32 Col); // thunk 0x145317670
	UFUNCTION()
	void EndDataTransaction(); // thunk 0x1453178b0
	UFUNCTION()
	int32 GetIndex(const FString& Test); // thunk 0x145317ca0
	UFUNCTION(BlueprintPure, Category="A2")
	UDataTableWidget* GetTest(); // thunk 0x143a4dc10
	UFUNCTION()
	void SetCellBackgroundColor(const FLinearColor& Text, int32 Row, int32 Col); // thunk 0x145318650
	UFUNCTION()
	void SetCellText(const FString& Text, int32 Row, int32 Col); // thunk 0x1453187b0
	UFUNCTION()
	void SetCellTextColor(const FLinearColor& Text, int32 Row, int32 Col); // thunk 0x145318af0
	UFUNCTION()
	void SetColumnGaps(const TArray<FLayoutGap>& ColumnGaps); // thunk 0x145319030
	UFUNCTION()
	void SetLayoutStyle(const FLayoutSettings& Settings); // thunk 0x145319a10
	UFUNCTION()
	void SetRowGaps(const TArray<FLayoutGap>& RowGaps); // thunk 0x145319d90
	UFUNCTION()
	void SetSharedStyles(const TArray<FStyleOverRange>& Styles); // thunk 0x14531a340

	// Non-reflected (shipping offsets)
	TArray<TArray<FDataTableCellValue>> CommittedCells; // shipping +0x450
	FLayoutSettings Layout;                             // shipping +0x460 (NumColumns / NumRows wrap negative indices)
	TArray<FStyleOverRange> SharedStyles;               // shipping +0x4D8
	TArray<TArray<FDataTableCellValue>> PendingCells;   // shipping +0x6C8

	// Non-reflected state of the ImGui table editor (slot 206, see FDataTableEditorState)
	FDataTableEditorState Editor;

	// slot 206, 0x1453b58a0: the copyFrom / copyId controls and the "Table Editor" window.
	virtual void LuauSlot206_DrawImGuiDebug() override;

protected:
	// helpers of slot 206 (names INFERRED)
	void EditorResetFromTable();                          // inlined "Edit Table" / "Setup": working copies from Layout / SharedStyles
	void EditorApply();                                   // inlined "Update": apply to the widget + write the four blobs
	void EditorDrawAxis(bool bRows);                      // 0x14539afa0 (this, rect, bRows)
	void EditorDrawPreview();                             // 0x1453b4ac0
	void WriteBytesTo(const FNetVarRef& Root, const TCHAR* Field, const TArray<uint8>& Bytes); // 0x145313c30 on any root

protected:
	// shipping 0x1453162f0: wraps negative indices and grows PendingCells so [Row][Col] exists.
	FDataTableCellValue& GetOrAddPendingCell(int32& Row, int32& Col);

public:
	// slot 199 0x145391570: widget Setup, the three byte fields of gameData (layoutSettings / sharedStyles / tableData) subscribed and
	// applied, the serverData copyFrom / copyId mirror registry, the widget cull distance, a redraw.
	virtual void LuauSlot199_BindGameData() override;
	virtual bool LuauSlot192_UpgradeObjectData(int32 NewVersion, FNetworkedObject* ObjectData) override; // slot 192, 0x1453a8f90
	virtual void LuauSlot197_BindServerData() override;                                                 // slot 197, 0x1453c0f40
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override;                        // slot 203, 0x1453a6990 (no Super call)
	// Slots 209..211 are new virtuals of this class (the vtable's last three entries): the byte-blob appliers.
	virtual void ApplyLayoutBytes(const TArray<uint8>& Bytes); // slot 209, 0x1453afac0
	virtual void ApplyStylesBytes(const TArray<uint8>& Bytes); // slot 210, 0x1453b0d80
	virtual void ApplyTableBytes(const TArray<uint8>& Bytes);  // slot 211, 0x1453b1320
	void OnLayoutBytes();  // 0x145390200 (jmp vtable slot 209)
	void OnStylesBytes();  // 0x14539020c (jmp vtable slot 210)
	void OnTableBytes();   // 0x145390218 (jmp vtable slot 211)
	UDataTableWidget* GetTableWidget() const; // 0x1453a1290
	void ApplyToWidget(UDataTableWidget* Widget) const; // layout, shared styles, then every committed cell
	void WriteBytes(const TCHAR* Field, const TArray<uint8>& Bytes); // 0x145313c30 on the gameData leaf
	TArray<uint8> ReadBytes(const TCHAR* Field) const;
};
