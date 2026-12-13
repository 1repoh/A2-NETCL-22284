// NOTE(Theo): BindLuauClasses 0x14545bcd0 builds _G.Camera through A2LuauClasses; hand-edited, do NOT regen.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "ULuauPlugin.h"
#include "ULuauCameraPlugin.generated.h"

class AActor;
class ULuauVM;
class UPostProcessSettingsProxy;
class USpectatorDebug;
class UCameraLoader;

// shipping size 0x130
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ULuauCameraPlugin : public UActorComponent, public ILuauPlugin
{
	GENERATED_BODY()

public:
	ULuauCameraPlugin(); // ctor 0x145455b10
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> TempGoalVFX; // 0x00B8
	UPROPERTY()
	TObjectPtr<UPostProcessSettingsProxy> PostProcessSettingsProxy; // 0x00C0
	UPROPERTY()
	TObjectPtr<USpectatorDebug> Debug; // 0x00C8

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x14532c010

	virtual void InitializeComponent() override; // slot 116, 0x14546a650

	UCameraLoader* CameraLoader = nullptr; // shipping +0xB0 (non-reflected; Owner's UCameraLoader, cached in InitializeComponent)
};
