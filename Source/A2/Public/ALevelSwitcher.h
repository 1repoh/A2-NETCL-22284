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
	ALevelSwitcher(); // ctor 0x14540b690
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

	// shipping global 0x1495df8a0 (TMulticastDelegate<void(const FString&)>): the pressed level value. UServerSwitcherComponent binds it in
	// BeginPlay (slot 118, 0x145364360) and unbinds in slot 0x14536ef10.
	static TMulticastDelegate<void(const FString&)> OnLevelSwitchRequested;

	virtual void BeginPlay() override; // slot 114, 0x145416c90
	// 0x14541ff90 (name inferred): one AKeypadButton per Levels entry, stacked below the switcher.
	void EnableLevelSwitcher();
	// 0x145411d20 (the a2.DisableLevelSwitcher lambda body): destroys every key and empties Keys.
	void DisableLevelSwitcher();
};
