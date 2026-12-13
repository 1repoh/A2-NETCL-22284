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

	// 0x1453ef720: the texture for URL, from the cache (+0x30), joined to a pending download (+0xF8 waiters, +0x148 pending set), or downloaded
	// (HTTP GET, User-Agent "X-UnrealEngine-Agent") and decoded. Callback runs on the game thread (null on failure).
	void RequestTexture(const FString& URL, TFunction<void(UTexture*)> Callback);

private:
	TMap<FString, TArray<TFunction<void(UTexture*)>>> PendingRequests; // shipping +0xF8 / +0x148 (non-reflected)
};
