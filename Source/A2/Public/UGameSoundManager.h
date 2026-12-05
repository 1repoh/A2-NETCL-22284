// @reconstructed (no own code: verified ctor 0x14538b550, vtable 0x1484e7440)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "ULuauPlugin.h"
#include "UGameSoundManager.generated.h"

class UGameStateManagerComponent;
class UGameTimeComponent;
class USoundAttenuation;
class USoundBase;
class USoundConcurrency;

// shipping size 0x2D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGameSoundManager : public USceneComponent, public ILuauPlugin
{
	GENERATED_BODY()

public:
	// ctor 0x14538b550 (default ctor: InternalConstructor 0x145321790 does not forward the initializer)
	UGameSoundManager();

	UPROPERTY()
	bool startSoundPlayed = false; // 0x0238
	UPROPERTY()
	bool endSoundPlayed = false; // 0x0239
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGameTimeComponent> GameTimeComponent; // 0x0240
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGameStateManagerComponent> GameStateManager; // 0x0248
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundConcurrency> voiceConcurrency; // 0x0250
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundAttenuation> voiceAttenuation; // 0x0258
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> Start; // 0x0260
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> GoalSound; // 0x0268
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> Go; // 0x0270
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> Overtime; // 0x0278
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> gameStartingIn; // 0x0280
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> gameResumingIn; // 0x0288
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> getToYourPlaces; // 0x0290
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> endSound; // 0x0298
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> timerSound; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> gameEndingIn; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> GetReady; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> ThirtySecondsRemaining; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> FifteenSecondsRemaining; // 0x02C0
};
