// @reconstructed
#include "UNetworkRepeater.h"
#include "A2LuauClasses.h"
#include "NetworkedObjectPrefab.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"

// native thunk 0x145330560
// impl 0x1453972e0
void UNetworkRepeater::BindLuauClasses(ULuauVM* luauVM)
{
	// 0x1453972e0: getGlobal "_G" on luauVM's state (+0x458), LuaBridge beginClass "NetworkRepeater" (0x145387ce0) with no
	// members, then the two stack-pop epilogues: only the (empty) class table _G.NetworkRepeater is created.
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "NetworkRepeater");
	}
}

// slot 199, 0x145392820: Super (0x1446cb640), then the server listener "<prefab node Idx>_OnServer" (AddServerListener 0x145382670).
void UNetworkRepeater::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData();
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x1446b2e20
	NetEventsManager->AddServerListener(this, &UNetworkRepeater::HandleServerEvent, GetPrefabNode(RootRef.Id)->GetData()->Idx + FString("_OnServer")); // 0x1447236c0
}

// 0x1453b0ba0: ProcessMulticastDelegate (0x143232340) on +0x478.
void UNetworkRepeater::HandleServerEvent()
{
	OnServerEvent.ProcessMulticastDelegate<UObject>(nullptr);
}

// ctor 0x14538be30 (shipping; ULuauBehavior() 0x1446c0250 first)
UNetworkRepeater::UNetworkRepeater()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("networkRepeater"); // +0x360
}
