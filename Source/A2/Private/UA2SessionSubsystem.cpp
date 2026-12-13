// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: done: ctor (InternalConstructor 0x1452fbea0), Initialize (0x14542ee50: 4 console commands), DirectConnectToServerByIPAndPort
// NOTE: (0x1454212c0), DirectConnectToServerByServerName (0x1454214c0), GetJoinedSessionName, GetNetworkCompatibleChangelist(Pure) (= FNetworkVersion,
// NOTE: sub_14110bc80), the a2.ConnectToSessionById handler (0x145411580).
// NOTE: bin0 #2 (2026-12-05): OSS flow done with the stock 5.4 API: A2JoinSession 0x145412c30, FindSessions 0x145423c60, FindSessionsInCL 0x145423fd0,
// NOTE: FindLanSessions 0x145423930, OnFindSessionsComplete 0x145429520, OnJoinSessionComplete 0x14542a8f0, OnDestroySessionComplete 0x145428b70.
// NOTE: All strings/log records verified with pedis (A2SessionSubsystem.cpp lines 87..471). IOnlineSession vtable offsets match stock 5.4
// NOTE: (GetNamedSession +32, DestroySession +232, FindSessions(int) +384, JoinSession(int) +528, GetResolvedConnectString(result) +944).
// NOTE: Shipping bug kept: OnDestroySessionComplete clears the EndSession delegate list (vtable +208) with the destroy handle.
// NOTE: uses FA2SessionSearchResult::OnlineResult (+0x50) and UA2StationDashboardSubsystem::Deployments (+0x30) / bDashboardAuthorized (+0x40).
// NOTE: Log category LogA2SessionSubsystem (Online/A2SessionSubsystem.cpp). Console handler for a2.ConnectToSessionByServerName = 0x145412170 (done);
// NOTE: a2.LeaveSession's handler is an empty lambda in shipping.
#include "UA2SessionSubsystem.h"
#include "UA2TransitionSubsystem.h"
#include "UA2StationDashboardSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "HAL/IConsoleManager.h"
#include "Misc/NetworkVersion.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "OnlineSessionSettings.h"
#include "Interfaces/OnlineSessionInterface.h"

DEFINE_LOG_CATEGORY(LogA2SessionSubsystem);

UA2SessionSubsystem::UA2SessionSubsystem()
{
}

void UA2SessionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("a2.ConnectByIPAndPort"),
		TEXT("Connect to a server by IP and port, i.e. 127.0.0.1:7777"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
		{
			if (Args.Num() > 0)
			{
				DirectConnectToServerByIPAndPort(Args[0]);
			}
		}),
		ECVF_Default);

	IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("a2.ConnectToSessionById"),
		TEXT("Connect to a session by id. To use this you must be authenticated with EOS and provide your session id"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
		{
			if (Args.Num() > 0)
			{
				for (const FA2SessionSearchResult& Result : SearchResults)
				{
					if (Result.SessionId == Args[0])
					{
						A2JoinSession(Result);
					}
				}
			}
		}),
		ECVF_Default);

	IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("a2.ConnectToSessionByServerName"),
		TEXT("Connect to a session by Server Name."),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
		{
			// 0x145412170: same loop as ConnectToSessionById, matched on Name (no break in shipping)
			if (Args.Num() > 0)
			{
				for (const FA2SessionSearchResult& Result : SearchResults)
				{
					if (Result.Name == Args[0])
					{
						A2JoinSession(Result);
					}
				}
			}
		}),
		ECVF_Default);

	IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("a2.LeaveSession"),
		TEXT("Leave the current session"),
		FConsoleCommandDelegate::CreateLambda([]()
		{
		}),
		ECVF_Default);
}

