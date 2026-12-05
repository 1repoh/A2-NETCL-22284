// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/PlayerState.h"
#include "AAxPlayerState.generated.h"


// shipping size 0x398
UCLASS(Blueprintable, BlueprintType, Config=Engine, NotPlaceable)
class A2_API AAxPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	UPROPERTY(ReplicatedUsing=NotifyReplicatedTeamIndex)
	int32 TeamIndex = 0; // 0x0380
	UPROPERTY(ReplicatedUsing=NotifyReplicatedTeamSlotIndex)
	int32 TeamSlotIndex = 0; // 0x0384
	UPROPERTY(ReplicatedUsing=NotifyReplicatedPresenceString)
	FString PresenceString; // 0x0388

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// Native (non-reflected) notification fired by all three NotifyReplicated* handlers.
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnAxPlayerStateUpdated, AAxPlayerState*);
	/** global listener list (shipping: static object at 0x1495DF958) */
	static FOnAxPlayerStateUpdated OnAnyPlayerStateUpdated;
	/** per-instance listener list (shipping +0x368) */
	FOnAxPlayerStateUpdated OnPlayerStateUpdated;

	UFUNCTION(BlueprintPure, Category="A2")
	FString GetPresenceString() const; // thunk 0x1452f5e70
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetTeamIndex() const; // thunk 0x1452f5eb0
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetTeamSlotIndex() const; // thunk 0x1452f5ee0
	UFUNCTION()
	void NotifyReplicatedPresenceString(); // thunk 0x1452f5f10
	UFUNCTION()
	void NotifyReplicatedTeamIndex(); // thunk 0x1452f5f10
	UFUNCTION()
	void NotifyReplicatedTeamSlotIndex(); // thunk 0x1452f5f10
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void SetPresenceString(const FString& NewPresenceString); // thunk 0x1452f70a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTeamIndex(int32 NewTeamIndex); // thunk 0x1452f7140
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTeamSlotIndex(int32 NewTeamSlotIndex); // thunk 0x1452f71d0
};
