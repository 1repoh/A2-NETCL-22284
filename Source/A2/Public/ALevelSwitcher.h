// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ALevelSwitcher.generated.h"

class AKeypadButton;
class UMaterial;
class UStaticMesh;

// shipping size 0x2E8
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API ALevelSwitcher : public AActor, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(Config)
	TArray<FString> Levels; // 0x02B8
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<AKeypadButton>> Keys; // 0x02C8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> OnMaterial; // 0x02D8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> buttonBaseMesh; // 0x02E0

	UFUNCTION()
	void HandleButtonPressed(const FString& buttonVal); // thunk 0x14532c2b0
};
