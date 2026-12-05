// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "ULE_ComponentGenerator.generated.h"

class AActor;
class UPrefabComponent;

// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API ULE_ComponentGenerator : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UPrefabComponent> PrefabComponent; // 0x0028
	UPROPERTY()
	TArray<FComponentMethod> CallbackComponentMethods; // 0x0030
	UPROPERTY()
	FName ComponentName; // 0x0050

	UFUNCTION(BlueprintCallable, Category="A2")
	void BindCallbackEvent_Actor(AActor* Object, FName FunctionName); // thunk 0x14469e5c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void Blueprint_BindCallbackEvent(FName UFunctionOrEventName, const FString& UserFacingName); // thunk 0x14469e690
};
