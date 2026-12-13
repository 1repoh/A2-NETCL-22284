// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/TextRenderComponent.h"
#include "UAxTextRenderComponent.generated.h"


// shipping size 0x570
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UAxTextRenderComponent : public UTextRenderComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RenderCullDistanceInMeters = 0.f; // 0x0560
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RenderCullDistanceSquared = 0.f; // 0x0564
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldRegisterWithTextRendererSubsystem = false; // 0x0568

	UFUNCTION(BlueprintPure, Category="A2")
	float GetRenderCullDistance() const; // thunk 0x145303a60

	bool bCulledByTextRenderer = false; // shipping +0x569, non-reflected; written by UA2TextRendererSubsystem::Tick 0x1453f9190 (bin3 #3, Theo-approved)

	UAxTextRenderComponent(); // shipping 0x1453d7f50

	virtual void BeginPlay() override;                                       // slot 118, 0x1453de8c0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1453e8470
};
