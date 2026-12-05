// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/Scene.h"
#include "Subsystems/WorldSubsystem.h"
#include "USpectatorManager.generated.h"

class ASpectatorCameraManagerPawn;
class APlayerController;

// shipping size 0x740
UCLASS(Blueprintable, BlueprintType)
class A2_API USpectatorManager : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Transient, Category="A2")
	TArray<TObjectPtr<ASpectatorCameraManagerPawn>> SpectatorCameraManagerPawns; // 0x0030
	UPROPERTY()
	FPostProcessSettings OriginalPostProcessSettings; // 0x0040

	/** shipping 0x1454c7cf0: called by AVRPlayerController::EnableSpectatorMode. Saves 9 post-process values of the local
	 *  player's vrCamera into OriginalPostProcessSettings and toggles their bOverride_ flags, then sets VSync to bEnable. */
	void SetSpectatorPostProcessOverrides(bool bEnable);
	/** shipping 0x1454c0dc0: copies the 9 values saved by SetSpectatorPostProcessOverrides back into the local vrCamera.
	 *  Leaves the bOverride_ flags and VSync alone. Called by UPostProcessSettingsProxy::Reset. Name reconstructed. */
	void RestoreSpectatorPostProcessSettings();
	/** shipping 0x1454aa300 (SpectatorManager.cpp:38-53; name inferred; caller AVRPawn::Server_AttemptTakeOwnershipOfSpectatorManager
	 *  0x1455022C0): deferred-spawns USpectatorManagerSettings::SpectatorCameraManagerPawn at the controller's pawn, marks the player
	 *  state spectator, possesses the new pawn and destroys the old one. Added by mc helper #40 for AVRPawn. */
	void TakeOwnership(APlayerController* PlayerController);
};
