// @reconstructed
// NOTE: Done: SetGoalExplosions. Also SetBallScaleMultiplier, SetPlaceBallHereEnabled, SetSpinners.
// NOTE: SetBallScaleMultiplier writes UA2ReplaySystem::BallRendererScale (+0x84).
// NOTE: SetPlaceBallHereEnabled (0x1454c74c0) / SetSpinners (0x1454c8860) walk the NetVars tree (UNetVarsManager via 0x14470dc80,
// NOTE: netVarSystem root): for every "loadedGamemodes"/<mode>/"objects"/<obj> whose "prefabType" string equals
// NOTE: "PrimitiveCylinderPurpleTrigger" (resp. "TrapSpinner"), they set ".../gameData/isVisible" (resp. ".../gameData/Blueprint/bCanMove")
// NOTE: to bEnabled (0x1446443b0), through the NetVars accessors (SpectatorDebugSetPrefabBools).
// NOTE: The ctor in decomp/virtuals is a shared inlined UObject ctor; USpectatorDebug has no native ctor/overrides.
// NOTE: Original source: A2/Private/Spectator/SpectatorDebug.cpp. Finding: 0x14391cc90 = UGameplayStatics::GetAllActorsOfClass.
#include "USpectatorDebug.h"
#include "ULuauCameraPlugin.h"
#include "UToggleableComponent.h"
#include "UA2ReplaySystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "NetVarStore.h"


// The NetVars walk shared by SetPlaceBallHereEnabled 0x1454c74c0 and SetSpinners 0x1454c8860 (inlined in both): for every
// loadedGamemodes/<mode>/objects/<object> whose "prefabType" string equals PrefabType (FCString compare 0x140ff4540, case-insensitive),
// the bool leaf at loadedGamemodes/<mode>/objects/<object>/gameData/<LeafPath...> is set to bEnabled (NetVarSetBool 0x1446443b0).
// Each path is rebuilt from the root ref (FindChild 0x1446401d0, last step FindLeaf 0x14463fe20); children are listed with 0x1446670d0 /
// GetChildIds 0x144667ad0. Runs only when the NetVars system exists and is ready (+0x41).
// NOTE: shipping dereferences each optional ref without checking it; the IsSet checks here skip a missing node instead of crashing.
static FName SpectatorDebugNodeName(const FNetVarId& Id)
{
	const FNetVarRecord* Record = (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index];
	return Record->Node->Name; // record +0x08 -> node +0x30
}

static void SpectatorDebugSetPrefabBools(UWorld* World, const TCHAR* PrefabType, std::initializer_list<FName> LeafPath, bool bEnabled)
{
	UNetVarsManager* Manager = World->GetGameInstance()->GetSubsystem<UNetVarsManager>(); // 0x14470dc80 (World +0x1D8)
	if (!Manager || !Manager->netVarSystem || !Manager->netVarSystem->bIsReady)
	{
		return;
	}
	const FNetVarRef Root(Manager->netVarSystem->GetRootRef()); // copy, registered (0x1446b1ef0)
	const FName NAME_LoadedGamemodes(TEXT("loadedGamemodes"));
	const FName NAME_Objects(TEXT("objects"));
	TOptional<FNetVarRef> Gamemodes = Root.FindChild(NAME_LoadedGamemodes, false);
	if (!Gamemodes.IsSet())
	{
		return;
	}
	for (const FNetVarId& ModeId : Gamemodes.GetValue().Id.GetChildIds())
	{
		TOptional<FNetVarId> ObjectsId = ModeId.FindChildId(NAME_Objects); // 0x144664a00
		if (!ObjectsId.IsSet())
		{
			continue;
		}
		const FName ModeName = SpectatorDebugNodeName(ModeId);
		for (const FNetVarId& ObjectId : ObjectsId.GetValue().GetChildIds())
		{
			const FName ObjectName = SpectatorDebugNodeName(ObjectId);
			auto FindObject = [&]() -> TOptional<FNetVarRef>
			{
				TOptional<FNetVarRef> Modes = Root.FindChild(NAME_LoadedGamemodes, false);
				TOptional<FNetVarRef> Mode = Modes.IsSet() ? Modes.GetValue().FindChild(ModeName, false) : TOptional<FNetVarRef>();
				TOptional<FNetVarRef> Objects = Mode.IsSet() ? Mode.GetValue().FindChild(NAME_Objects, false) : TOptional<FNetVarRef>();
				return Objects.IsSet() ? Objects.GetValue().FindChild(ObjectName, false) : TOptional<FNetVarRef>();
			};
			TOptional<FNetVarRef> Object = FindObject();
			TOptional<FNetVarRef> Prefab = Object.IsSet() ? Object.GetValue().FindLeaf(FName(TEXT("prefabType")), false) : TOptional<FNetVarRef>();
			if (!Prefab.IsSet())
			{
				continue;
			}
			const FString Type = NetVarGetString(Prefab.GetValue()); // the string node's value (+0x38), copied
			if (FCString::Stricmp(*Type, PrefabType) != 0)
			{
				continue;
			}
			TOptional<FNetVarRef> Node = FindObject();
			if (Node.IsSet())
			{
				Node = Node.GetValue().FindChild(FName(TEXT("gameData")), false);
			}
			int32 Step = 0;
			const int32 NumSteps = (int32)LeafPath.size();
			for (const FName& Key : LeafPath)
			{
				if (!Node.IsSet())
				{
					break;
				}
				const bool bLast = ++Step == NumSteps;
				Node = bLast ? Node.GetValue().FindLeaf(Key, false) : Node.GetValue().FindChild(Key, false);
			}
			if (Node.IsSet())
			{
				NetVarSetBool(Node.GetValue(), bEnabled); // 0x1446443b0
			}
		}
	}
}

