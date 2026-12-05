// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UOverlayUISubsystem.generated.h"

class UWebBrowser;

// shipping size 0xA0
UCLASS(Blueprintable, BlueprintType)
class A2_API UOverlayUISubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UWebBrowser> Browser; // 0x0048

	UFUNCTION()
	void HandleOnConsoleMessage(const FString& Message, const FString& Source, int32 Line); // thunk 0x145330710

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
};
