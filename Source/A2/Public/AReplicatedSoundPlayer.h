// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AReplicatedSoundPlayer.generated.h"

class UAudioComponent;
class USoundWave;
class UStaticMeshComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AReplicatedSoundPlayer : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Instanced, Category="A2")
	TObjectPtr<UAudioComponent> sound; // 0x0298
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	TObjectPtr<USoundWave> soundWave; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category="A2")
	TArray<TObjectPtr<UAudioComponent>> sounds; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> mesh; // 0x02B8
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	float soundStartTime = 0.f; // 0x02C0
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnRep_SoundPlaying, Category="A2")
	bool isSoundPlaying = false; // 0x02C4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool playOnStart = false; // 0x02C5
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool shouldLoop = false; // 0x02C6
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool muted = false; // 0x02C7

	// ctor 0x14540d280 (ictor 0x145338260 forwards the FObjectInitializer)
	AReplicatedSoundPlayer(const FObjectInitializer& ObjectInitializer);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	// vslot 114, 0x145417ef0
	virtual void BeginPlay() override;

	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_StartSound(USoundWave* soundWaveArg); // thunk 0x1453036d0
	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_StopSound(); // thunk 0x14345ff20
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void DelayOnGameStartBeforeStartingSound();
	UFUNCTION(BlueprintCallable, Category="A2")
	void MuteSound(); // thunk 0x145339990
	UFUNCTION()
	void OnRep_SoundPlaying(); // thunk 0x145339d90
	UFUNCTION(BlueprintCallable, Category="A2")
	void RestartSound(); // thunk 0x145339ff0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void StartSound();
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnmuteSound(); // thunk 0x14533aa40
};
