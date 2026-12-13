// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "LuauTypes.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UEventComponent.generated.h"

class ADiscEntity;
class UActorReplicationBridge;
class UReplicationSystem;

// shipping size 0x4C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UEventComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UEventComponent(); // ctor 0x14538b440
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEventCompleteWithInt, int32, IntegerArg);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEventCompleteWithDisc, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FServerEventData, const FLuaRef&, Arg);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FServerEvent, int32, IntegerArg);
	UPROPERTY(BlueprintAssignable)
	FServerEvent ServerEvent; // 0x0450
	UPROPERTY(BlueprintAssignable)
	FServerEventData ServerEventData; // 0x0460
	UPROPERTY(BlueprintAssignable)
	FServerEventData On_MulticastEventData; // 0x0470
	UPROPERTY(BlueprintAssignable)
	FEventCompleteWithDisc EventCompleted; // 0x0480
	UPROPERTY(BlueprintAssignable)
	FEventCompleteWithInt EventCompleteWithInt; // 0x0490
	UPROPERTY()
	bool bEventCompleted = false; // 0x04A0
	UPROPERTY()
	TObjectPtr<UReplicationSystem> ReplicationSystem; // 0x04A8
	UPROPERTY()
	TObjectPtr<UActorReplicationBridge> ReplicationBridge; // 0x04B0

	// slot 199, 0x145392290: Super, then the four net event listeners of this prefab
	virtual void LuauSlot199_BindGameData() override;
	virtual void BeginPlay() override; // slot 118, 0x1453956a0
	void SendLuaData(const FLuaRef& Ref, const TCHAR* Suffix);
	void HandleServerData(TArray<uint8> Data);    // 0x1453b0bc0 (server listener)
	void HandleMulticastData(TArray<uint8> Data); // 0x1453b0630
	void HandleServerEvent(int32 IntegerArg);     // 0x1453b0d70 (server listener)
	void HandleMulticast(uint64 Handle);          // 0x1453a9130

	UFUNCTION(BlueprintCallable, Category="A2")
	void EventCompleteWithDiscArgument(ADiscEntity* Disc); // thunk 0x14531e080
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetLocalPosition(); // thunk 0x14531e4f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void TriggerEventWithData(const FLuaRef& Ref); // thunk 0x14531fbf0
	UFUNCTION(BlueprintCallable, Category="A2")
	void TriggerEventWithInt(int32 IntegerArg); // thunk 0x14531fd00
	UFUNCTION(BlueprintCallable, Category="A2")
	void TriggerMulticastEventWithData(const FLuaRef& Ref); // thunk 0x14531fd90
};
