// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UArenaSignUpComponent.generated.h"

class AArenaSignUpActor;
class AModuleSlot;
class ATeamDisplay;
class ATicketManager;

// shipping size 0x4A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UArenaSignUpComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UArenaSignUpComponent(); // ctor 0x14538a930
	UPROPERTY()
	TObjectPtr<AModuleSlot> Slot; // 0x0480
	UPROPERTY()
	TObjectPtr<ATicketManager> TicketManager; // 0x0488
	UPROPERTY()
	TObjectPtr<AArenaSignUpActor> ArenaSignUpActor; // 0x0490
	UPROPERTY()
	TObjectPtr<ATeamDisplay> ArenaSignUpDisplay; // 0x0498

	UFUNCTION()
	void GetTicketManager(); // thunk 0x14530a140
};
