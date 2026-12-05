// @reconstructed
// NOTE: done: GetGamemode, GetModuleSlotFromID, AddSlot (control flow + maps), BeginDestroy (Super part).
// NOTE: left: AddSlot's two ModuleState native delegate bindings (lambdas off_14804F6A0 / off_14804F708 on UModuleState +0x650/+0x668),
// NOTE:   the async default-gamemode load (0x1446D3C40 + continuation 0x1446BB620) and the attach step 0x1446EBE70;
// NOTE:   BeginDestroy's teardown of the native map at +0x428 (entries get an FString at +0x80 cleared, then 0x1410926B0).
// NOTE: finding: slots are also indexed by root location (TMap<FVector,...> at +0xD0); hash is GetTypeHash(FVector) = FCrc::MemCrc_DEPRECATED (0x1410EA140).
// NOTE: finding: Initialize/Deinitialize/DoesSupportWorldType/GetWorld slots in the dump are stock UTickableWorldSubsystem/UWorldSubsystem bodies.
// NOTE: finding: GetGamemode lazily creates the slot's UModuleStateExternalLuaAPI (readonly flag at +0x28) and caches it in ModuleState->ReadonlyExternalState.
#include "UGamemodesManager.h"
#include "AModuleSlot.h"
#include "ULoadedGameMode.h"
#include "UModuleState.h"
#include "UModuleStateExternalLuaAPI.h"
#include "Engine/World.h"
#include "UObject/Package.h"

// native thunk 0x14469e530
// impl 0x1446c9580
void UGamemodesManager::AddSlot(AModuleSlot* gamemodeSlot)
{
	UWorld* MyWorld = GetWorld();
	const bool bIsServer = MyWorld == nullptr || MyWorld->GetNetMode() != NM_Client;

	if (!bGamemodesInitialized)
	{
		GamemodeSlotsToInitializeImmediately.Add(gamemodeSlot);
		return;
	}

	if (!knownSlots.Contains(gamemodeSlot->SlotID))
	{
		knownSlots.Add(gamemodeSlot->SlotID, gamemodeSlot);
	}
	else if (knownSlots.FindRef(gamemodeSlot->SlotID) != gamemodeSlot)
	{
		return;
	}

	const FVector SlotLocation = gamemodeSlot->GetRootComponent() ? gamemodeSlot->GetRootComponent()->GetComponentLocation() : FVector::ZeroVector;
	SlotsByLocation.FindOrAdd(SlotLocation).Add(gamemodeSlot); // TODO(ida 0x1410F61E0): Add vs AddUnique

	// TODO(ida off_14804F6A0): gamemodeSlot->ModuleState native multicast delegate (+0x650).AddLambda([this, gamemodeSlot]{...})
	// TODO(ida off_14804F708): gamemodeSlot->ModuleState native multicast delegate (+0x668).AddLambda([this, gamemodeSlot]{...})

	TWeakObjectPtr<UGamemodesManager> WeakThis(this);
	if (gamemodeSlot->DefaultGamemodePath.Len() > 0 && bIsServer)
	{
		// TODO(ida 0x1446D3C40): async load of gamemodeSlot->DefaultGamemodePath for gamemodeSlot (two `true` flags),
		// continued with a lambda capturing (WeakThis, gamemodeSlot) (0x1446BB620).
		return;
	}

	loadedSlots.Add(gamemodeSlot->SlotID, gamemodeSlot);
	if (loadedGamemodesMap.Contains(gamemodeSlot->SlotID))
	{
		gamemodeSlot->LoadedGameMode = loadedGamemodesMap.FindRef(gamemodeSlot->SlotID);
	}

	if (gamemodesWaitingForSlots.Contains(gamemodeSlot->SlotID))
	{
		ULoadedGameMode* WaitingGamemode = gamemodesWaitingForSlots.FindRef(gamemodeSlot->SlotID);
		gamemodesWaitingForSlots.Remove(gamemodeSlot->SlotID);
		// TODO(ida 0x1446EBE70): attach WaitingGamemode to gamemodeSlot (UGamemodesManager native helper)
		(void)WaitingGamemode;
	}
}

// native thunk 0x14469e880
// impl 0x1446dbec0
UModuleStateExternalLuaAPI* UGamemodesManager::GetGamemode(UWorld* World, const FString& SlotID)
{
	UGamemodesManager* Manager = World->GetSubsystem<UGamemodesManager>();
	if (!Manager->loadedGamemodesMap.Contains(SlotID))
	{
		return nullptr;
	}

	ULoadedGameMode* Gamemode = Manager->loadedGamemodesMap.FindRef(SlotID);
	if (Gamemode->ModuleState.Get()->ReadonlyExternalState)
	{
		return Gamemode->ModuleState.Get()->ReadonlyExternalState;
	}

	// TODO(ida 0x1412CF6A0): outer of the NewObject call not visible in decomp; GetTransientPackage() assumed.
	UModuleStateExternalLuaAPI* ExternalState = NewObject<UModuleStateExternalLuaAPI>(GetTransientPackage());
	// TODO: shipping sets a native bool at UModuleStateExternalLuaAPI +0x28 to true (readonly flag); not modeled yet.
	Gamemode->ModuleState.Get()->ReadonlyExternalState = ExternalState;
	return ExternalState;
}

// native thunk 0x14469ec80
// impl 0x1446dd9c0
AModuleSlot* UGamemodesManager::GetModuleSlotFromID(const UObject* WorldContextObject, const FString& ID)
{
	UGamemodesManager* Manager = WorldContextObject->GetWorld()->GetSubsystem<UGamemodesManager>();
	if (!Manager->loadedSlots.Contains(ID))
	{
		return nullptr;
	}
	return Manager->loadedSlots.FindRef(ID);
}

// slot 22, 0x1446caf10
void UGamemodesManager::BeginDestroy()
{
	Super::BeginDestroy();
	// TODO(ida 0x1446caf10): for each entry of the native map at shipping +0x428 (0x30-byte elements, value ptr at +0x10):
	// reset the value's FString at +0x80 to empty and call 0x1410926B0 on it; then Empty/Reset the map.
}
