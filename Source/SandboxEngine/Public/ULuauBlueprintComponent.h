// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "ULuauBlueprintComponent.generated.h"


// shipping size 0x4D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ULuauBlueprintComponent : public ULuauBehavior, public ILuauPlugin
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSetupDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBeginGamemodeDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLoadInGameDataFromPersistentsDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLoadInitialDefaultsDelegate);
	UPROPERTY(EditAnywhere, Category="A2")
	FString CustomComponentName; // 0x0458
	UPROPERTY(BlueprintAssignable)
	FLoadInitialDefaultsDelegate FLoadInInitialPersistents; // 0x0468
	UPROPERTY(BlueprintAssignable)
	FLoadInGameDataFromPersistentsDelegate FLoadInGameDataFromPersistents; // 0x0478
	UPROPERTY(BlueprintAssignable)
	FBeginGamemodeDelegate FBeginGamemode; // 0x0488
	UPROPERTY(BlueprintAssignable)
	FSetupDelegate FSetup; // 0x04B8
};
