// @reconstructed
// NOTE: done: HandScannerOverlapped / HandScannerEndOverlapped (both thunks call the folded body 0x1453a27a0),
// NOTE: UpdateVerifiedTicketHolders (0x1453cbd40). PlayLockSound is a BlueprintImplementableEvent.
// NOTE: sub_143d79590 is read as APlayerState::GetPlayerName (pawn +0x2B8 = PlayerState). UWidgetComponent slot 342 (+0xAB0) is read as
// NOTE: RequestRenderUpdate (uncertain).
// NOTE: UpdateTicketHoldersList gets the PawnList member itself (raw-pointer view via ToRawPtrTArrayUnsafe + const_cast), as in shipping.
// NOTE: left: ctor/BeginPlay/Tick (no virtuals decomp for this class yet).
#include "AArenaModerationPanel.h"
#include "AVRPawn.h"
#include "UTicketHolder.h"
#include "UModerationPanelWidget.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/PlayerState.h"

void AArenaModerationPanel::OnHandScannerOverlap(AActor* OtherActor)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (Pawn && Pawn->IsLocallyControlled())
	{
		SavedPawn = Pawn;
		SetActorTickEnabled(true);
	}
}

// native thunk 0x14530a160, impl 0x1453a27a0
void AArenaModerationPanel::HandScannerEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	OnHandScannerOverlap(OtherActor);
}

// native thunk 0x14530a2c0, impl 0x1453a27a0
void AArenaModerationPanel::HandScannerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	OnHandScannerOverlap(OtherActor);
}

// native thunk 0x14530ab70, impl 0x1453cbd40
void AArenaModerationPanel::UpdateVerifiedTicketHolders(const TArray<TScriptInterface<ITicketHolder>>& VerifiedTicketHolders)
{
	if (VerifiedTicketHolders == LastVerifiedTicketHolders)
	{
		return;
	}
	LastVerifiedTicketHolders = VerifiedTicketHolders;

	PawnList.Empty();
	PlayerNameList.Empty();
	for (const TScriptInterface<ITicketHolder>& Holder : VerifiedTicketHolders)
	{
		AVRPawn* Pawn = Cast<AVRPawn>(Holder.GetObject());
		if (Pawn && Pawn->GetPlayerState())
		{
			PawnList.Add(Pawn);
			PlayerNameList.Add(Pawn->GetPlayerState()->GetPlayerName());
		}
	}

	if (ModerationPanelWidget && PawnList.Num() > 0)
	{
		// Shipping passes the member itself. ToRawPtrTArrayUnsafe yields a const view here, so cast the const away (same storage, no copy).
		ModerationPanelWidget->UpdateTicketHoldersList(const_cast<TArray<AVRPawn*>&>(ToRawPtrTArrayUnsafe(PawnList)), PlayerNameList);
		if (WidgetComponent)
		{
			WidgetComponent->RequestRenderUpdate();
		}
	}
}
