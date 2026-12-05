// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: done: SetupInputComponent (vtable 0x145379770). Binary has 5 more APlayerController slots than stock, so the "slot 455 CleanupGameViewport"
// NOTE: label is really stock slot 450 SetupInputComponent; its body confirms it (parent call, then the Enhanced Input mapping and BindAction).
// NOTE: Findings: 0x143d37b40 = APlayerController::SetShowMouseCursor; 0x144eb54f0 = ULocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>.
// NOTE: left: OnToggleDebugCam. The bound function at 0x14536b180 doesn't disassemble cleanly (TODO(ida)). The ctor only sets vtables.
// NOTE: uncertain: interface vtable +0x90/+0x98 read as ClearAllMappings/AddMappingContext (two adjacent calls; the second takes context, priority, options).
#include "AA2DebugCameraController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "InputAction.h"

void AA2DebugCameraController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	InputSubsystem->ClearAllMappings();
	FModifyContextOptions Options;
	Options.bIgnoreAllPressedKeysUntilRelease = true;
	Options.bForceImmediately = false;
	Options.bNotifyUserSettings = false;
	InputSubsystem->AddMappingContext(inputMapping, 0, Options);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);
	EnhancedInput->BindAction(inputToggleDebugCam, ETriggerEvent::Triggered, this, &AA2DebugCameraController::OnToggleDebugCam);

	SetShowMouseCursor(true);
}

void AA2DebugCameraController::OnToggleDebugCam(const FInputActionValue& Value)
{
	// TODO(ida 0x14536b180)
}
