// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/GameUserSettings.h"
#include "UA2GameUserSettings.generated.h"


// shipping size 0x180
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class A2_API UA2GameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FString SpectatorOverlayUrl; // 0x0148
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool SpectatorUseCustomUIDir = false; // 0x0158
	UPROPERTY(EditAnywhere, Config, Category="A2")
	float ReplayFileSaveInterval = 0.f; // 0x015C
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool EnableLods = false; // 0x0160
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool EnableVoip = false; // 0x0161
	UPROPERTY(EditAnywhere, Config, Category="A2")
	FString DefaultCameraId; // 0x0168
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bRecordOnStartup = false; // 0x0178
	UPROPERTY(EditAnywhere, Config, Category="A2")
	float MaximumReplayDuration = 0.f; // 0x017C

	UA2GameUserSettings(const FObjectInitializer& ObjectInitializer);
};
