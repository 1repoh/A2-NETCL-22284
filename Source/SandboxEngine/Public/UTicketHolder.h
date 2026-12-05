// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/Interface.h"
#include "UTicketHolder.generated.h"

class AModuleSlot;


// shipping size 0x28
UINTERFACE(BlueprintType)
class SANDBOXENGINE_API UTicketHolder : public UInterface
{
	GENERATED_BODY()
};

class SANDBOXENGINE_API ITicketHolder
{
	GENERATED_BODY()

public:
	// Native (non-reflected) interface. Shipping interface vtable has 37 slots (AVRPawn's copy: vtable 0x14854d568 at AVRPawn+0x348).
	// Slot 0 = virtual dtor, slot 1 = _getUObject (both from GENERATED_BODY). Declared below in slot order; slots 3, 4, 6, 9, 17, 19,
	// 24, 26, 28 and 30 are not used by ATicketManager and are still undeclared. Slots 2,5,7,8,29,31,36 carry their verified names: in
	// shipping AVRPawn's UHT-generated Client_* RPC callers fill those slots directly (verified via ProcessEvent FNames), so AVRPawn's
	// UFUNCTION declarations override them implicitly. Every other name is INFERRED from behavior. Where AVRPawn's slot is a forwarder to
	// an AVRPawn UFUNCTION (slots 11, 15, 16, 32, 33), that UFUNCTION's exec thunk calls its body directly (non-virtually), so the UFUNCTION
	// is not the interface function itself and the interface name differs from it.
	// Slot map from AVRPawn (offsets relative to AVRPawn): 12 -> PawnCurrentTicket (+0x1D90), 14 -> CurrentTeamIndex (+0x1D78) setter,
	// 19 -> rootCollision (+0x5D8), 18 -> storedName copy (+0x1150), 22/23 -> bArenaSignUpAlertReceived (+0x1C86) set/get,
	// 27 -> GameModeSlot (+0x1D18) set; 2,3,28,29,30,31,36 call BlueprintImplementableEvents (ProcessEvent) on the implementer.
	// Default bodies: the interface's own vtable is not in the binary (AVRPawn's ctor stores only 0x14854D568 at +0x348 and AVRPawn is the
	// only implementer), so there are no shipping slot bodies to copy; the defaults are neutral and exist only so implementers compile.
	// AVRPawn must override slots 11, 15, 16, 20, 21, 25, 32-35 (forwarders listed per slot) for them to do anything in our build.
	virtual void Client_TicketGiveSuccess(int32 CurrentTicket, bool bSilent) {}    // slot 2 (+0x10); AVRPawn: its Client RPC (UHT caller) fills the slot
	virtual void Client_TicketCheckSuccess(int32 CurrentTicket, const FTeamColor& TeamColor, int8 TeamIndex, AModuleSlot* Slot, bool bSilent) {} // slot 5 (+0x28); AVRPawn Client RPC
	virtual void Client_SetQuestCompleted(const FString& String) {}                // slot 7 (+0x38); AVRPawn Client RPC
	virtual void Client_EmitStatEvent(const FString& String, int32 I) {}            // slot 8 (+0x40); AVRPawn Client RPC
	virtual int8 GetTicketTeamIndex() const { return -1; }                         // slot 10 (+0x50)
	virtual FTeamColor GetTicketPreferredTeam() const { return FTeamColor(); }     // slot 11 (+0x58); AVRPawn 0x14534b7b0: return GetPawnPreferredTeam() (0x1454eafa0)
	virtual int32 GetCurrentTicket() const { return 0; }                           // slot 12 (+0x60)
	virtual void SetCurrentTicket(int32 Ticket) {}                                 // slot 13 (+0x68)
	virtual void SetTicketTeamIndex(uint8 TeamIndex) {}                            // slot 14 (+0x70)
	virtual void SetTicketTeamColor(const FTeamColor& TeamColor, int8 TeamIndex) {} // slot 15 (+0x78); AVRPawn 0x14534ba00 -> SetColorAndTeamIndex body 0x1454e4e10
	virtual void SetTicketWasWaiting(bool bWaiting) {}                             // slot 16 (+0x80); AVRPawn 0x14534bc20 -> SetWasWaiting body 0x145504370 (bWasWaiting +0x1D61)
	virtual FString GetTicketHolderName() const { return FString(); }              // slot 18 (+0x90), AVRPawn returns storedName
	virtual FString GetTicketSlotID() const { return FString(); }                  // slot 20 (+0xA0); AVRPawn 0x14534bc80: copy of SlotID (+0x1D80)
	virtual bool GetTicketWasWaiting() const { return false; }                     // slot 21 (+0xA8); AVRPawn 0x14534bcf0: bWasWaiting (+0x1D61)
	virtual void SetArenaSignUpAlertReceived(bool bReceived) {}                    // slot 22 (+0xB0)
	virtual bool GetArenaSignUpAlertReceived() const { return false; }             // slot 23 (+0xB8)
	virtual AModuleSlot* GetTicketModuleSlot() const { return nullptr; }           // slot 25 (+0xC8); AVRPawn 0x14534b680: GameModeSlot (+0x1D18)
	virtual void SetTicketModuleSlot(AModuleSlot* Slot) {}                         // slot 27 (+0xD8), AVRPawn sets GameModeSlot
	virtual void Client_StartVerifiedTimer() {}                                    // slot 29 (+0xE8); AVRPawn Client RPC
	virtual void Client_SetQueueTimer(bool value) {}                               // slot 31 (+0xF8); AVRPawn Client RPC
	virtual void SetTicketCollisionType(FName CollisionType) {}                    // slot 32 (+0x100); AVRPawn 0x14534ae70 -> ChangeCollisionType body 0x1454e08c0
	virtual void DisableTicketHolderGrabbing(float Time) {}                        // slot 33 (+0x108); AVRPawn 0x14534b650 -> DisableGrabbingFor body 0x1454e71c0
	virtual FVector GetTicketHolderGravityDirection() const { return FVector::ZeroVector; } // slot 34 (+0x110); AVRPawn 0x14534b6c0: GetGravityDirection() (virtual, APawn slot 241)
	virtual void SetTicketHolderVelocity(FVector Velocity, bool bIgnoreLimit) {}   // slot 35 (+0x118); AVRPawn 0x14534bbd0: SetVelocity(copy, bIgnoreLimit) (0x145504240)
	virtual void Client_TeamClearSuccess(bool bResetCurrentTicket, bool bFireSuccessEvent, bool bResetCollisionType) {} // slot 36 (+0x120); AVRPawn Client RPC
};
