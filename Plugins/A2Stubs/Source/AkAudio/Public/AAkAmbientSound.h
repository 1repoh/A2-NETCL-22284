// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "GameFramework/Actor.h"
#include "AAkAmbientSound.generated.h"

class UAkAudioEvent;
class UAkComponent;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API AAkAmbientSound : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UAkAudioEvent> AkAudioEvent; // 0x0298
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAkComponent> AkComponent; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool StopWhenOwnerIsDestroyed = false; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool AutoPost = false; // 0x02A9

	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void StartAmbientSound(); // thunk 0x145242280
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void StopAmbientSound(); // thunk 0x1452422a0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
