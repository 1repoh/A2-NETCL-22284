// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "ULiveNetvarImageLoader.generated.h"


// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ULiveNetvarImageLoader : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FImageLoaderMapping> Mappings; // 0x00A8

	virtual void BeginPlay() override;                                       // slot 118, 0x1453deb90
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1453e8640

	// 0x1453f1230 (name inferred): with a URL longer than one character and a dynamic material, the texture is requested from the world's
	// UNetVarImageLoaderCache and, once loaded, set on every parameter of the mapping.
	void LoadImage(class UMaterialInstanceDynamic* Material, const FString& URL, const FImageLoaderMapping& Mapping);
};
