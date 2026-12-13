// @reconstructed
// NOTE: done: ctor 0x1452fc010 (role-color table), Initialize 0x1454b13d0, GetPlayerRoleColor 0x1454aff10, GlobalGetMotd 0x1454b08c0,
// NOTE:   timers 0x1454d25a0 (state) / 0x1454b0370 (config poll + lambda 0x14549bdb0 + apply 0x1454cab20 + setter 0x1454c63d0) /
// NOTE:   0x1454d2ed0 (netvars) / 0x1454c93c0 (gamemode started / stopped events) / 0x1454d24d0 (deployment), ReportServerAddress 0x1454d21c0
// NOTE:   (+ PATCH 0x1454d1f00), server events 0x1454bc640 / 0x1454bc700, config POST 0x1454c3f90, client endpoints 0x1454ad000 / 0x1454acbf0
// NOTE:   (local, A2StationDashboardClient.cpp is owned elsewhere), the UGamemodesManager config delegate (+0x418) and the CustomGamemodes
// NOTE:   hand-off (UGamemodesManager 0x1446fafd0).
// NOTE: Initialize bails out unless GetNetMode() == NM_ListenServer (cmp eax, 2 after UWorld::InternalGetNetMode 0x144040990).
// NOTE: rip-relative addresses resolved with pedis (the virtuals/b2.c decomps were 0x10 low).
#include "UA2StationDashboardSubsystem.h"
#include "A2StationDashboardClient.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UGamemodesManager.h"
#include "AVRPlayerController.h"
#include "UA2SessionSubsystem.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerState.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonSerializer.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "Policies/CondensedJsonPrintPolicy.h"

// Shipping layout only: editor targets use case-preserving FNames (larger UObject), which shifts every member.
#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2StationDashboardSubsystem, Deployments) == 0x30, "UA2StationDashboardSubsystem::Deployments: shipping +0x30");
static_assert(STRUCT_OFFSET(UA2StationDashboardSubsystem, bDashboardAuthorized) == 0x40, "UA2StationDashboardSubsystem::bDashboardAuthorized: shipping +0x40");
#endif


namespace
{
	// 0x149c5d0a0: set by Initialize, read by GlobalGetMotd.
	UA2StationDashboardSubsystem* GStationDashboardSubsystem = nullptr;

	// 0x1495df970: the deployment record from the last GET /v1/deployments/<id> (written by the lambda 0x1454aa6b0 through 0x14549a5e0).
	FServerDeploymentResponse GDashboardDeployment;

	// A2-module FName globals 0x149C545F0 ("config") / 0x149C54BF0 ("stationConfig", initializer 0x140efc9c0).
	const FName NAME_DashboardConfig(TEXT("config"));
	const FName NAME_DashboardStationConfig(TEXT("stationConfig"));

	// Record of a ref (PoolSelect != 0 -> linked records +0x198, else pending records +0x1B0), as read inline by 0x1454b08c0 / 0x1454cab20.
	FNetVarRecord* DashboardRecord(const FNetVarRef& Ref)
	{
		return (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index];
	}
	FNetworkedVariable* DashboardNode(const FNetVarRef& Ref)
	{
		return DashboardRecord(Ref)->Node;
	}