// native thunk 0x1452ff1b0, impl 0x145412c30
void UA2SessionSubsystem::A2JoinSession(const FA2SessionSearchResult& SessionSearchResultToJoin)
{
	IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(GetWorld(), FName("EOS"));
	if (!OnlineSubsystem)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem to create session--is there something off with initialization?"));
		return;
	}

	IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
	if (!Sessions.IsValid())
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem session interface--is there something off with initialization?"));
		return;
	}

	const FString SessionNameString = FString::Printf(TEXT("%s::%s"), *SessionSearchResultToJoin.ConnectString, *SessionSearchResultToJoin.Name);
	const FName SessionName(SessionNameString.Len(), *SessionNameString);

	if (JoinedSession && SessionName == JoinedSession->SessionName)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Attempting to rejoin the session we are already a part of, Bailing out"));
		return;
	}

	PendingJoinSession = MakeShared<FA2SessionSearchResult>(SessionSearchResultToJoin);

	if (Sessions->GetNamedSession(SessionName))
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Destroying session. before rejoining"));
		DestroySessionCompleteDelegateHandle = Sessions->AddOnDestroySessionCompleteDelegate_Handle(
			FOnDestroySessionCompleteDelegate::CreateUObject(this, &UA2SessionSubsystem::OnDestroySessionComplete));
		Sessions->DestroySession(SessionName);
		return;
	}

	GEngine->GetEngineSubsystem<UA2TransitionSubsystem>()->EnterLoadingScreen();
	JoinSessionCompleteDelegateHandle = Sessions->AddOnJoinSessionCompleteDelegate_Handle(
		FOnJoinSessionCompleteDelegate::CreateUObject(this, &UA2SessionSubsystem::OnJoinSessionComplete));
	UE_LOG(LogA2SessionSubsystem, Log, TEXT("Joining session."));

	if (const FOnlineSessionSearchResult* OnlineResult = SessionSearchResultToJoin.OnlineResult.Get())
	{
		if (!Sessions->JoinSession(0, SessionName, *OnlineResult))
		{
			UE_LOG(LogA2SessionSubsystem, Warning, TEXT("Join session failed"));
		}
	}
	else
	{
		UE_LOG(LogA2SessionSubsystem, Warning, TEXT("Join session invalid"));
	}
}

// native thunk 0x1452ff440
bool UA2SessionSubsystem::DirectConnectToServerByIPAndPort(const FString& ConnectionString)
{
	GEngine->GetEngineSubsystem<UA2TransitionSubsystem>()->EnterLoadingScreen();

	FA2SessionSearchResult Result;
	Result.ConnectString = ConnectionString;
	Result.Name = FString("Direct Connection"); // ANSI literal 0x148562ea0 via FString(const ANSICHAR*) 0x140fbd9e0, move-assigned
	OnA2SessionJoinComplete.Broadcast(true, Result);
	A2SessionJoinCompleteForBlueprint.Broadcast(true, Result);
	return true;
}

// native thunk 0x1452ff540
bool UA2SessionSubsystem::DirectConnectToServerByServerName(const FString& ServerName)
{
	for (const FA2SessionSearchResult& Result : SearchResults)
	{
		if (Result.Name == ServerName)
		{
			A2JoinSession(Result);
			return true;
		}
	}
	return false;
}

// native thunk 0x1452ff5f0, impl 0x145423930
void UA2SessionSubsystem::FindLanSessions()
{
	if (bFindingSessions)
	{
		return;
	}
	bFindingSessions = true;

	IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(GetWorld(), FName("EOS"));
	if (!OnlineSubsystem)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem to create session--is there something off with initialization?"));
		return;
	}

	IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
	if (!Sessions.IsValid())
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem session interface--is there something off with initialization?"));
		return;
	}

	TSharedRef<FOnlineSessionSearch> Search = MakeShared<FOnlineSessionSearch>();
	FindSessionsCompleteDelegateHandle = Sessions->AddOnFindSessionsCompleteDelegate_Handle(
		FOnFindSessionsCompleteDelegate::CreateUObject(this, &UA2SessionSubsystem::OnFindSessionsComplete, Search));
	Search->bIsLanQuery = true;
	if (!Sessions->FindSessions(0, Search))
	{
		UE_LOG(LogA2SessionSubsystem, Warning, TEXT("Find session failed"));
	}
}

