// @reconstructed
// NOTE: done: all 9 UFUNCTIONs, NativeConstruct (binds ReportButton0..5 OnClicked), NativeTick (Super only, 0x1454b5fb0 is a jmp to the parent).
// NOTE: original file A2\Source\A2\Private\UI\ModerationPanelWidget.cpp (log lines 153, 172..232).
// NOTE: vtable verified (ictor 0x14532f160 stores 0x148507cd8 region). Slots 150..162 are UUserWidget secondary-interface thunks, not game virtuals.
// NOTE: ctor is the implicit FObjectInitializer ctor (only members zeroed: bShouldRepaint, StoredPawnList).
#include "UModerationPanelWidget.h"
#include "AVRPawn.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/InvalidationBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"

// slot 108, 0x1454b5c20
void UModerationPanelWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// shipping binds without null checks
	ReportButton0->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked0);
	ReportButton1->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked1);
	ReportButton2->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked2);
	ReportButton3->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked3);
	ReportButton4->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked4);
	ReportButton5->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked5);
}

// slot 110, 0x1454b5fb0 (tail-jumps to UUserWidget::NativeTick)
void UModerationPanelWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

// native thunk 0x145330a40, impl 0x1454b2190
void UModerationPanelWidget::InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox)
{
	if (InvalidationBox)
	{
		InvalidationBox->InvalidateCache(); // 0x1432aba80
		bShouldRepaint = true;
	}
}

// native thunk 0x1453319f0, impl 0x1454ba330
void UModerationPanelWidget::OnReportButtonClicked0()
{
	if (StoredPawnList[0])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[0], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}

// native thunk 0x145331a10, impl 0x1454ba3a0
void UModerationPanelWidget::OnReportButtonClicked1()
{
	if (StoredPawnList[1])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[1], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}

// native thunk 0x145331a30, impl 0x1454ba420
void UModerationPanelWidget::OnReportButtonClicked2()
{
	if (StoredPawnList[2])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[2], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}

// native thunk 0x145331a50, impl 0x1454ba4a0
void UModerationPanelWidget::OnReportButtonClicked3()
{
	if (StoredPawnList[3])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[3], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}

// native thunk 0x145331a70, impl 0x1454ba520
void UModerationPanelWidget::OnReportButtonClicked4()
{
	if (StoredPawnList[4])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[4], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}

// native thunk 0x145331a90, impl 0x1454ba5a0
void UModerationPanelWidget::OnReportButtonClicked5()
{
	if (StoredPawnList[5])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[5], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}

// native thunk 0x145332800, impl 0x1454cc340
void UModerationPanelWidget::TestFunction()
{
	PlayerName0->SetText(FText::FromString(FString(TEXT("TestPlayerString"))));
}

// native thunk 0x145332840, impl 0x1454d2910
void UModerationPanelWidget::UpdateTicketHoldersList(TArray<AVRPawn*>& PawnList, TArray<FString>& PlayerNameList)
{
	if (PawnList.Num() != PlayerNameList.Num())
	{
		return;
	}

	StoredPawnList = PawnList;

	auto UpdateSlot = [&PlayerNameList](UTextBlock* PlayerName, UButton* ReportButton, int32 Index)
	{
		if (PlayerName && ReportButton)
		{
			if (PlayerNameList.Num() > Index)
			{
				PlayerName->SetText(FText::FromString(PlayerNameList[Index]));
				PlayerName->SetVisibility(ESlateVisibility::Visible);
				ReportButton->SetVisibility(ESlateVisibility::Visible);
			}
			else
			{
				PlayerName->SetText(FText::GetEmpty());
				PlayerName->SetVisibility(ESlateVisibility::Hidden);
				ReportButton->SetVisibility(ESlateVisibility::Hidden);
			}
		}
	};

	for (int32 i = 0; i < 6; ++i)
	{
		switch (i)
		{
		case 0: UpdateSlot(PlayerName0, ReportButton0, 0); break;
		case 1: UpdateSlot(PlayerName1, ReportButton1, 1); break;
		case 2: UpdateSlot(PlayerName2, ReportButton2, 2); break;
		case 3: UpdateSlot(PlayerName3, ReportButton3, 3); break;
		case 4: UpdateSlot(PlayerName4, ReportButton4, 4); break;
		case 5: UpdateSlot(PlayerName5, ReportButton5, 5); break;
		default:
			UE_LOG(LogTemp, Warning, TEXT("More players than available slots in ModerationPanel"));
			break;
		}
	}
}