	// 0x1454c63d0 (JSON value, key by value, parent ref): String / Number / Boolean values only (EJson 2 / 3 / 4); anything else is ignored.
	// The leaf Key of Parent is set (FindLeaf 0x14463fe20 hit: string setter 0x1446a4120 / UNumberNetVar / UBoolNetVar SetValue) or a new
	// value node is linked under Parent (0x145490b70 / 0x1454909e0 / 0x145490d00).
	void DashboardSetJsonValue(const TSharedPtr<FJsonValue>& Value, FString Key, const FNetVarRef& Parent)
	{
		const FName Name(*Key);
		if (Value->Type == EJson::String)
		{
			TOptional<FNetVarRef> Leaf = Parent.FindLeaf(Name, false);
			if (Leaf.IsSet())
			{
				NetVarSetString(Leaf.GetValue(), Value->AsString());
			}
			else
			{
				FNetworkedString* Node = new FNetworkedString(Name, Value->AsString()); // 0x1446a3450
				NetVarTrackStringAllocation(Node);
				FNetVarRef::AddChild(Parent, FNetVarNodePtr(Node));
			}
		}
		else if (Value->Type == EJson::Number)
		{
			TOptional<FNetVarRef> Leaf = Parent.FindLeaf(Name, false);
			const float Number = (float)Value->AsNumber();
			if (Leaf.IsSet())
			{
				NetVarSetNumber(Leaf.GetValue(), Number);
			}
			else
			{
				FNetworkedNumber* Node = new FNetworkedNumber(Name, Number); // Malloc 0x48, type 3
				NetVarTrackNumberAllocation(Node);
				FNetVarRef::AddChild(Parent, FNetVarNodePtr(Node));
			}
		}
		else if (Value->Type == EJson::Boolean)
		{
			TOptional<FNetVarRef> Leaf = Parent.FindLeaf(Name, false);
			const bool bValue = Value->AsBool();
			if (Leaf.IsSet())
			{
				NetVarSetBool(Leaf.GetValue(), bValue);
			}
			else
			{
				FNetworkedBool* Node = new FNetworkedBool(Name, bValue); // Malloc 0x40, type 2
				NetVarTrackBoolAllocation(Node);
				FNetVarRef::AddChild(Parent, FNetVarNodePtr(Node));
			}
		}
	}

	// Node -> JSON value (shipping: the per-type encoder table 0x14957D5D0 via 0x144662c60 / 0x144667c70, not reconstructed in NetVars).
	// Local inverse of the NetVars JSON decoders (NetVarJsonDecodeNode): object -> object of children, array -> array of children, bool /
	// number / string -> the JSON value, vector / rotation -> [x, y, z] / [pitch, yaw, roll], bytes -> null.
	TSharedPtr<FJsonValue> DashboardEncodeNode(const FNetworkedVariable* Node)
	{
		if (Node == nullptr)
		{
			return MakeShared<FJsonValueNull>();
		}
		if (Node->Type == GNetVarTypeId_Object || Node->Type == GNetVarTypeId_Array)
		{
			const FNetworkedObjectBase* Object = static_cast<const FNetworkedObjectBase*>(Node);
			if (Node->Type == GNetVarTypeId_Array)
			{
				TArray<TSharedPtr<FJsonValue>> Elements;
				for (const FNetVarNodePtr& Child : Object->Children)
				{
					Elements.Add(DashboardEncodeNode(Child.Get()));
				}
				return MakeShared<FJsonValueArray>(Elements);
			}
			TSharedPtr<FJsonObject> Json = MakeShared<FJsonObject>();
			for (const FNetVarNodePtr& Child : Object->Children)
			{
				if (Child.IsValid())
				{
					Json->SetField(Child->NameString, DashboardEncodeNode(Child.Get()));
				}
			}
			return MakeShared<FJsonValueObject>(Json);
		}
		if (Node->Type == GNetVarTypeId_Bool)
		{
			return MakeShared<FJsonValueBoolean>(static_cast<const FNetworkedBool*>(Node)->Value);
		}
		if (Node->Type == GNetVarTypeId_Number)
		{
			return MakeShared<FJsonValueNumber>(static_cast<const FNetworkedNumber*>(Node)->Value);
		}
		if (Node->Type == GNetVarTypeId_String)
		{
			return MakeShared<FJsonValueString>(static_cast<const FNetworkedString*>(Node)->Value);
		}
		if (Node->Type == GNetVarTypeId_Vector3 || Node->Type == GNetVarTypeId_Rotation)
		{
			double Values[3];
			if (Node->Type == GNetVarTypeId_Vector3)
			{
				const FVector& V = static_cast<const FNetworkedVector3*>(Node)->Value;
				Values[0] = V.X; Values[1] = V.Y; Values[2] = V.Z;
			}
			else
			{
				const FRotator& R = static_cast<const FNetworkedRotation*>(Node)->Value;
				Values[0] = R.Pitch; Values[1] = R.Yaw; Values[2] = R.Roll;
			}
			TArray<TSharedPtr<FJsonValue>> Elements;
			for (double Component : Values)
			{
				Elements.Add(MakeShared<FJsonValueNumber>(Component));
			}
			return MakeShared<FJsonValueArray>(Elements);
		}
		return MakeShared<FJsonValueNull>();
	}

