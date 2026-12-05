// @reconstructed
// NOTE: Done: Initialize 0x145430040, Deinitialize 0x1454210b0, StartServer 0x145443aa0 (port parse, UI folder seed, 8 routes,
// NOTE:   StartAllListeners), ctor defaults (bInitialized=false). Original file: A2\Source\A2\Private\Online\APIServerSubsystem.cpp.
// NOTE: Left: the route handler bodies (TODO, they return false until reconstructed): /ui lambda 0x145410fe0, /cameras/docs lambda
// NOTE:   0x145411da0, HandleStateRequest 0x145444990 (/state = false, /state/all_frames = true), /state/local_player 0x1454257b0,
// NOTE:   /debug/players/presence 0x1454384c0, /replays/list 0x145431730, /replays/download 0x1454217e0. Non-reflected members
// NOTE:   +0x40 (0x50 bytes) and +0x90 (TArray of 0x50-byte entries) are unidentified.
// NOTE: GetApiPort is an inline from A2\Source\A2\Private\Online\OnlineConstants.h:65/76 in shipping (default port 5420).
// NOTE: The IPlatformFile vtable +0x1E0 call is read as CopyDirectoryTree(Dest, Source, false) from its arguments (TODO confirm slot).
#include "UAPIServerSubsystem.h"
#include "UA2GameUserSettings.h"
#include "USpectatorManagerSettings.h"
#include "Engine/Engine.h"
#include "HAL/PlatformFileManager.h"
#include "GenericPlatform/GenericPlatformFile.h"
#include "HttpPath.h"
#include "HttpRequestHandler.h"
#include "HttpServerModule.h"
#include "HttpServerRequest.h"
#include "IHttpRouter.h"
#include "Misc/CommandLine.h"
#include "Misc/Paths.h"

namespace
{
	// OnlineConstants.h (inlined in shipping)
	int32 GetApiPort()
	{
		FString PortString;
		if (!FParse::Value(FCommandLine::Get(), TEXT("ApiPort="), PortString))
		{
			UE_LOG(LogTemp, Warning, TEXT("ApiPort isn't set, falling back to default. In the future, set it with -ApiPort=\"Port\""));
			return 5420;
		}
		const int32 Port = FCString::Atoi(*PortString);
		if (Port < 1 || Port > 65535)
		{
			UE_LOG(LogTemp, Error, TEXT("ApiPort isn't valid, falling back to default."));
			return 5420;
		}
		return Port;
	}
}

// slot 88, 0x145430040
void UAPIServerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	StartServer();
	SpectatorSettings = GetMutableDefault<USpectatorManagerSettings>();
	GameUserSettings = Cast<UA2GameUserSettings>(GEngine->GetGameUserSettings());
}

// slot 89, 0x1454210b0
void UAPIServerSubsystem::Deinitialize()
{
	FHttpServerModule& HttpServerModule = FHttpServerModule::Get();
	for (const FHttpRouteHandle& RouteHandle : RouteHandles)
	{
		const FHttpRouteHandle Handle = RouteHandle;
		if (Handle.IsValid())
		{
			HttpRouter->UnbindRoute(Handle);
		}
	}
	HttpServerModule.StopAllListeners();
	bInitialized = false;
	UE_LOG(LogTemp, Log, TEXT("API server stopped"));
	Super::Deinitialize();
}

// 0x145443aa0
void UAPIServerSubsystem::StartServer()
{
	FHttpServerModule& HttpServerModule = FHttpServerModule::Get();
	const int32 Port = GetApiPort();

	// Seed the user's custom UI folder (Documents/Another-Axiom/A2/UI) from the packaged example the first time.
	const FString UIPath = FPaths::Combine(FPlatformProcess::UserDir(), TEXT("Another-Axiom"), TEXT("A2"), TEXT("UI"));
	if (!FPaths::DirectoryExists(UIPath))
	{
		const FString ExampleUIPath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("UI"), TEXT("Spectator"), TEXT("ExampleCustomUI"));
		FPlatformFileManager::Get().GetPlatformFile().CopyDirectoryTree(*UIPath, *ExampleUIPath, false);
	}

	HttpRouter = HttpServerModule.GetHttpRouter(Port);
	if (HttpRouter.IsValid())
	{
		const FHttpRouteHandle UIRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/ui")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this, UIPath](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				// TODO(ida 0x145410fe0): serves files from UIPath.
				return false;
			}));
		const FHttpRouteHandle CamerasDocsRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/cameras/docs")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				// TODO(ida 0x145411da0): camera API documentation response.
				return false;
			}));
		const FHttpRouteHandle StateRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/state")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleStateRequest(Request, OnComplete, false);
			}));
		const FHttpRouteHandle AllFramesRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/state/all_frames")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleStateRequest(Request, OnComplete, true);
			}));
		const FHttpRouteHandle LocalPlayerRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/state/local_player")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleLocalPlayerStateRequest(Request, OnComplete);
			}));
		const FHttpRouteHandle PresenceRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/debug/players/presence")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandlePlayersPresenceRequest(Request, OnComplete);
			}));
		const FHttpRouteHandle ReplaysListRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/replays/list")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleReplaysListRequest(Request, OnComplete);
			}));
		const FHttpRouteHandle ReplaysDownloadRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/replays/download")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleReplaysDownloadRequest(Request, OnComplete);
			}));

		RouteHandles = { UIRoute, CamerasDocsRoute, StateRoute, AllFramesRoute, LocalPlayerRoute, PresenceRoute, ReplaysListRoute, ReplaysDownloadRoute };

		HttpServerModule.StartAllListeners();
		bInitialized = true;
		UE_LOG(LogTemp, Log, TEXT("API server started on port = %d"), Port);
	}
	else
	{
		bInitialized = false;
		UE_LOG(LogTemp, Error, TEXT("Failed to start API server on port = %d"), Port);
	}
}

// 0x145444990
bool UAPIServerSubsystem::HandleStateRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete, bool bAllFrames)
{
	// TODO(ida 0x145444990): game-state JSON response (bAllFrames: /state/all_frames).
	return false;
}

// 0x1454257b0
bool UAPIServerSubsystem::HandleLocalPlayerStateRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
{
	// TODO(ida 0x1454257b0)
	return false;
}

// 0x1454384c0
bool UAPIServerSubsystem::HandlePlayersPresenceRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
{
	// TODO(ida 0x1454384c0)
	return false;
}

// 0x145431730
bool UAPIServerSubsystem::HandleReplaysListRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
{
	// TODO(ida 0x145431730)
	return false;
}

// 0x1454217e0
bool UAPIServerSubsystem::HandleReplaysDownloadRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
{
	// TODO(ida 0x1454217e0)
	return false;
}
