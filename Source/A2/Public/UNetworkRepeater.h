// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UNetworkRepeater.generated.h"

class ULuauVM;

// shipping size 0x490
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UNetworkRepeater : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UNetworkRepeater(); // ctor 0x14538be30

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x145330560

	virtual void LuauSlot199_BindGameData() override; // slot 199, 0x145392820

	// shipping +0x478 (non-reflected dynamic multicast delegate, 0x10 bytes): broadcast by the "<prefab id>_OnServer" net event listener.
	FMulticastScriptDelegate OnServerEvent;
	// 0x1453b0ba0 (ICF-shared with UDriftballControlPanelComponent::RestartButtonOverlappedOnServer): broadcasts OnServerEvent.
	void HandleServerEvent();
};
