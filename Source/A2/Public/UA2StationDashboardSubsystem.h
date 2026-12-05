// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Engine/EngineTypes.h"
#include "UA2StationDashboardSubsystem.generated.h"

// Element of the role-color table at +0x48 (0x18 bytes). Filled by the ctor 0x1452fc010.
struct FStationDashboardRoleColor
{
	FString RoleName;                  // +0x00, compared with FRoleResponse::role_name
	bool bMatchesStationlessRole = false; // +0x10, also match roles whose station_id is "" (false for all shipping entries)
	FColor Color;                      // +0x14
};

// shipping size 0x128
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2StationDashboardSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UA2StationDashboardSubsystem(); // 0x1452fc010 (default ctor inlined into the InternalConstructor)

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1454b13d0

	// 0x1454aff10: color of the first configured role found in Roles (FColor::White if none). Roles is taken by value.
	FColor GetPlayerRoleColor(TArray<FRoleResponse> Roles);

	UFUNCTION(BlueprintCallable, Category="A2")
	static FString GlobalGetMotd(); // thunk 0x1452ff990

public:
	// Non-reflected (bin0 #2, approved by Theo 2026-12-05). Names come from use: UA2SessionSubsystem::OnFindSessionsComplete 0x145429520
	// reads both directly ("Dashboard not authorized. Will hide all servers." when !bDashboardAuthorized || Deployments.Num() <= 0) and
	// matches each search result against Deployments (ip / deployment_name). Ctor zeroes both; dtor 0x1452fc3f0 frees Deployments.
	// TODO(ida 0x1454b0370 / 0x1454c93c0): the writer (presumably a dashboard login response, FClientLoginResponse::server_deployments) is not reconstructed yet.
	TArray<FClientLoginDeployment> Deployments;     // +0x30
	bool bDashboardAuthorized = false;              // +0x40, cleared by Initialize

private:
	// Timer callbacks set up by Initialize (names reconstructed from behavior).
	void ReportPlayersState();     // 0x1454d25a0, every 15 s (first after 1 s): "state" event {"players":[{"playerId","playerName"}]}
	void PollStationDashboard();   // 0x1454b0370, every 10 s (first after 5 s): client endpoint 0x1454AD000 with a weak-this lambda
	void ReportNetVarsState();     // 0x1454d2ed0, once after 10 s: "netvars" event incl. "loadedGamemodes"
	void DashboardTimer_C93C0();   // 0x1454c93c0, once after 15 s
	void DashboardTimer_D24D0();   // 0x1454d24d0, every 30 s: client endpoint 0x1454ACBF0(0, 0, lambda)
	void ReportServerAddress();    // 0x1454d21c0, called at the end of Initialize (ServerIp= / PublicPort=, default "7777")

	TArray<FStationDashboardRoleColor> RoleColors;  // +0x48
	// +0x58..+0x97 and +0xC0..+0x120: further members (dtor 0x1452fdc90 frees +0x78, +0x88, +0xC0; +0xD0 struct ctor 0x145454e10 / dtor 0x1452f4500;
	// +0x120 bool). TODO(ida 0x1452fdc90): types unknown, not declared yet.
	FTimerHandle ReportPlayersStateTimer;  // +0x98
	FTimerHandle PollTimer;                // +0xA0
	FTimerHandle ReportNetVarsTimer;       // +0xA8
	FTimerHandle TimerHandle_C93C0;        // +0xB0
	FTimerHandle TimerHandle_D24D0;        // +0xB8
};
