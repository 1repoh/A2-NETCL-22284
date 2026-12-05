// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/DeveloperSettings.h"
#include "UReplaySubsystemSettings.generated.h"

class AActor;
class APlayerRenderer;
class ASpectatorRenderer;

// shipping size 0x68
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class A2_API UReplaySubsystemSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSubclassOf<APlayerRenderer> PlayerRendererBP; // 0x0038
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSubclassOf<ASpectatorRenderer> SpectatorRendererBP; // 0x0040
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSubclassOf<AActor> BallRendererBP; // 0x0048
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSubclassOf<APlayerRenderer> InstantReplayPlayerRendererBP; // 0x0050
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSubclassOf<APlayerRenderer> InstantReplayPlayerRendererBPLQ; // 0x0058
	UPROPERTY(EditAnywhere, Config, Category="A2")
	TSubclassOf<AActor> InstantReplayBallRendererBP; // 0x0060
};
