// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// (mc helper #30) Added: default ctor, slot overrides, the IImGuiDebuggable tail pad +0x458 and the non-reflected timer state +0x4A8..+0x4BA.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "UTimerComponent.generated.h"

class UAxTextRenderComponent;

// shipping size 0x4C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UTimerComponent : public ULuauBehavior, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// Shipping +0x450..+0x46F: IImGuiDebuggable base (0x20 bytes, I-vtable 0x1485470E8). Its I-side state (+0x458 registration
	// helper, +0x468 owned path conversion) is modelled in UImGuiDebuggable.h and written by the inlined interface ctor/dtor,
	// not by this class.

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimerFinished);
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<UAxTextRenderComponent>> TimerTextArrayToUpdate; // 0x0470
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bTextIncludeMilliseconds = false; // 0x0480
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnTimerFinished Finished; // 0x0488
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnTimerFinished Finished2; // 0x0498

	UFUNCTION(BlueprintCallable, Category="A2")
	void Start(float length); // thunk 0x145355890
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartCountUpFromZero(); // thunk 0x145355910
	UFUNCTION(BlueprintCallable, Category="A2")
	void StopAndResetTimer(); // thunk 0x145355930

	UTimerComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ULuauBehavior game virtuals (primary vtable slots 199/200/202/203).
	virtual void LuauSlot199_BindGameData() override;
	virtual void LuauSlot200_UnbindNetVars() override;
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override;
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override;

	// Non-reflected members (shipping offsets; zeroed by the ctor 0x14538c950)
	float TimeRemaining = 0.f;   // shipping +0x4A8 (counts down by DeltaTime)
	float TimerLength = 0.f;     // shipping +0x4AC (Start's length)
	float StartTime = 0.f;       // shipping +0x4B0 (GameState->GetServerWorldTimeSeconds() at start)
	float ElapsedMs = 0.f;       // shipping +0x4B4 ((ServerTime - StartTime) * 1000 while counting up)
	bool bTimerRunning = false;  // shipping +0x4B8
	bool bCountingUp = false;    // shipping +0x4B9
	bool bCountingDown = false;  // shipping +0x4BA

private:
	// 0x1453a1370: "MM:SS" or "MM:SS.hh" text for the text components.
	FText GetTimerText() const;
};
