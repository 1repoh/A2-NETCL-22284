// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2PersistenceSubsystem.generated.h"

class FUniqueNetId;

/** Native load results (non-reflected). Success: (user id string, key, JSON). Failure: (code, key); codes 0 = no identity interface,
 *  1 = no MOTHERSHIP online subsystem, 2 = unique player id lookup failed, 3 = invalid net id. */
DECLARE_MULTICAST_DELEGATE_ThreeParams(FA2PersistenceLoadSucceeded, FString /*UserId*/, FString /*KeyName*/, FString /*JsonData*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(FA2PersistenceLoadFailed, uint8 /*Code*/, const FString& /*KeyName*/);

// shipping size 0x70
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2PersistenceSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UFUNCTION(Server, Reliable)
	void LoadData_Server(const FString& NetId, const FString& Token, const FString& KeyName); // thunk 0x1452ef440
	UFUNCTION(Server, Reliable)
	void SaveData_Server(const FString& NetId, const FString& Token, const FString& Name, const FString& JsonData); // thunk 0x1452efec0

	// ---- native API (non-reflected; names from the log records of A2PersistenceSubsystem.cpp) ----
	FA2PersistenceLoadSucceeded OnLoadSucceeded; // shipping +0x30
	FA2PersistenceLoadFailed OnLoadFailed;       // shipping +0x48 (broadcast 0x1410b3100)

	/** shipping 0x145431940 (lines 162-191): resolves LocalUserNum's unique id through the MOTHERSHIP identity interface and loads KeyName. */
	void LoadData(int32 LocalUserNum, const FString& KeyName);
	/** shipping 0x14543d5a0 (lines 200-227): resolves LocalUserNum's unique id and saves JsonData under KeyName. */
	void SaveData(int32 LocalUserNum, const FString& KeyName, const FString& JsonData);

private:
	/** shipping 0x145431bb0 (lines 29 / 43). */
	void LoadDataInternal(const TSharedPtr<const FUniqueNetId>& UserId, const FString& KeyName);
	/** shipping 0x14543d7e0 (lines 52-77). */
	void SaveDataInternal(const TSharedPtr<const FUniqueNetId>& UserId, const FString& KeyName, const FString& JsonData);
};
