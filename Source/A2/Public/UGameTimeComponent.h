// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UGameTimeComponent.generated.h"

class ULuauVM;

// shipping size 0x540
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGameTimeComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UGameTimeComponent(); // ctor 0x14538b6d0
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEnterGameState, int32, State);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCountdownEnd);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimerStopped);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDelegateGetCountdownTime, double, gameSeconds, bool, gameBegun);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegateGetSoundManager);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDelegateGetGameTime, double, gameSeconds, double, gameMinutes);
	UPROPERTY()
	double ClockStartedAt = 0.0; // 0x0478
	UPROPERTY()
	double SecondaryStartedAt = 0.0; // 0x0480
	UPROPERTY()
	bool IsMainCountdown = false; // 0x0488
	UPROPERTY()
	bool IsSecondaryCountdown = false; // 0x0489
	UPROPERTY()
	double ClockEndLength = 0.0; // 0x0490
	UPROPERTY()
	double SecondaryEndLength = 0.0; // 0x0498
	UPROPERTY()
	bool ShouldClockBounce = false; // 0x04A0
	UPROPERTY()
	double ClockProgress = 0.0; // 0x04A8
	UPROPERTY()
	double ClockPunishment = 0.0; // 0x04B0
	UPROPERTY()
	bool HasGameBegunTemp = false; // 0x04B8
	UPROPERTY()
	int32 StoredSecondaryTimerSecond = 0; // 0x04D0
	UPROPERTY()
	int32 StoredPrimaryTimerSecond = 0; // 0x04D4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bSwapScoreSides = false; // 0x04D8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGetGameTime OnGetGameTime; // 0x04E0
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGetSoundManager OnGetSoundManager; // 0x04F0
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGetCountdownTime OnGetCountdownTime; // 0x0500
	UPROPERTY(BlueprintAssignable)
	FOnTimerStopped OnTimerStopped; // 0x0510
	UPROPERTY(BlueprintAssignable)
	FOnCountdownEnd OnCountdownEnd; // 0x0520
	UPROPERTY(BlueprintAssignable)
	FEnterGameState EnterGameState; // 0x0530

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* LuauVM); // thunk 0x145322790
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetCountdownMinutes(); // thunk 0x145322960
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetCountdownSeconds(); // thunk 0x1453229b0
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetGameMinutes(); // thunk 0x145322a00
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetGameSeconds(); // thunk 0x145322a50
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetGameTime(); // thunk 0x145322aa0
	UFUNCTION(BlueprintCallable, Category="A2")
	float GetMsInGameClock(); // thunk 0x145322af0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsCountdownRunning(); // thunk 0x145322b70
	UFUNCTION(BlueprintCallable, Category="A2")
	void LuaSetGameBegun(bool HasBegun); // thunk 0x145322be0
	UFUNCTION(BlueprintCallable, Category="A2")
	void PauseTimer(); // thunk 0x145323290
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetTimer(); // thunk 0x1453236e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetClockBounce(bool HasBegun); // thunk 0x145323700
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetRoundTime(double ms); // thunk 0x145323bc0
	UFUNCTION()
	void SetTimer10Min(); // thunk 0x145323c40
	UFUNCTION()
	void SetTimer1Min(); // thunk 0x145323c70
	UFUNCTION()
	void SetTimer5Min(); // thunk 0x145323ca0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SkipCountdown(); // thunk 0x145323d30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SkipTimerToEnd(); // thunk 0x145323d70
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartCountdown(double ms); // thunk 0x145323db0
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimer(); // thunk 0x145323e30
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimerWithCountdown(double ms); // thunk 0x145323e50


	// ULuauBehavior / UActorComponent overrides (plain virtuals)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1453c8af0
	virtual void LuauSlot195_OnGameDataChanged() override;                                  // slot 195, 0x1453aaae0 (no Super call)
	virtual void LuauSlot199_BindGameData() override;                                       // slot 199, 0x145392610
	virtual void LuauSlot200_UnbindNetVars() override;                                      // slot 200, 0x145398340
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 202, 0x1453a4580
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override;            // slot 203, 0x1453a7380
	virtual void LuauSlot206_DrawImGuiDebug() override;                                     // slot 206, 0x1453b8260

	friend class ATimerDisplay; // Tick 0x1453c8040 reads GetGameClockMs / GetCountdownClockMs (inlined)
	friend class AScoreboard; // UpdateScore 0x1453a07c0 records GetGameClockMs into the replay

protected:
	double GetServerTimeMs() const;
	double GetElapsedGameMs() const;                      // shipping 0x1453a0960
	double GetCountdownElapsedMs(float NowMs = 0.f) const; // shipping 0x1453a10f0
	double GetGameClockMs(float NowMs = 0.f) const;        // shipping 0x1453a11d0
	double GetCountdownClockMs(float NowMs = 0.f) const;   // shipping 0x1453a1160

	// Previous-tick clock values (plain members in the unreflected gap +0x4C0..+0x4CF): written at the end of TickComponent and used to
	// detect second / end-of-timer crossings.
	double LastElapsedGameMs = 0.0;       // +0x4C0
	double LastCountdownElapsedMs = 0.0;  // +0x4C8
	// Luau property-bag writes (lookup 0x14463fe20 on the ULuauBehavior bag, then a typed setter). Their API is not reconstructed yet.
	void SetLuauNumber(FName Field, float Value); // setter 0x144643f30
	void SetLuauBool(FName Field, bool Value);    // setter 0x1446443b0
};
