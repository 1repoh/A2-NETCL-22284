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

// shipping size 0x6F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UDataTableComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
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
	int32 ColumnCount = 0;                              // shipping +0x460 (added to negative column indices)
	int32 RowCount = 0;                                 // shipping +0x464 (added to negative row indices)
	TArray<TArray<FDataTableCellValue>> PendingCells;   // shipping +0x6C8

protected:
	// shipping 0x1453162f0: wraps negative indices and grows PendingCells so [Row][Col] exists.
	FDataTableCellValue& GetOrAddPendingCell(int32& Row, int32& Col);
};
