// @reconstructed
// NOTE: done: ctor 0x1452fc010 (role-color table), Initialize 0x1454b13d0, GetPlayerRoleColor 0x1454aff10.
// NOTE: left: timer callbacks 0x1454d25a0 / 0x1454b0370 / 0x1454d2ed0 / 0x1454c93c0 / 0x1454d24d0, ReportServerAddress 0x1454d21c0,
// NOTE:   the "server_launched" server event 0x1454bc640, the UGamemodesManager delegate binding (+0x418, lambda 0x145490e90),
// NOTE:   GlobalGetMotd 0x1454b08c0 (reads the "motd" net var), unknown members (see header).
// NOTE: Initialize bails out unless GetNetMode() == NM_ListenServer (cmp eax, 2 after UWorld::InternalGetNetMode 0x144040990).
// NOTE: rip-relative addresses resolved with pedis (the virtuals/b2.c decomps were 0x10 low).
#include "UA2StationDashboardSubsystem.h"
#include "A2StationDashboardClient.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UGamemodesManager.h"

// Shipping layout only: editor targets use case-preserving FNames (larger UObject), which shifts every member.
#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2StationDashboardSubsystem, Deployments) == 0x30, "UA2StationDashboardSubsystem::Deployments: shipping +0x30");
static_assert(STRUCT_OFFSET(UA2StationDashboardSubsystem, bDashboardAuthorized) == 0x40, "UA2StationDashboardSubsystem::bDashboardAuthorized: shipping +0x40");
#endif

namespace
{
	// 0x149c5d0a0: set by Initialize, read by GlobalGetMotd.
	UA2StationDashboardSubsystem* GStationDashboardSubsystem = nullptr;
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
		// TODO(ida 0x1454a6030 / 0x145490e90): binds UGamemodesManager's native single-cast delegate at +0x418 to a lambda capturing
		// this, signature (FString, FString), body 0x145490e90. The delegate isn't declared in UGamemodesManager.h yet.
		(void)GamemodesManager;
	}

	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	TimerManager.SetTimer(ReportPlayersStateTimer, this, &UA2StationDashboardSubsystem::ReportPlayersState, 15.0f, true, 1.0f);
	TimerManager.SetTimer(PollTimer, this, &UA2StationDashboardSubsystem::PollStationDashboard, 10.0f, true, 5.0f);
	TimerManager.SetTimer(ReportNetVarsTimer, this, &UA2StationDashboardSubsystem::ReportNetVarsState, 10.0f, false, -1.0f);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle_C93C0, FTimerDelegate::CreateUObject(this, &UA2StationDashboardSubsystem::DashboardTimer_C93C0), 15.0f, false, -1.0f);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle_D24D0, FTimerDelegate::CreateUObject(this, &UA2StationDashboardSubsystem::DashboardTimer_D24D0), 30.0f, true, 0.0f);

	// TODO(ida 0x1454bc640 -> 0x1454bc700): dashboard client server event: (EventName = TEXT("server_launched"), Payload = TEXT("{}"), unbound delegate).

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
	// TODO(ida 0x1454b08c0): if GStationDashboardSubsystem is set and a NetVars flag (+0x41 of the object at +0x58 of the world's
	// net-var system) is on, returns the string value of the "motd" net var. Not reconstructed yet.
	return FString();
}

// 0x1454d25a0
void UA2StationDashboardSubsystem::ReportPlayersState()
{
	// TODO(ida 0x1454d25a0): builds {"players":[{"playerId":"%s","playerName":"%s"},...]} and sends it as the "state" server event (0x1454bc700).
}

// 0x1454b0370
void UA2StationDashboardSubsystem::PollStationDashboard()
{
	// TODO(ida 0x1454b0370): calls dashboard client endpoint 0x1454AD000 with a delegate bound to a weak-this lambda (vtable 0x148574c90).
}

// 0x1454d2ed0
void UA2StationDashboardSubsystem::ReportNetVarsState()
{
	// TODO(ida 0x1454d2ed0): sends the "netvars" server event incl. "loadedGamemodes" (0x1454bc700).
}

// 0x1454c93c0
void UA2StationDashboardSubsystem::DashboardTimer_C93C0()
{
	// TODO(ida 0x1454c93c0): logs (records 0x14856f8c0 / 0x14856f948) and issues two dashboard requests (lambda vtables 0x1485750a0 / 0x148575108).
}

// 0x1454d24d0
void UA2StationDashboardSubsystem::DashboardTimer_D24D0()
{
	// TODO(ida 0x1454d24d0): calls dashboard client endpoint 0x1454ACBF0(0, 0, <lambda capturing this, vtable 0x148574cf8>).
}

// 0x1454d21c0
void UA2StationDashboardSubsystem::ReportServerAddress()
{
	// TODO(ida 0x1454d21c0): reads ServerIp= / PublicPort= from the command line (default port "7777", LogTemp warnings 0x14856f3b0 /
	// 0x148556808), builds "<ip>:<port>" and reports it through 0x1454d1f00 (log record 0x14856f600).
}
