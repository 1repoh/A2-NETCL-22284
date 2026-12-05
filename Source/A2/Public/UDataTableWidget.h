// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "Framework/Text/TextLayout.h"
#include "UDataTableWidget.generated.h"

class UDataTableEntry;
class UDataTableGrid;
class UWidgetTree;

// Native (non-reflected) recursive grid node used by UDataTableWidget at +0x3B0 (0x148 bytes; init 0x145314260, dtor 0x145314a80).
struct FDataTableGridNode
{
	int32 Type = 0;                              // +0x000: 0 = cell grid, 1 = nested nodes (Children), other = single cell
	TSubclassOf<UDataTableEntry> TableClass;     // +0x008
	UWidgetTree* WidgetTree = nullptr;           // +0x010
	UDataTableGrid* GridBody = nullptr;          // +0x018
	uint8 Unknown_0x20[0x10] = {};               // +0x020 TODO(ida 0x1453bf130)
	FLayoutSettings Layout;                      // +0x030 (init sets +0x48 = DefaultColumnFill = 1.0f)
	TArray<uint8> UnknownArrays[6];              // +0x0A8..+0x107 TODO(ida 0x1453bf130): element types unknown
	TArray<FDataTableGridNode> Children;         // +0x108
	TArray<TArray<UDataTableEntry*>> Cells;      // +0x118
	TArray<uint8> UnknownArrays2[2];             // +0x128, +0x138 TODO(ida 0x1453bf130)

	FDataTableGridNode() { Layout.DefaultColumnFill = 1.0f; }

	bool IsValidCell(int32 Row, int32 Col) const;                 // 0x1453a3640
	UDataTableEntry* const* FindCell(int32 Row, int32 Col) const; // 0x1453a0a20
};

// Element of UDataTableWidget's cell rows at +0x558 (16 bytes).
struct FDataTableCellRow
{
	uint8 Unknown_0x0[8] = {};                   // +0x0 TODO: not read by the reconstructed code
	UDataTableEntry* Entry = nullptr;            // +0x8
};

// shipping size 0x588
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UDataTableWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UDataTableWidget(const FObjectInitializer& ObjectInitializer); // 0x145314510

	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UDataTableEntry> TableClass; // 0x02E0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UDataTableGrid> gridBody; // 0x02E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FCellStyle StyleTest; // 0x02F0
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FLayoutSettings CurrentSettings; // 0x0338

	UFUNCTION(BlueprintCallable, Category="A2")
	void ApplyCellStyleRange(const FCellStyle& Style, int32 StartRow, int32 StartCol, int32 EndRow, int32 EndCol); // thunk 0x145316f90
	UFUNCTION(BlueprintCallable, Category="A2")
	void ApplyCellStyles(const FCellStyles& Style); // thunk 0x145317200
	UFUNCTION(BlueprintCallable, Category="A2")
	void ApplyTextJustification(ETextJustify::Type Justification); // thunk 0x145317340
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsValidIndex(int32 Row, int32 Col); // thunk 0x145317e80
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCellText(const FString& Text, int32 Row, int32 Col); // thunk 0x145318970
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetLayout(const FLayoutSettings& NewSettings); // thunk 0x145319740
	UFUNCTION(BlueprintCallable, Category="A2")
	void Setup(); // thunk 0x14531a5f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void Test(); // thunk 0x14531a610

private:
	FDataTableGridNode GridNode;                // +0x3B0
	TArray<uint8> UnknownArrays_0x4F8[6];       // +0x4F8..+0x557 TODO(ida 0x145315a00): element types unknown
	TArray<TArray<FDataTableCellRow>> CellRows; // +0x558
	TArray<uint8> UnknownArrays_0x568[2];       // +0x568, +0x578
};
