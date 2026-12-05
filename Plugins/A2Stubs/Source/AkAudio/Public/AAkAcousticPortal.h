// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "GameFramework/Volume.h"
#include "AAkAcousticPortal.generated.h"

class UAkPortalComponent;

// shipping size 0x2E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API AAkAcousticPortal : public AVolume
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAkPortalComponent> Portal; // 0x02D0
	UPROPERTY()
	AkAcousticPortalState InitialState; // 0x02D8
	UPROPERTY(Transient)
	bool bRequiresStateMigration = false; // 0x02D9

	UFUNCTION(BlueprintCallable, Category="A2")
	void DisablePortal(); // thunk 0x1452405e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void EnablePortal(); // thunk 0x145240620
	UFUNCTION(BlueprintPure, Category="A2")
	AkAcousticPortalState GetCurrentState() const; // thunk 0x145240900

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
