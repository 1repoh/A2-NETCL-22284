// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/DeveloperSettings.h"
#include "USpectatorManagerSettings.generated.h"

class ASpectatorCameraManagerPawn;
class UBrowserWidget;

// shipping size 0x48
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class A2_API USpectatorManagerSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSubclassOf<ASpectatorCameraManagerPawn> SpectatorCameraManagerPawn; // 0x0038
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSubclassOf<UBrowserWidget> BrowserWidget; // 0x0040
};
