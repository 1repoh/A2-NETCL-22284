// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "UA2SessionSubsystem.generated.h"

A2_API DECLARE_LOG_CATEGORY_EXTERN(LogA2SessionSubsystem, Log, All); // shared (also used by AA2GameModeBase)

// shipping size 0xD8
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2SessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSessionJoinCompleteDelegateForBlueprint, bool, bWasSuccessful, const FA2SessionSearchResult&, joinedSession);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSessionSearchCompleteDelegateForBlueprint, bool, bWasSuccessful, const TArray<FA2SessionSearchResult>&, searchResults);
	UPROPERTY(BlueprintAssignable)
	FSessionSearchCompleteDelegateForBlueprint A2SessionSearchCompleteForBlueprint; // 0x0038
	UPROPERTY(BlueprintAssignable)
	FSessionJoinCompleteDelegateForBlueprint A2SessionJoinCompleteForBlueprint; // 0x0060

	UFUNCTION(BlueprintCallable, Category="A2")
	void A2JoinSession(const FA2SessionSearchResult& SessionSearchResultToJoin); // thunk 0x1452ff1b0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool DirectConnectToServerByIPAndPort(const FString& ConnectionString); // thunk 0x1452ff440
	UFUNCTION(BlueprintCallable, Category="A2")
	bool DirectConnectToServerByServerName(const FString& ServerName); // thunk 0x1452ff540
	UFUNCTION(BlueprintCallable, Category="A2")
	void FindLanSessions(); // thunk 0x1452ff5f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void FindSessions(); // thunk 0x1452ff610
	UFUNCTION(BlueprintCallable, Category="A2")
	void FindSessionsInCL(int32 CL); // thunk 0x1452ff630
	UFUNCTION(BlueprintPure, Category="A2")
	FName GetJoinedSessionName() const; // thunk 0x1452ff6c0
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetNetworkCompatibleChangelist(); // thunk 0x1452ff6e0
	UFUNCTION(BlueprintPure, Category="A2")
	static int32 GetNetworkCompatibleChangelistPure(); // thunk 0x1452ff710

	UA2SessionSubsystem();
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnA2SessionSearchComplete, bool /*bWasSuccessful*/, const TArray<FA2SessionSearchResult>& /*SearchResults*/);
	FOnA2SessionSearchComplete OnA2SessionSearchComplete; // shipping +0x48 (native; broadcast before the Blueprint delegate)

	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnA2SessionJoinComplete, bool /*bWasSuccessful*/, const FA2SessionSearchResult& /*JoinedSession*/);
	FOnA2SessionJoinComplete OnA2SessionJoinComplete; // shipping +0x80 (native; broadcast before the Blueprint delegate)

	// 0x14541ac10 (name inferred): destroys the joined session (JoinedSession->SessionName) if one is recorded, then clears the
	// JoinedSessionName set flag. Caller: AA2GameModeBase::PostLogin 0x1453f20b0 (authority only).
	void DestroyJoinedSession();

protected:
	// OSS callbacks (bound with CreateUObject)
	void OnFindSessionsComplete(bool bWasSuccessful, TSharedRef<class FOnlineSessionSearch> Search); // 0x145429520
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);        // 0x14542a8f0
	void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);                           // 0x145428b70

	// non-reflected (shipping offsets)
	FDelegateHandle FindSessionsCompleteDelegateHandle;   // +0x30
	FDelegateHandle JoinSessionCompleteDelegateHandle;    // +0x70
	FDelegateHandle DestroySessionCompleteDelegateHandle; // +0x78
	TSharedPtr<FA2SessionSearchResult> PendingJoinSession; // +0x98 (set by A2JoinSession, read by the join/destroy callbacks)
	TArray<FA2SessionSearchResult> SearchResults;       // +0xA8 (96-byte elements in shipping: the reflected struct + a TSharedPtr<FOnlineSessionSearchResult> at +0x50)
	bool bFindingSessions = false;                      // +0xB8
	TOptional<FName> JoinedSessionName;                 // +0xBC (value), +0xC4 (set flag)
	class FNamedOnlineSession* JoinedSession = nullptr; // +0xC8 (GetNamedSession on a successful join)
	TOptional<int32> PendingFindSessionsCL;             // +0xD0 (value), +0xD4 (set flag): FindSessionsInCL while a search is running

};
