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
	int32 TeamIndex = -1; // 0x0380 (ctor 0x145495b10 stores qword -1 over TeamIndex/TeamSlotIndex)
	UPROPERTY(ReplicatedUsing=NotifyReplicatedTeamSlotIndex)
	int32 TeamSlotIndex = -1; // 0x0384
	UPROPERTY(ReplicatedUsing=NotifyReplicatedPresenceString)
	FString PresenceString; // 0x0388

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void Reset() override;                                  // slot 214, 0x1454c0d80
	virtual void OnRep_PlayerName() override;                       // slot 228, 0x1454ba1e0
	virtual void OverrideWith(APlayerState* PlayerState) override;  // slot 248, 0x1454badb0
	virtual void CopyProperties(APlayerState* PlayerState) override; // slot 249, 0x1454a5130

	// Native (non-reflected) notification fired by all three NotifyReplicated* handlers.
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnAxPlayerStateUpdated, AAxPlayerState*);
	/** global listener list (shipping: static object at 0x1495DF958) */
	static FOnAxPlayerStateUpdated OnAnyPlayerStateUpdated;
	/** shipping +0x350: native multicast delegate broadcast with GetPlayerName() by OnRep_PlayerName (slot 228, 0x1454ba1e0). */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnAxPlayerNameChanged, const FString&);
	FOnAxPlayerNameChanged OnPlayerNameChanged;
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
