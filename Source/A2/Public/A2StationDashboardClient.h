// @reconstructed
// Native station-dashboard REST client (no UClass). Shipping sources merged into this header:
//   A2\Private\StationDashboard\A2StationDashboardClient.h/.cpp  (LoginWithKey 0x1454b5660, GetUserRoles 0x1454b04e0, response template :99/:125)
//   A2\Private\StationDashboard\DashboardApiRequest.cpp          (FDashboardApiRequest ctor 0x1454a64f0, LogResponse 0x1454b54b0)
//   A2\Private\StationDashboard\StationDashboardConstants.h      (inlined command-line getters, :50)
// NOTE: rip-relative addresses here were resolved with pedis on the exe (IDA output from the damaged DB was 0x10 low).
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "JsonObjectConverter.h"
#include "Logging/LogMacros.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

// shipping category global 0x149c5cec8 (static initializer near 0x140f0b056)
A2_API DECLARE_LOG_CATEGORY_EXTERN(LogA2StationDashboard, Log, All);

// Station id used in the dashboard routes (shipping FString global 0x1495DF980; IDA's damaged DB showed it as 0x1495DF970).
// NOTE: no code in the shipping binary writes it (only reads in 0x1454b04e0 and 0x1454aff10), so it stays empty there.
extern A2_API FString GStationDashboardStationId;

// StationDashboardConstants.h: command-line getters, inlined at every use in shipping.
namespace StationDashboardConstants
{
	inline FString GetDashboardApiUrl()
	{
		FString Url;
		if (!FParse::Value(FCommandLine::Get(), TEXT("DashboardApiUrl="), Url, true))
		{
			Url = TEXT("http://209.126.2.136:78");
		}
		return Url;
	}

	inline FString GetDashboardDeploymentId()
	{
		FString DeploymentId;
		if (!FParse::Value(FCommandLine::Get(), TEXT("DashboardDeploymentId="), DeploymentId, true))
		{
			UE_LOG(LogTemp, Warning, TEXT("DashboardDeploymentId isn't set. Server will not report to Station Dashboard."));
			DeploymentId = TEXT("");
		}
		return DeploymentId;
	}

	inline FString GetDashboardApiKey()
	{
		FString ApiKey;
		if (!FParse::Value(FCommandLine::Get(), TEXT("DashboardApiKey="), ApiKey, true))
		{
			ApiKey = TEXT("");
		}
		return ApiKey;
	}
}

// Raw response callback of a dashboard request (success and failure paths use the same signature).
DECLARE_DELEGATE_OneParam(FOnDashboardApiResponse, FHttpResponsePtr /*Response*/);

// Typed callbacks of the client endpoints.
DECLARE_DELEGATE_OneParam(FOnLoginWithKeyResponse, FLoginServerResponse /*Response*/);
DECLARE_DELEGATE_OneParam(FOnGetUserRolesResponse, TArray<FRoleResponse> /*Roles*/);

// DashboardApiRequest: wraps one IHttpRequest with the dashboard URL and the common headers.
class A2_API FDashboardApiRequest
{
public:
	// 0x1454a64f0
	FDashboardApiRequest(const FString& Path, const FString& Verb, FOnDashboardApiResponse OnSuccess, FOnDashboardApiResponse OnFailure);

	// 0x1454b54b0 (DashboardApiRequest.cpp:70..87)
	static void LogResponse(const FHttpRequestPtr& Request, const FHttpResponsePtr& Response);

	TSharedPtr<IHttpRequest, ESPMode::ThreadSafe> Request; // +0x00
};

// A2StationDashboardClient.h:99/125: shared body of the typed response lambdas (inlined into 0x14549a9a0 / 0x14549ae00).
template <typename TResponseStruct>
bool ParseDashboardResponse(const FHttpResponsePtr& Response, TResponseStruct& OutResponse)
{
	if (!Response.IsValid())
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("Failed to get response"));
		return false;
	}
	if (!FJsonObjectConverter::JsonObjectStringToUStruct(Response->GetContentAsString(), &OutResponse, 0, 0, false))
	{
		UE_LOG(LogA2StationDashboard, Warning, TEXT("Failed to parse response"));
		return false;
	}
	return true;
}

namespace A2StationDashboardClient
{
	// 0x1454b5660: POST /users/log_in_with_key with header x-api-key = Key. Callback receives the parsed FLoginServerResponse
	// (it is bound to both the success and the failure path of the request).
	A2_API void LoginWithKey(const FString& Key, FOnLoginWithKeyResponse Callback);

	// 0x1454b04e0: GET /stations/<GStationDashboardStationId>/users/<UserId>/roles. Callback receives FRolesResponse::roles.
	A2_API void GetUserRoles(const FString& UserId, FOnGetUserRolesResponse Callback);
}
