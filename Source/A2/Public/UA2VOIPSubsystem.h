// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UImGuiDebuggable.h"
#include "UA2VOIPSubsystem.generated.h"

class AVOIPAudioSwitcher;
class AVRPawn;

// shipping size 0x168
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2VOIPSubsystem : public UGameInstanceSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UA2VOIPSubsystem(); // ctor 0x145307bb0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	double LocalUserAudioPeakInDecibels = 0.0; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FString> PositionalChannelParticipants; // 0x00A0
	UPROPERTY()
	TObjectPtr<AVOIPAudioSwitcher> worldSwitcher; // 0x00B0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 AudibleDistance = 0; // 0x00B8
	UPROPERTY(EditAnywhere, Category="A2")
	double AudioFadeIntensityByDistance = 0.0; // 0x00C0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 ConversationalDistance = 0; // 0x00C8
	UPROPERTY(Config)
	FString Domain; // 0x00D0
	UPROPERTY(Config)
	FString Issuer; // 0x00F0
	UPROPERTY(Config)
	FString Server; // 0x0128
	UPROPERTY(Config)
	FString SigningKey; // 0x0138

	// Non-reflected (shipping offsets). +0x88: broadcast (parameterless Broadcast 0x140fda4b0) after the positional settings change
	// (UA2OnlineCommunicationsComponent::UpdateVivoxPositionalSettings 0x14544bc30); +0xE8: the Vivox fade model written there. Names INFERRED.
	TMulticastDelegate<void()> OnPositionalSettingsChanged; // +0x88
	int32 FadeModel = 0;                                    // +0xE8

	UFUNCTION(BlueprintCallable, Category="A2")
	void MuteInput(const bool bMute); // thunk 0x14530a560
	UFUNCTION(BlueprintCallable, Category="A2")
	void MutePawnForMe(AVRPawn* Pawn, bool bMute); // thunk 0x14530a5f0
};