	// OnlineConstants.h (inlined command-line getters, lines 53 / 28).
	FString OnlineConstants_GetServerIp()
	{
		FString ServerIp;
		if (!FParse::Value(FCommandLine::Get(), TEXT("ServerIp="), ServerIp, true))
		{
			UE_LOG(LogTemp, Warning, TEXT("ServerIp isn't set, falling back to default. In the future, set it with -ServerIp=\"IP\""));
			ServerIp = TEXT("");
		}
		return ServerIp;
	}
	FString OnlineConstants_GetPublicPort()
	{
		FString PublicPort;
		if (!FParse::Value(FCommandLine::Get(), TEXT("PublicPort="), PublicPort, true))
		{
			UE_LOG(LogTemp, Warning, TEXT("PublicPort isn't set, falling back to default. In the future, set it with -PublicPort=\"Port\""));
			PublicPort = TEXT("7777");
		}
		return PublicPort;
	}
}

// Further A2StationDashboardClient endpoints (shipping A2StationDashboardClient.cpp; kept here because that file is owned elsewhere).
DECLARE_DELEGATE_TwoParams(FOnDashboardConfigResponse, FStationConfig /*Config*/, TSharedPtr<FJsonObject> /*RawConfig*/);
DECLARE_DELEGATE_OneParam(FOnDashboardDeploymentResponse, FServerDeploymentResponse /*Deployment*/);

namespace A2StationDashboardEvents
{
	// 0x1454bc700 (A2StationDashboardClient.cpp:108): POST /deployments/<DashboardDeploymentId>/server_events with body
	// FServerEventRequest {event_type, event_data} (UStructToJsonObjectString); Callback is bound to both the success and the failure path.
	void PostServerEvent(FString EventType, FString EventData, FOnDashboardApiResponse Callback)
	{
		FServerEventRequest Request;
		Request.event_type = EventType;
		Request.event_data = EventData;
		FString Body;
		if (!FJsonObjectConverter::UStructToJsonObjectString(Request, Body, 0, 0, 0, nullptr, true))
		{
			UE_LOG(LogA2StationDashboard, Log, TEXT("Failed to serialize PostServerEvent data"));
			return;
		}
		const FString Path = FString(TEXT("/deployments/")) + StationDashboardConstants::GetDashboardDeploymentId() + FString(TEXT("/server_events"));
		FDashboardApiRequest ApiRequest(Path, FString(TEXT("POST")), Callback, Callback);
		ApiRequest.Request->SetContentAsString(Body);
		ApiRequest.Request->ProcessRequest();
	}