// native thunk 0x1452ff610, impl 0x145423c60
void UA2SessionSubsystem::FindSessions()
{
	if (bFindingSessions)
	{
		return;
	}
	bFindingSessions = true;

	IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(GetWorld(), FName("EOS"));
	if (!OnlineSubsystem)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem to create session--is there something off with initialization?"));
		return;
	}

	IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
	if (!Sessions.IsValid())
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem session interface--is there something off with initialization?"));
		return;
	}

	TSharedRef<FOnlineSessionSearch> Search = MakeShared<FOnlineSessionSearch>();
	Search->QuerySettings.SearchParams.Empty();
	Search->MaxSearchResults = 10;
	FindSessionsCompleteDelegateHandle = Sessions->AddOnFindSessionsCompleteDelegate_Handle(
		FOnFindSessionsCompleteDelegate::CreateUObject(this, &UA2SessionSubsystem::OnFindSessionsComplete, Search));
	if (!Sessions->FindSessions(0, Search))
	{
		UE_LOG(LogA2SessionSubsystem, Warning, TEXT("Find session failed"));
	}
}

// native thunk 0x1452ff630, impl 0x145423fd0
void UA2SessionSubsystem::FindSessionsInCL(int32 CL)
{
	if (bFindingSessions)
	{
		// re-issued by OnFindSessionsComplete once the running search finishes
		PendingFindSessionsCL = CL;
		return;
	}
	bFindingSessions = true;

	IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(GetWorld(), FName("EOS"));
	if (!OnlineSubsystem)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem to create session--is there something off with initialization?"));
		return;
	}

	IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
	if (!Sessions.IsValid())
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem session interface--is there something off with initialization?"));
		return;
	}

	TSharedRef<FOnlineSessionSearch> Search = MakeShared<FOnlineSessionSearch>();
	Search->QuerySettings.SearchParams.Empty();
	Search->MaxSearchResults = 10;
	Search->QuerySettings.Set(FName("bucket"), FString("A2_") + FString::FromInt(CL), EOnlineComparisonOp::Equals);
	FindSessionsCompleteDelegateHandle = Sessions->AddOnFindSessionsCompleteDelegate_Handle(
		FOnFindSessionsCompleteDelegate::CreateUObject(this, &UA2SessionSubsystem::OnFindSessionsComplete, Search));
	if (!Sessions->FindSessions(0, Search))
	{
		UE_LOG(LogA2SessionSubsystem, Warning, TEXT("Find session failed"));
	}
}

// native thunk 0x1452ff6c0
FName UA2SessionSubsystem::GetJoinedSessionName() const
{
	// shipping reads the raw value at +0xBC without testing the set flag (zeroed storage = NAME_None)
	return JoinedSessionName.Get(NAME_None);
}

// native thunk 0x1452ff6e0
int32 UA2SessionSubsystem::GetNetworkCompatibleChangelist()
{
	return FNetworkVersion::GetNetworkCompatibleChangelist();
}

// native thunk 0x1452ff710
int32 UA2SessionSubsystem::GetNetworkCompatibleChangelistPure()
{
	return FNetworkVersion::GetNetworkCompatibleChangelist();
}

