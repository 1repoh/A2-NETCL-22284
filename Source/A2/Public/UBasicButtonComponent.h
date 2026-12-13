// @reconstructed (header; mc helper #9) Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UBasicButtonComponent.generated.h"

class AKeypadButton;
class ULuauVM;

// shipping size 0x4C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UBasicButtonComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnButtonPress);
	UPROPERTY(BlueprintAssignable)
	FOnButtonPress OnButtonPressEvent; // 0x0478

	// Non-reflected members (shipping offsets; ctor 0x14538acc0 initializes all four). Names INFERRED from use.
	FString CachedButtonText = "";  // shipping +0x488 last "buttonText" net value pushed to keypadButton (slot 195 0x1453aa3c0)
	FString SavedButtonText = "";   // shipping +0x498 "buttonText" net value saved by OnDisableServer 0x1453aeea0 before "COOL\nDOWN"
	float CooldownLength = -1.f;    // shipping +0x4A8 mirror of the "cooldownLength" net value (slot 195)
	bool bOnCooldown = false;       // shipping +0x4AC mirror of the "onCooldown" net value (slot 195)

	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<AKeypadButton> keypadButton; // 0x04B0

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x14530eda0
	UFUNCTION()
	void LuaDisableButton(); // thunk 0x14530f660
	UFUNCTION()
	void LuaEnableButton(); // thunk 0x14530f680
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetButtonText(const FString& newText); // thunk 0x14530fa80
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOnCooldown(bool newBool); // thunk 0x14530fce0

	// shipping 0x14538acc0 (ictor 0x14530cfd0): default ctor (calls ULuauBehavior::ULuauBehavior() 0x1446c0250).
	UBasicButtonComponent();

	virtual void BeginPlay() override; // slot 118, 0x1453953d0

	// ULuauBehavior game virtuals (primary vtable 0x1484cbf40).
	virtual void LuauSlot193_BindPrefab() override;                                         // slot 193, 0x1453a3330 (jmp Super)
	virtual void LuauSlot195_OnGameDataChanged() override;                                  // slot 195, 0x1453aa3c0
	virtual void LuauSlot199_BindGameData() override;                                       // slot 199, 0x1453913e0
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 202, 0x1453a4120
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override;            // slot 203, 0x1453a6780
	virtual void LuauSlot206_DrawImGuiDebug() override;                                     // slot 206, 0x1453b5430

private:
	// 0x1453a93a0: bound to keypadButton's OnLocalButtonPressedNative (AKeypadButton +0x2C0) in BeginPlay.
	void HandleKeypadButtonPressed(const FString& ButtonValue);
	// Server listeners for "<NetworkGUId>_ButtonComponent_On{Press,Disable,Enable}_Server", registered by slot 199.
	void OnPressServer();   // 0x1453a9470
	void OnDisableServer(); // 0x1453aeea0
	void OnEnableServer();  // 0x1453af660
};
