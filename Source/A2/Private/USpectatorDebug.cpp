// @reconstructed
// NOTE: Done: SetGoalExplosions. Partial: SetBallScaleMultiplier, SetPlaceBallHereEnabled, SetSpinners (client-only guard and logs done).
// NOTE: Left: SetBallScaleMultiplier writes a non-reflected float at UA2ReplaySystem +0x84 (header not mine, no member yet).
// NOTE: SetPlaceBallHereEnabled (0x1454c74c0) / SetSpinners (0x1454c8860) walk the NetVars tree (UNetVarsManager via 0x14470dc80,
// NOTE: netVarSystem root): for every "loadedGamemodes"/<mode>/"objects"/<obj> whose "prefabType" string equals
// NOTE: "PrimitiveCylinderPurpleTrigger" (resp. "TrapSpinner"), they set ".../gameData/isVisible" (resp. ".../gameData/Blueprint/bCanMove")
// NOTE: to bEnabled (0x1446443b0). The NetVars C++ accessors (0x1446401d0 child-by-name, 0x14463fe20 leaf-by-name,
// NOTE: 0x1446670d0 / 0x144667ad0 enumerate children) are not reconstructed yet.
// NOTE: The ctor in decomp/virtuals is a shared inlined UObject ctor; USpectatorDebug has no native ctor/overrides.
// NOTE: Original source: A2/Private/Spectator/SpectatorDebug.cpp. Finding: 0x14391cc90 = UGameplayStatics::GetAllActorsOfClass.
#include "USpectatorDebug.h"
#include "ULuauCameraPlugin.h"
#include "UToggleableComponent.h"
#include "UA2ReplaySystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

// native thunk 0x145343560
// impl 0x1454c3a80
void USpectatorDebug::SetBallScaleMultiplier(const float BallScale)
{
	UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>();
	// TODO(ida 0x1454c3a80): ReplaySystem-><non-reflected float at +0x84> = BallScale;
	(void)ReplaySystem;
	(void)BallScale;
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
	// TODO(ida 0x1454c74c0): NetVars walk (see NOTE); only when the UNetVarsManager root exists and is ready (+0x41).
	// Shipping sets PlaceBallHereVisuals = bEnabled after the walk, inside that branch.
	PlaceBallHereVisuals = bEnabled;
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
	// TODO(ida 0x1454c8860): NetVars walk setting ".../gameData/Blueprint/bCanMove" on every "TrapSpinner" prefab (see NOTE).
}