// 0x145429520 (bound by FindSessions / FindSessionsInCL / FindLanSessions with the search as payload)
void UA2SessionSubsystem::OnFindSessionsComplete(bool bWasSuccessful, TSharedRef<FOnlineSessionSearch> Search)
{
	bFindingSessions = false;

	IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(GetWorld(), FName("EOS"));
	if (!OnlineSubsystem)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem to create session--is there something off with initialization?"));
		return;
	}

	IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
	if (!Sessions.IsValid())
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem session interface--is there something off with initialization?"));
		return;
	}

	UA2StationDashboardSubsystem* StationDashboard = GetGameInstance()->GetSubsystem<UA2StationDashboardSubsystem>();
	if (!StationDashboard)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get station dashboard subsystem"));
		return;
	}

	const bool bDashboardAuthorized = StationDashboard->bDashboardAuthorized; // +0x40
	const TArray<FClientLoginDeployment>& DashboardDeployments = StationDashboard->Deployments; // +0x30

	if (bWasSuccessful)
	{
		SearchResults.Empty(Search->MaxSearchResults);
		for (FOnlineSessionSearchResult SearchResult : Search->SearchResults)
		{
			FString ConnectInfo;
			if (!Sessions->GetResolvedConnectString(SearchResult, NAME_GamePort, ConnectInfo))
			{
				continue;
			}

			const FOnlineSessionSettings& SessionSettings = SearchResult.Session.SessionSettings;
			FA2SessionSearchResult Result;
			Result.ConnectString = ConnectInfo;
			Result.SessionId = SearchResult.GetSessionIdStr();
			Result.AvailableSlots = SearchResult.Session.NumOpenPublicConnections;
			Result.TotalSlots = SessionSettings.NumPublicConnections;
			Result.BuildId = SessionSettings.BuildUniqueId;

			if (SessionSettings.Settings.Contains(FName("ServerName")))
			{
				Result.Name = SessionSettings.Settings[FName("ServerName")].Data.ToString();
			}

			if (SessionSettings.Settings.Contains(FName("PublicPort")))
			{
				FString Address;
				FString Port;
				ConnectInfo.Split(FString(":"), &Address, &Port, ESearchCase::IgnoreCase, ESearchDir::FromStart);
				Result.ConnectString = FString::Printf(TEXT("%s:%s"), *Address, *SessionSettings.Settings[FName("PublicPort")].Data.ToString());
			}

			Result.OnlineResult = MakeShared<FOnlineSessionSearchResult>(SearchResult);

			UE_LOG(LogA2SessionSubsystem, Log, TEXT("Found sessions:"));

			if (!bDashboardAuthorized || DashboardDeployments.Num() <= 0)
			{
				UE_LOG(LogA2SessionSubsystem, Log, TEXT("Dashboard not authorized. Will hide all servers."));
				continue;
			}

			bool bFoundDeployment = false;
			for (FClientLoginDeployment Deployment : DashboardDeployments)
			{
				if (Deployment.ip == Result.ConnectString && Deployment.deployment_name == Result.Name)
				{
					if (Deployment.is_joinable)
					{
						bFoundDeployment = true;
						Result.FleetName = Deployment.station_name;
						if (Deployment.station_id == "8a976a05-ca53-4946-962a-e1def410ec54")
						{
							Result.FleetCategory = EA2SessionFleetCategory::Core;
						}
						else if (Deployment.station_id == "e696ee24-e6fb-45ce-a6bf-e225d15ca9b9")
						{
							Result.FleetCategory = EA2SessionFleetCategory::Calibration;
						}
						else
						{
							Result.FleetCategory = EA2SessionFleetCategory::Special;
						}
						SearchResults.Add(Result);
						UE_LOG(LogA2SessionSubsystem, Log, TEXT("Session found: Session ID %s, Server Name %s, IP: %s, Allowlist: %hhd, Public: %hhd"),
							*Result.SessionId, *Deployment.deployment_name, *Deployment.ip, Deployment.is_whitelist, Deployment.is_public);
					}
					break;
				}
			}

			if (!bFoundDeployment)
			{
				UE_LOG(LogA2SessionSubsystem, Log, TEXT("No matching deployment found for session %s"), *Result.Name);
			}
		}

		// 0x14540a220: merge sort = StableSort, ascending ConnectString (case-insensitive FString <)
		SearchResults.StableSort([](const FA2SessionSearchResult& A, const FA2SessionSearchResult& B)
		{
			return A.ConnectString < B.ConnectString;
		});
		OnA2SessionSearchComplete.Broadcast(true, SearchResults);
		A2SessionSearchCompleteForBlueprint.Broadcast(true, SearchResults);
	}
	else
	{
		OnA2SessionSearchComplete.Broadcast(false, TArray<FA2SessionSearchResult>());
		A2SessionSearchCompleteForBlueprint.Broadcast(false, TArray<FA2SessionSearchResult>());
		UE_LOG(LogA2SessionSubsystem, Warning, TEXT("Find Sessions failed."));
	}

	Sessions->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteDelegateHandle);
	FindSessionsCompleteDelegateHandle.Reset();

	if (PendingFindSessionsCL.IsSet())
	{
		FindSessionsInCL(PendingFindSessionsCL.GetValue());
		PendingFindSessionsCL.Reset();
	}
}

