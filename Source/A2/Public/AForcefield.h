// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AForcefield.generated.h"

class UGameStateManagerComponent;

// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AForcefield : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x145495ef0 (default ctor: InternalConstructor 0x14531cee0 does not forward the initializer)
	AForcefield();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGameStateManagerComponent> GameStateManager; // 0x0298
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool testEnable = false; // 0x02A0

	virtual void Tick(float DeltaTime) override; // slot 158, 0x14303e6e0

protected:
	virtual void BeginPlay() override; // slot 114, 0x143033410
};
