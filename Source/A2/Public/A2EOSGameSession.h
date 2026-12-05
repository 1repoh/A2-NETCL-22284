// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/GameSession.h"
#include "A2EOSGameSession.generated.h"


// shipping size 0x300
UCLASS(Blueprintable, BlueprintType, Config=Engine, NotPlaceable)
class A2_API A2EOSGameSession : public AGameSession
{
	GENERATED_BODY()

public:
	UPROPERTY(Config)
	int32 MaxNumberOfPlayersInSession = 0; // 0x02C0

	A2EOSGameSession();

	virtual void BeginPlay() override;                                        // slot 114, 0x145393730
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;  // slot 115, 0x144d25600 (Super only)
	virtual bool ProcessAutoLogin() override;                                 // slot 228, 0x140b9c1f0
	virtual void RegisterPlayer(APlayerController* NewPlayer, const FUniqueNetIdRepl& UniqueId, bool bWasFromInvite) override; // slot 231, 0x1453b45e0 (Super only)
	virtual void PostLogin(APlayerController* NewPlayer) override;            // slot 233, 0x141222790 (empty)
	virtual void NotifyLogout(FName InSessionName, const FUniqueNetIdRepl& UniqueId) override;   // slot 235, 0x1453a9240 (Super only)
	virtual void UnregisterPlayer(FName InSessionName, const FUniqueNetIdRepl& UniqueId) override; // slot 238, 0x1453ca920 (Super only)
};