	// 0x1454c3f90: POST /v1/deployments/<DashboardDeploymentId>/config with a JSON object holding one string field per Values pair (condensed
	// writer). Shipping builds a response lambda (vtable 0x148574e98) but hands the request two unbound delegates and destroys the lambda.
	void PostDeploymentConfig(TMap<FString, FString> Values)
	{
		const FString Path = FString(TEXT("/v1/deployments/")) + StationDashboardConstants::GetDashboardDeploymentId() + FString(TEXT("/config"));
		FDashboardApiRequest ApiRequest(Path, FString(TEXT("POST")), FOnDashboardApiResponse(), FOnDashboardApiResponse());
		const TSharedRef<FJsonObject> Object = MakeShared<FJsonObject>();
		for (const TPair<FString, FString>& Pair : Values)
		{
			Object->SetStringField(Pair.Key, Pair.Value); // 0x1431dac60
		}
		FString Body;
		const TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer = TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&Body, 0);
		FJsonSerializer::Serialize(Object, Writer, true);
		ApiRequest.Request->SetContentAsString(Body);
		ApiRequest.Request->ProcessRequest();
	}

	// 0x1454d1f00 (A2StationDashboardSubsystem.cpp:168/175): PATCH /deployments/<DashboardDeploymentId> with FDeploymentRequestIpAndVersion.
	void UpdateDeployment(const FDeploymentRequestIpAndVersion& Data)
	{
		FString Body;
		if (!FJsonObjectConverter::UStructToJsonObjectString(Data, Body, 0, 0, 0, nullptr, true))
		{
			UE_LOG(LogA2StationDashboard, Log, TEXT("Failed to serialize UpdateDeployment data"));
			return;
		}
		UE_LOG(LogA2StationDashboard, Log, TEXT("Updating deployment with data: %s"), *Body);
		const FString Path = FString(TEXT("/deployments/")) + StationDashboardConstants::GetDashboardDeploymentId();
		FDashboardApiRequest ApiRequest(Path, FString(TEXT("PATCH")), FOnDashboardApiResponse(), FOnDashboardApiResponse());
		ApiRequest.Request->SetContentAsString(Body);
		ApiRequest.Request->ProcessRequest();
	}

	// 0x1454ad000: GET /v1/deployments/<DashboardDeploymentId>/config. Response lambda 0x14549ba40 (vtable 0x148574ac0): parses FStationConfig
	// (0x145494b50) and the raw JSON object; on success and if Callback is bound, Callback(Config, RawConfig).
	void GetDeploymentConfig(FOnDashboardConfigResponse Callback)
	{
		const FOnDashboardApiResponse ResponseHandler = FOnDashboardApiResponse::CreateLambda(
			[Callback = MoveTemp(Callback)](FHttpResponsePtr Response)
			{
				if (!Response.IsValid())
				{
					UE_LOG(LogA2StationDashboard, Warning, TEXT("Station Dashboard response was nullptr!"));
					return;
				}
				const FString Content = Response->GetContentAsString();
				FStationConfig Config;
				TSharedPtr<FJsonObject> RawConfig;
				bool bParsed = false;
				if (FJsonObjectConverter::JsonObjectStringToUStruct(Content, &Config, 0, 0, false))
				{
					const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Content);
					bParsed = FJsonSerializer::Deserialize(Reader, RawConfig);
				}
				if (!bParsed)
				{
					UE_LOG(LogA2StationDashboard, Log, TEXT("Failed to parse config"));
					return;
				}
				Callback.ExecuteIfBound(Config, RawConfig);
			});
		const FString Path = FString(TEXT("/v1/deployments/")) + StationDashboardConstants::GetDashboardDeploymentId() + FString(TEXT("/config"));
		FDashboardApiRequest ApiRequest(Path, FString(TEXT("GET")), ResponseHandler, ResponseHandler);
		ApiRequest.Request->ProcessRequest();
	}

	// 0x1454acbf0: GET /v1/deployments/<DashboardDeploymentId>?include_deployment_config=<b>&include_station_config=<b>. Response lambda
	// 0x14549af90 (vtable 0x148574fd0) = ParseDashboardResponse<FServerDeploymentResponse>, then Callback(Response).
	void GetDeployment(bool bIncludeDeploymentConfig, bool bIncludeStationConfig, FOnDashboardDeploymentResponse Callback)
	{
		const FOnDashboardApiResponse ResponseHandler = FOnDashboardApiResponse::CreateLambda(
			[Callback = MoveTemp(Callback)](FHttpResponsePtr Response)
			{
				FServerDeploymentResponse Deployment;
				if (ParseDashboardResponse(Response, Deployment))
				{
					Callback.ExecuteIfBound(Deployment);
				}
			});
		const FString Path = FString(TEXT("/v1/deployments/")) + StationDashboardConstants::GetDashboardDeploymentId()
			+ FString(TEXT("?include_deployment_config=")) + FString(bIncludeDeploymentConfig ? TEXT("true") : TEXT("false"))
			+ FString(TEXT("&include_station_config=")) + FString(bIncludeStationConfig ? TEXT("true") : TEXT("false"));
		FDashboardApiRequest ApiRequest(Path, FString(TEXT("GET")), ResponseHandler, ResponseHandler);
		ApiRequest.Request->ProcessRequest();
	}
}


// 0x1452fc010
UA2StationDashboardSubsystem::UA2StationDashboardSubsystem()
{
	RoleColors = {
		{ FString(TEXT("Admin")), false, FColor(255, 0, 0, 255) },          // 0xFFFF0000
		{ FString(TEXT("Event Manager")), false, FColor(255, 213, 0, 255) }, // 0xFFFFD500
		{ FString(TEXT("Helper")), false, FColor(35, 184, 8, 255) },        // 0xFF23B808
	};
}

