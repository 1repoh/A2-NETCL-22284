// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/DebugCameraController.h"
#include "InputActionValue.h"
#include "AA2DebugCameraController.generated.h"

class UInputAction;
class UInputMappingContext;

// shipping size 0xA00
UCLASS(Blueprintable, BlueprintType, Config=Game, NotPlaceable)
class A2_API AA2DebugCameraController : public ADebugCameraController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> inputMapping; // 0x09F0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleDebugCam; // 0x09F8

	virtual void SetupInputComponent() override;

protected:
	void OnToggleDebugCam(const FInputActionValue& Value); // bound handler (shipping delegate target 0x14536b180, unresolved)
};
