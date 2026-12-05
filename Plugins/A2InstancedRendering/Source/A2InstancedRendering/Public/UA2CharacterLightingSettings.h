// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2InstancedRenderingTypes.h"
#include "Engine/DeveloperSettings.h"
#include "UA2CharacterLightingSettings.generated.h"


// shipping size 0x40
UCLASS(Blueprintable, BlueprintType, Config=Game, DefaultConfig)
class A2INSTANCEDRENDERING_API UA2CharacterLightingSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Config, Category="A2")
	float CharacterLightingScale = 0.f; // 0x0038
};
