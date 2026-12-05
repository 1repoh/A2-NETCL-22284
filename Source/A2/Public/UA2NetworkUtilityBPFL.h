// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UA2NetworkUtilityBPFL.generated.h"

class AActor;
class UActorComponent;
class UObject;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2NetworkUtilityBPFL : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static EA2NetMode GetNetMode(const UObject* Context); // thunk 0x145330680
	UFUNCTION(BlueprintPure, Category="A2")
	static bool HasActorAuthority(const AActor* Actor); // thunk 0x145330850
	UFUNCTION(BlueprintPure, Category="A2")
	static bool HasActorComponentAuthority(const UActorComponent* ActorComponent); // thunk 0x1453308e0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool HasWorldAuthority(const UObject* Context); // thunk 0x145330970
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsClient(const UObject* Context); // thunk 0x145330ad0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsClientOrStandalone(const UObject* Context); // thunk 0x145330b60
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsDedicatedServer(const UObject* Context); // thunk 0x145330bf0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsListenServer(const UObject* Context); // thunk 0x145330c80
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsNetworkedWorld(const UObject* Context); // thunk 0x145330d10
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsServer(const UObject* Context); // thunk 0x145330da0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsStandalone(const UObject* Context); // thunk 0x145330e30
	UFUNCTION(BlueprintCallable, Category="A2")
	static void LogNetModeRoleAndLocallyControlled(AActor* Actor, const FString& Context); // thunk 0x145330ec0
};