// slot 88, 0x1454b13d0
void UA2StationDashboardSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	GStationDashboardSubsystem = this;
	bDashboardAuthorized = false;

	UWorld* World = GetWorld();
	if (!World || World->GetNetMode() != NM_ListenServer)
	{
		return;
	}

	const bool bDashboardConfigured =
		StationDashboardConstants::GetDashboardApiUrl() != TEXT("") &&
		StationDashboardConstants::GetDashboardDeploymentId() != TEXT("") &&
		StationDashboardConstants::GetDashboardApiKey() != TEXT("");
	if (!bDashboardConfigured)
	{
		return;
	}

	if (UGamemodesManager* GamemodesManager = GetWorld()->GetSubsystem<UGamemodesManager>())
	{
		// +0x418 = lambda 0x145490e90 (functor vtable 0x148574c28, copy 0x1454a6030; captures this, unused): {Key: Value} -> config POST.
		GamemodesManager->OnConfigValue.BindLambda([this](FString Key, FString Value)
		{
			TMap<FString, FString> Values;
			Values.Add(MoveTemp(Key), MoveTemp(Value)); // 0x1439030a0
			A2StationDashboardEvents::PostDeploymentConfig(MoveTemp(Values)); // 0x1454c3f90
		});
	}

	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	TimerManager.SetTimer(ReportPlayersStateTimer, this, &UA2StationDashboardSubsystem::ReportPlayersState, 15.0f, true, 1.0f);
	TimerManager.SetTimer(PollTimer, this, &UA2StationDashboardSubsystem::PollStationDashboard, 10.0f, true, 5.0f);
	TimerManager.SetTimer(ReportNetVarsTimer, this, &UA2StationDashboardSubsystem::ReportNetVarsState, 10.0f, false, -1.0f);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle_C93C0, FTimerDelegate::CreateUObject(this, &UA2StationDashboardSubsystem::DashboardTimer_C93C0), 15.0f, false, -1.0f);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle_D24D0, FTimerDelegate::CreateUObject(this, &UA2StationDashboardSubsystem::DashboardTimer_D24D0), 30.0f, true, 0.0f);

	// 0x1454bc640: PostServerEvent("server_launched", "{}", unbound callback)
	A2StationDashboardEvents::PostServerEvent(FString(TEXT("server_launched")), FString(TEXT("{}")), FOnDashboardApiResponse());

	ReportServerAddress();
}

// 0x1454aff10
FColor UA2StationDashboardSubsystem::GetPlayerRoleColor(TArray<FRoleResponse> Roles)
{
	for (const FStationDashboardRoleColor& RoleColor : RoleColors)
	{
		for (const FRoleResponse& Role : Roles)
		{
			if (RoleColor.RoleName == Role.role_name)
			{
				if ((Role.station_id == TEXT("") && RoleColor.bMatchesStationlessRole) || Role.station_id == GStationDashboardStationId)
				{
					UE_LOG(LogA2StationDashboard, Log, TEXT("Found role color for player:  Role: %s, Color: %s"), *Role.role_name, *RoleColor.Color.ToString());
					return RoleColor.Color;
				}
			}
		}
	}
	return FColor::White; // 0xFFFFFFFF
}

// native thunk 0x1452ff990, impl 0x1454b08c0
FString UA2StationDashboardSubsystem::GlobalGetMotd()
{
	if (GStationDashboardSubsystem == nullptr)
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("Can't find StationDashboardSubsystem"));
		return FString(TEXT("NONE"));
	}

	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GStationDashboardSubsystem->GetWorld())->netVarSystem; // +0x58
	if (!NetVarSystem->bIsReady) // +0x41
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("NetVars not ready yet!"));
		return FString(TEXT("NETVARS NOT READY"));
	}

	// root -> "config" -> "stationConfig" (FindChild 0x1446401d0) -> "motd" (FindLeaf 0x14463fe20); the node's string (+0x38) is read
	// without checks in shipping. Deviation: unset refs return "" instead of dereferencing an empty optional.
	TOptional<FNetVarRef> Config = NetVarSystem->GetRootRef().FindChild(NAME_DashboardConfig, false);
	TOptional<FNetVarRef> Station = Config.IsSet() ? Config.GetValue().FindChild(NAME_DashboardStationConfig, false) : TOptional<FNetVarRef>();
	TOptional<FNetVarRef> Motd = Station.IsSet() ? Station.GetValue().FindLeaf(FName(TEXT("motd")), false) : TOptional<FNetVarRef>();
	const FNetworkedVariable* Node = Motd.IsSet() ? DashboardNode(Motd.GetValue()) : nullptr;
	return Node != nullptr ? static_cast<const FNetworkedString*>(Node)->Value : FString();
}

