// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Pawn.h"
#include "A2LoadingPlayer.generated.h"

class APawn;

// shipping size 0x330
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API A2LoadingPlayer : public APawn
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	TObjectPtr<APawn> TargetPlayer; // 0x0320

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnTick(float delta);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void WantAddLoadingStage(const FString& Str);

	virtual void PossessedBy(AController* NewController) override;

protected:
	bool bUnknown328 = false; // shipping +0x328 (non-reflected; zeroed by the ctor, uses unknown)
};
