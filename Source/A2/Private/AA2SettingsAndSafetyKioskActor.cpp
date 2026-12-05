// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: done: ctor 0x1453d4950, BeginPlay 0x1453dce30, EndPlay 0x1453e80e0, SetPlayerSortingType (impl 0x1453f5770),
// NOTE:   OnPlayerStartedInteracting override (slot 228, 0x1453f7cf0 = parent body inlined + player-list refresh).
// NOTE: left (IDA was unavailable): RefreshPlayerEntries 0x145404cb0 (probably builds FA2SettingsAndSafetyPlayerEntry list ->
// NOTE:   UpdatePlayerEntries); 0x1453eec90(this) called from BeginPlay; the two native multicast delegates at globals
// NOTE:   0x149545940 / 0x149545958 that BeginPlay binds with AddUObject(this, 0x1453efd00) and EndPlay removes.
// NOTE: findings: 0x149a00638 = UCollisionProfile::CustomCollisionProfileName ("Custom"), 0x149a00640 = NoCollision,
// NOTE:   0x149a00658 = BlockAllDynamic, 0x149a00660 = Pawn (from their static initialisers).
#include "AA2SettingsAndSafetyKioskActor.h"
#include "AVRPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/CollisionProfile.h"

// ctor 0x1453d4950
AA2SettingsAndSafetyKioskActor::AA2SettingsAndSafetyKioskActor()
{
	KeyboardWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("KeyboardWidget"));
	KeyboardWidgetComponent->SetupAttachment(RootComponent);
	KeyboardWidgetComponent->SetTickMode(ETickMode::Disabled);
	KeyboardWidgetComponent->SetManuallyRedraw(true);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->SetGenerateOverlapEvents(false);
	StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::CustomCollisionProfileName, true);

	NameToPlayerSortTypes = {
		{ FName(TEXT("Alphabetic")), EA2SettingsAndSafetyPlayerSortType::Alphabetic },
		{ FName(TEXT("Proximity")), EA2SettingsAndSafetyPlayerSortType::Proximity },
	};
}

// slot 114, 0x1453dce30
void AA2SettingsAndSafetyKioskActor::BeginPlay()
{
	Super::BeginPlay();

	KeyboardWidgetComponent->SetVisibility(false, true);

	// TODO(ida 0x143900890): SettingsDelegateHandleA = <native multicast delegate global 0x149545940>.AddUObject(this, <handler 0x1453efd00>);
	// TODO(ida 0x143900890): SettingsDelegateHandleB = <native multicast delegate global 0x149545958>.AddUObject(this, <handler 0x1453efd00>);
	// TODO(ida 0x1453eec90): unidentified call on this (refresh of kiosk contents).

	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		LocalPawn->OnSettingsAndSafetyUpdated.AddDynamic(this, &AA2SettingsAndSafetyKioskActor::OnSettingsAndSafetyUpdated);
	}
}

// slot 115, 0x1453e80e0
void AA2SettingsAndSafetyKioskActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	// TODO(ida 0x140fed760): if (SettingsDelegateHandleA.IsValid()) <global 0x149545940>.Remove(SettingsDelegateHandleA);
	// TODO(ida 0x140fed760): if (SettingsDelegateHandleB.IsValid()) <global 0x149545958>.Remove(SettingsDelegateHandleB);

	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		LocalPawn->OnSettingsAndSafetyUpdated.RemoveDynamic(this, &AA2SettingsAndSafetyKioskActor::OnSettingsAndSafetyUpdated);
	}
}

// slot 228, 0x1453f7cf0
void AA2SettingsAndSafetyKioskActor::OnPlayerStartedInteracting()
{
	Super::OnPlayerStartedInteracting();
	RefreshPlayerEntries();
}

// 0x145404cb0
void AA2SettingsAndSafetyKioskActor::RefreshPlayerEntries()
{
	// TODO(ida 0x145404cb0): not decompiled yet.
}

// native thunk 0x1453002c0, impl 0x1453f5770
void AA2SettingsAndSafetyKioskActor::SetPlayerSortingType(const EA2SettingsAndSafetyPlayerSortType Type)
{
	PlayerSortType = Type;
	RefreshPlayerEntries();
}