// 0x1454d25a0
void UA2StationDashboardSubsystem::ReportPlayersState()
{
	FString Json(TEXT("{\"players\":["));
	bool bFirst = true;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It) // 0x14609c2a0
	{
		APlayerController* PlayerController = It->Get();
		if (PlayerController == nullptr)
		{
			UE_LOG(LogA2StationDashboard, Error, TEXT("Could not get player controller"));
			continue;
		}
		AVRPlayerController* VRPlayerController = Cast<AVRPlayerController>(PlayerController);
		if (VRPlayerController == nullptr)
		{
			UE_LOG(LogA2StationDashboard, Error, TEXT("Could not get vr player controller"));
			continue;
		}
		// Shipping reads Pawn (+0x2D8) -> PlayerState (+0x2B8) unchecked. Deviation: a controller without pawn/player state reports "".
		APawn* Pawn = VRPlayerController->GetPawn();
		APlayerState* PlayerState = Pawn ? Pawn->GetPlayerState() : nullptr;
		const FString PlayerName = PlayerState ? PlayerState->GetPlayerName() : FString();
		const FString PlayerId = VRPlayerController->StationDashboardPlayerId; // +0xA30
		if (!bFirst)
		{
			Json += TEXT(",");
		}
		Json += FString::Printf(TEXT("{\"playerId\":\"%s\",\"playerName\":\"%s\"}"), *PlayerId, *PlayerName);
		bFirst = false;
	}
	Json += TEXT("]}");
	A2StationDashboardEvents::PostServerEvent(FString(TEXT("state")), Json, FOnDashboardApiResponse());
}

// 0x1454b0370
void UA2StationDashboardSubsystem::PollStationDashboard()
{
	// lambda 0x14549bdb0 (vtable 0x148574c90) captures {this, TWeakObjectPtr(this)}
	TWeakObjectPtr<UA2StationDashboardSubsystem> WeakThis(this);
	A2StationDashboardEvents::GetDeploymentConfig(FOnDashboardConfigResponse::CreateLambda(
		[this, WeakThis](FStationConfig Config, TSharedPtr<FJsonObject> RawConfig)
		{
			StationConfig.is_whitelist = Config.is_whitelist; // +0x70
			StationConfig.is_allowlist = Config.is_allowlist; // +0x71
			StationConfig.is_public = Config.is_public;       // +0x72
			StationConfig.motd = Config.motd;                 // +0x78
			StationConfig.logo = Config.logo;                 // +0x88
			if (RawConfig->Values.Num() != 0 && WeakThis.IsValid())
			{
				WeakThis.Get()->ApplyDashboardConfig(RawConfig); // 0x1454cab20
			}
		}));
}

