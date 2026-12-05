// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2RecoveryNavNode.generated.h"

class UBillboardComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2RecoveryNavNode : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x1453d4860 (default ctor: InternalConstructor 0x1452f3a70 does not forward the initializer)
	AA2RecoveryNavNode();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBillboardComponent> BillboardComponent; // 0x0298

protected:
	virtual void BeginPlay() override; // slot 114, 0x143033410
};
