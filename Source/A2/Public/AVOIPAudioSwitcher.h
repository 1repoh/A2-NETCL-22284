// @reconstructed
// NOTE: bin1b: added the private RefreshDeviceButtons helper (0x1454bdb40).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AVOIPAudioSwitcher.generated.h"

class UMaterial;
class UStaticMesh;

// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AVOIPAudioSwitcher : public AActor
{
	GENERATED_BODY()

public:
	AVOIPAudioSwitcher(); // ctor 0x145496d80
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> OnMaterial; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> buttonBaseMesh; // 0x02B0

	UFUNCTION()
	void BeginPlay(); // thunk 0x14534d8e0
	UFUNCTION()
	void HandleButtonPressed(const FString& buttonVal); // thunk 0x145350fa0

private:
	void RefreshDeviceButtons(); // shipping 0x1454bdb40 (name is a guess)
};
