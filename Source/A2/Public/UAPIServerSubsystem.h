// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "HttpRouteHandle.h"
#include "HttpResultCallback.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UAPIServerSubsystem.generated.h"

class ASpectatorCameraManagerPawn;
class IHttpRouter;
class UA2GameUserSettings;
class USpectatorManagerSettings;
struct FHttpServerRequest;

// shipping size 0xD0
UCLASS(Blueprintable, BlueprintType)
class A2_API UAPIServerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<ASpectatorCameraManagerPawn> SpectatorPawn; // 0x0030
	UPROPERTY()
	TObjectPtr<USpectatorManagerSettings> SpectatorSettings; // 0x00C0
	UPROPERTY()
	TObjectPtr<UA2GameUserSettings> GameUserSettings; // 0x00C8

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x145430040
	virtual void Deinitialize() override; // slot 89, 0x1454210b0

private:
	void StartServer(); // 0x145443aa0

	// Route handlers (the shipping route lambdas forward [this] to these).
	bool HandleStateRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete, bool bAllFrames); // 0x145444990
	bool HandleLocalPlayerStateRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete); // 0x1454257b0
	bool HandlePlayersPresenceRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete); // 0x1454384c0
	bool HandleReplaysListRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete); // 0x145431730
	bool HandleReplaysDownloadRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete); // 0x1454217e0

	bool bInitialized = false; // shipping +0x38
	// shipping +0x40: 0x50-byte member (ctor 0x145454e10, dtor 0x1452f4500), not identified (TODO).
	// shipping +0x90: TArray of 0x50-byte entries holding nested arrays (dtor 0x145308190), not identified (TODO).
	TArray<FHttpRouteHandle> RouteHandles; // shipping +0xA0
	TSharedPtr<IHttpRouter> HttpRouter; // shipping +0xB0
};
