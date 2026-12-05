// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2SpeakerManagerComponent.generated.h"

class UA2AnnouncementManagerComponent;
class UA2MusicManagerComponent;

// shipping size 0xC0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2SpeakerManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UA2AnnouncementManagerComponent> AnnouncementManager; // 0x00A8
	UPROPERTY(Instanced)
	TObjectPtr<UA2MusicManagerComponent> MusicManager; // 0x00B0
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	int32 NumSpeakersTotal = 0; // 0x00B8

	UFUNCTION(BlueprintCallable, Category="A2")
	void RegisterSpeakerLocation(const FTransform& WorldLocation, EDistrictAudioZone District); // thunk 0x1452fff80

	UA2SpeakerManagerComponent();

	virtual void BeginPlay() override;
};
