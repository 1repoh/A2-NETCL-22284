// @reconstructed
// NOTE: Done: all 4 UFUNCTIONs. The *OverlappedOnServer handlers broadcast the BlueprintAssignable delegates; the
// NOTE:   *EmitNetEvent functions send a UNetEventsManager event (SendEvent 0x1453c9ee0). (mc helper #44) Event names are the prefab
// NOTE:   node's Idx (NetworkedObjectPrefab.h: GetPrefabNode(RootRef.Id)->GetData() 0x1447236c0, data +0x10) +
// NOTE:   "_DriftballControlPanel_RestartButtonHit_OnServer" / "_DriftballControlPanel_PracticeModeButtonHit_OnServer".
// NOTE: Left: ULuauBehavior game-virtual slot 199 (0x145392110) registers the two server listeners (-> *OverlappedOnServer);
// NOTE:   ULuauBehavior doesn't declare those virtuals yet. EndPlay is only a Super thunk.
// NOTE: Findings: 0x1453c9ee0 = UNetEventsManager send: if the manager is server-side (+0x108) it fires locally (0x14465d4d0);
// NOTE:   else, with a channel (+0x110), it either queues {pending args, name} into +0x1C8 or calls Event::entOnClient.
#include "UDriftballControlPanelComponent.h"
#include "NetworkedObjectPrefab.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"

// native thunk 0x14531f3d0
void UDriftballControlPanelComponent::PracticeButtonOverlappedOnServer()
{
	PracticeModeButtonHit.Broadcast();
}

// native thunk 0x14531f3f0
void UDriftballControlPanelComponent::PracticeModeButtonEmitNetEvent()
{
	// impl 0x1453b3e00 (also inlined into ADriftballControlPanel::PracticeButtonOverlapped)
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FString EventSuffix = FString("_DriftballControlPanel_PracticeModeButtonHit_OnServer"); // FString_Ansi
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + EventSuffix); // 0x1447236c0, operator+ 0x140fc2c10, 0x1453c9ee0
}

// native thunk 0x14531f410
void UDriftballControlPanelComponent::RestartButtonEmitNetEvent()
{
	// (also inlined into ADriftballControlPanel::RestartButtonOverlapped)
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FString EventSuffix = FString("_DriftballControlPanel_RestartButtonHit_OnServer"); // FString_Ansi
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + EventSuffix); // 0x1447236c0, operator+ 0x140fc2c10, 0x1453c9ee0
}

// native thunk 0x14531f690
void UDriftballControlPanelComponent::RestartButtonOverlappedOnServer()
{
	RestartButtonHit.Broadcast();
}

// ctor 0x14538b2a0 (shipping; ULuauBehavior() 0x1446c0250 first)
UDriftballControlPanelComponent::UDriftballControlPanelComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("driftballControlPanel"); // +0x360
}