// 0x14542a8f0 (bound by A2JoinSession / OnDestroySessionComplete)
void UA2SessionSubsystem::OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(GetWorld(), FName("EOS"));
	if (!OnlineSubsystem)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem to create session--is there something off with initialization?"));
		return;
	}

	IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
	if (!Sessions.IsValid())
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem session interface--is there something off with initialization?"));
		return;
	}

	bool bSuccess = false;
	if (Result == EOnJoinSessionCompleteResult::Success)
	{
		JoinedSessionName = SessionName;
		bSuccess = true;
		JoinedSession = Sessions->GetNamedSession(SessionName);
	}

	GEngine->GetEngineSubsystem<UA2TransitionSubsystem>()->EnterLoadingScreen();
	OnA2SessionJoinComplete.Broadcast(bSuccess, *PendingJoinSession);
	A2SessionJoinCompleteForBlueprint.Broadcast(bSuccess, *PendingJoinSession);

	Sessions->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionCompleteDelegateHandle);
	JoinSessionCompleteDelegateHandle.Reset();
}

// 0x145428b70 (bound by A2JoinSession when a session with the same name still exists)
void UA2SessionSubsystem::OnDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{
	IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(GetWorld(), FName("EOS"));
	if (!OnlineSubsystem)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem to create session--is there something off with initialization?"));
		return;
	}

	IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
	if (!Sessions.IsValid())
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem session interface--is there something off with initialization?"));
		return;
	}

	// Shipping calls vtable +208 = ClearOnEndSessionCompleteDelegate_Handle here (not the DestroySession one at +248): original bug, kept.
	Sessions->ClearOnEndSessionCompleteDelegate_Handle(DestroySessionCompleteDelegateHandle);

	JoinSessionCompleteDelegateHandle = Sessions->AddOnJoinSessionCompleteDelegate_Handle(
		FOnJoinSessionCompleteDelegate::CreateUObject(this, &UA2SessionSubsystem::OnJoinSessionComplete));
	UE_LOG(LogA2SessionSubsystem, Log, TEXT("Joining session."));

	// Shipping dereferences PendingJoinSession's online result unchecked.
	if (!Sessions->JoinSession(0, SessionName, *PendingJoinSession->OnlineResult))
	{
		UE_LOG(LogA2SessionSubsystem, Warning, TEXT("Join session failed"));
	}
}

// 0x14541ac10 (log records A2SessionSubsystem.cpp:551/559). Called from AA2GameModeBase::PostLogin on the authority.
void UA2SessionSubsystem::DestroyJoinedSession()
{
	IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(GetWorld(), FName("EOS"));
	if (!OnlineSubsystem)
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem to create session--is there something off with initialization?"));
		return;
	}

	IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
	if (!Sessions.IsValid())
	{
		UE_LOG(LogA2SessionSubsystem, Log, TEXT("Could not get EOS subsystem session interface--is there something off with initialization?"));
		return;
	}

	// +0xC4 = JoinedSessionName's set flag, +0xC8 = JoinedSession. vtable +232 = DestroySession with a default (unbound) delegate.
	// Shipping only clears the set flag; JoinedSession keeps its pointer.
	if (JoinedSessionName.IsSet() && JoinedSession)
	{
		Sessions->DestroySession(JoinedSession->SessionName);
		JoinedSessionName.Reset();
	}
}