// 0x1454cab20
void UA2StationDashboardSubsystem::ApplyDashboardConfig(const TSharedPtr<FJsonObject>& Config)
{
	if (GetWorld() == nullptr)
	{
		return;
	}
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem;
	if (NetVarSystem == nullptr)
	{
		return;
	}
	if (!NetVarSystem->bIsReady)
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("NetVars not ready yet!"));
		return;
	}

	TOptional<FNetVarRef> ConfigRef = NetVarSystem->GetRootRef().FindChild(NAME_DashboardConfig, false);
	TOptional<FNetVarRef> StationConfigRef = ConfigRef.IsSet() ? ConfigRef.GetValue().FindChild(NAME_DashboardStationConfig, false) : TOptional<FNetVarRef>();
	if (!StationConfigRef.IsSet())
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("kConfig->kStationConfig is not present"));
		return;
	}
	const FNetVarRef StationRef(StationConfigRef.GetValue());

	TMap<FString, FString> CustomGamemodes;
	const FString CustomGamemodesPrefix(TEXT("CustomGamemodes."));
	for (const TPair<FString, TSharedPtr<FJsonValue>>& Pair : Config->Values)
	{
		const FString Key = Pair.Key;
		const TSharedPtr<FJsonValue> Value = Pair.Value;
		if (Key.StartsWith(CustomGamemodesPrefix, ESearchCase::IgnoreCase))
		{
			FString SlotId = Key;
			SlotId.RemoveFromStart(CustomGamemodesPrefix, ESearchCase::IgnoreCase);
			CustomGamemodes.Add(SlotId, Value->AsString());
			continue;
		}

		TArray<FString> Parts;
		Key.ParseIntoArray(Parts, TEXT("."), true);
		if (Parts.Num() <= 1)
		{
			// plain keys go under config.stationConfig
			DashboardSetJsonValue(Value, Key, StationRef); // 0x1454c63d0
			continue;
		}

		// dotted keys walk the tree from the NetVars root; the last part is the value
		FNetVarRef Current(NetVarSystem->GetRootRef());
		for (int32 Index = 0; Index < Parts.Num(); ++Index)
		{
			if (Index >= Parts.Num() - 1)
			{
				DashboardSetJsonValue(Value, Parts[Index], Current);
				continue;
			}
			TOptional<FNetVarRef> Child = Current.FindChild(FName(*Parts[Index]), false);
			if (!Child.IsSet())
			{
				UE_LOG(LogA2StationDashboard, Error, TEXT("Could not find property : `%s`, When processing Json Key `%s`"), *Parts[Index], *Key);
				break;
			}
			const FNetVarRecord* Record = DashboardRecord(Child.GetValue());
			if (!Record->IsObject())
			{
				UE_LOG(LogA2StationDashboard, Error, TEXT("Tried to treat property as object when its not : `%s`, When processing Json Key `%s`"), *Parts[Index], *Key);
				break;
			}
			Current = FNetVarRef(Child.GetValue());
		}
	}

	if (CustomGamemodes.Num() != 0)
	{
		GetWorld()->GetSubsystem<UGamemodesManager>()->ApplyCustomGamemodes(CustomGamemodes); // 0x1446fafd0 (a copy)
	}

	NetVarSystem->Commit(); // 0x1446716c0
}

// 0x1454d2ed0
void UA2StationDashboardSubsystem::ReportNetVarsState()
{
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem;
	if (NetVarSystem == nullptr || !NetVarSystem->bIsReady)
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("NetVars not ready yet! Can't log them to the dashboard"));
		return;
	}

	// root node -> JSON (0x144662c60 / 0x144667c70, the D5D0 per-type encoders), then the gamemodes store's "loadedGamemodes" is copied in.
	const TSharedPtr<FJsonObject> NetVarsJson = DashboardEncodeNode(DashboardNode(NetVarSystem->GetRootRef()))->AsObject();
	UGamemodesManager* GamemodesManager = GetWorld()->GetSubsystem<UGamemodesManager>();
	const FNetVarRef GamemodesRoot = GamemodesManager->NetVarSystem->MakeStoreRootRef(GamemodesManager->GamemodesInstance->Store); // 0x144667030
	const TSharedPtr<FJsonObject> GamemodesJson = DashboardEncodeNode(DashboardNode(GamemodesRoot))->AsObject();
	NetVarsJson->SetField(TEXT("loadedGamemodes"), GamemodesJson->TryGetField(TEXT("loadedGamemodes")));

	FString Json(TEXT(""));
	const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Json, 0);
	if (!FJsonSerializer::Serialize(NetVarsJson.ToSharedRef(), Writer, true)) // 0x145495110
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("Couldn't serialize netvars Can't log them to the dashboard"));
		return;
	}
	A2StationDashboardEvents::PostServerEvent(FString(TEXT("netvars")), Json, FOnDashboardApiResponse());
}

