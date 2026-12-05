// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "ULiveNetvarImageLoader.generated.h"


// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ULiveNetvarImageLoader : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FImageLoaderMapping> Mappings; // 0x00A8
};