// native thunk 0x145343560
// impl 0x1454c3a80
void USpectatorDebug::SetBallScaleMultiplier(const float BallScale)
{
	UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>();
	ReplaySystem->BallRendererScale = BallScale; // +0x84 (no null check in shipping)
}

// native thunk 0x1453437b0
// impl 0x1454c4930
void USpectatorDebug::SetGoalExplosions(bool bEnabled)
{
	UWorld* World = GetWorld();
	if (!World || World->GetNetMode() != NM_Standalone)
	{
		UE_LOG(LogTemp, Warning, TEXT("Goal explosions can only be toggled on the client"));
		return;
	}

	GoalExplosions = bEnabled;
	TArray<AActor*> GoalVFXActors;
	UGameplayStatics::GetAllActorsOfClass(CameraPlugin->GetWorld(), CameraPlugin->TempGoalVFX, GoalVFXActors);
	for (AActor* GoalVFXActor : GoalVFXActors)
	{
		TArray<UToggleableComponent*> Toggleables;
		GoalVFXActor->GetComponents<UToggleableComponent>(Toggleables);
		for (UToggleableComponent* Toggleable : Toggleables)
		{
			if (bEnabled)
			{
				Toggleable->LuaEnable();
			}
			else
			{
				Toggleable->LuaDisable();
			}
		}
	}
}

// native thunk 0x145343f80
// impl 0x1454c74c0
void USpectatorDebug::SetPlaceBallHereEnabled(const bool bEnabled)
{
	UWorld* World = GetWorld();
	if (!World || World->GetNetMode() != NM_Standalone)
	{
		UE_LOG(LogTemp, Warning, TEXT("Place ball visuals can only be toggled on the client"));
		return;
	}
	UWorld* PluginWorld = CameraPlugin->GetWorld(); // CameraPlugin (+0x28) WorldPrivate (+0xA0) or GetWorld 0x14371bbd0
	UNetVarsManager* Manager = PluginWorld->GetGameInstance()->GetSubsystem<UNetVarsManager>();
	if (Manager && Manager->netVarSystem && Manager->netVarSystem->bIsReady)
	{
		SpectatorDebugSetPrefabBools(PluginWorld, TEXT("PrimitiveCylinderPurpleTrigger"), { FName(TEXT("isVisible")) }, bEnabled);
		PlaceBallHereVisuals = bEnabled; // +0x32, set inside the ready branch after the walk
	}
}

// native thunk 0x1453440c0
// impl 0x1454c8860
void USpectatorDebug::SetSpinners(bool bEnabled)
{
	UWorld* World = GetWorld();
	if (!World || World->GetNetMode() != NM_Standalone)
	{
		UE_LOG(LogTemp, Warning, TEXT("Spinners can only be toggled on the client"));
		return;
	}
	ScrapRunSpinners = bEnabled;
	SpectatorDebugSetPrefabBools(CameraPlugin->GetWorld(), TEXT("TrapSpinner"), { FName(TEXT("Blueprint")), FName(TEXT("bCanMove")) }, bEnabled);
}