// 0x1454c93c0
void UA2StationDashboardSubsystem::DashboardTimer_C93C0()
{
	if (GetWorld() == nullptr)
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("Couldn't get world. Cant setup gamemode bindings"));
		return;
	}
	UGamemodesManager* GamemodesManager = GetWorld()->GetSubsystem<UGamemodesManager>();
	if (GamemodesManager == nullptr)
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("Couldn't get GamemodeManager. Cant setup gamemode bindings"));
		return;
	}
	// The delegate argument is the AModuleSlot (UGamemodesManager::AddSlot relays the slot's module-state started / stopped events); both
	// bodies serialize their object with the condensed writer (0x145494000) and post it as a server event with an unbound callback.
	auto SerializeCondensed = [](const TSharedRef<FJsonObject>& Object)
	{
		FString Json;
		const TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer = TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&Json, 0);
		FJsonSerializer::Serialize(Object, Writer, true);
		return Json;
	};
	// +0x3E8, lambda 0x14549be50 (functor vtable 0x1485750a0)
	GamemodesManager->OnGamemodeStarted.AddLambda([SerializeCondensed](AModuleSlot* Slot)
	{
		const TSharedRef<FJsonObject> Object = MakeShared<FJsonObject>();
		Object->SetStringField(TEXT("slot_id"), Slot->SlotID); // +0x390
		A2StationDashboardEvents::PostServerEvent(FString(TEXT("gamemode_started")), SerializeCondensed(Object), FOnDashboardApiResponse());
	});
	// +0x400, lambda 0x14549ca80 (functor vtable 0x148575108): "scores" = the score names (keys) of the slot's module state Scores map
	// (ModuleState +0x300 -> ScoresWatcher +0x240, read through the view: GetValues 0x1446df7d0 / RefreshValues 0x1446d94b0).
	GamemodesManager->OnGamemodeStopped.AddLambda([SerializeCondensed](AModuleSlot* Slot)
	{
		const TSharedRef<FJsonObject> Object = MakeShared<FJsonObject>();
		Object->SetStringField(TEXT("slot_id"), Slot->SlotID);
		const TMap<FName, float> Scores = Slot->ModuleState->ScoresWatcher->View.GetValues();
		TArray<TSharedPtr<FJsonValue>> ScoreNames;
		for (const TPair<FName, float>& Score : Scores)
		{
			ScoreNames.Add(MakeShared<FJsonValueString>(Score.Key.ToString())); // 0x1431ad690 + 0x1431da430
		}
		Object->SetArrayField(TEXT("scores"), ScoreNames); // 0x1431da710
		A2StationDashboardEvents::PostServerEvent(FString(TEXT("gamemode_stopped")), SerializeCondensed(Object), FOnDashboardApiResponse());
	});
}

// 0x1454d24d0
void UA2StationDashboardSubsystem::DashboardTimer_D24D0()
{
	// lambda 0x1454aa6b0 (vtable 0x148574cf8, captures this, unused): GDashboardDeployment (0x1495df970) = Response (0x14549a5e0).
	A2StationDashboardEvents::GetDeployment(false, false, FOnDashboardDeploymentResponse::CreateLambda(
		[this](FServerDeploymentResponse Response)
		{
			GDashboardDeployment = Response;
			// GStationDashboardStationId (0x1495df980) is GDashboardDeployment.station_id (+0x10) in shipping; it is a separate FString in
			// A2StationDashboardClient.cpp here, so the copy keeps it in sync.
			GStationDashboardStationId = GDashboardDeployment.station_id;
		}));
}

// 0x1454d21c0
void UA2StationDashboardSubsystem::ReportServerAddress()
{
	FDeploymentRequestIpAndVersion Request;
	if (FCString::Strcmp(*OnlineConstants_GetServerIp(), TEXT("")) == 0)
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("Won't update server ip in dashboard if no server ip set. Set it with -ServerIp=\"IP\""));
		return;
	}
	const FString Port = OnlineConstants_GetPublicPort();
	Request.ip = OnlineConstants_GetServerIp() + FString(TEXT(":")) + Port;
	Request.version = FString::Printf(TEXT("%d"), UA2SessionSubsystem::GetNetworkCompatibleChangelistPure());
	A2StationDashboardEvents::UpdateDeployment(Request); // 0x1454d1f00
}
