// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ADiscEntity.h"
#include "AGolfBall.generated.h"

class AGolfHole;

// shipping size 0x5C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfBall : public ADiscEntity
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnStrokeCountChanged, Category="A2")
	int32 StrokeCount = 0; // 0x05A8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AGolfHole> OwningHole; // 0x05B0

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnStrokeCountChanged(); // thunk 0x1452e3e80
};
