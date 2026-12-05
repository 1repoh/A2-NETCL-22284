// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UObject/NoExportTypes.h"
#include "UNetVarImageLoaderCache.generated.h"

class UTexture;

// shipping size 0x198
UCLASS(Blueprintable, BlueprintType)
class A2_API UNetVarImageLoaderCache : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TMap<FString, TObjectPtr<UTexture>> LoadedTextures; // 0x0030
	UPROPERTY()
	TMap<FString, FDateTime> LoadedTextureTime; // 0x0080
};
