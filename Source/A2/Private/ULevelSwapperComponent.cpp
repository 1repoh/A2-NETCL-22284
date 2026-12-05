// @reconstructed
// NOTE: done: EndPlay (0x14539eec0) and its cleanup 0x1453ca720 (bin0 #3): copies World->GetLevels() (UWorld +0x178 = Levels, getter
// NOTE: 0x1417878e0) and unloads the first level whose outer (world) name contains CurrentLevel + "_Geo" (0x14393b6a0 read as
// NOTE: UGameplayStatics::UnloadStreamLevel(FName), default FLatentActionInfo, no blocking). CurrentLevel = non-reflected FString +0x478.
// NOTE: left: ULuauBehavior game-virtual slot 195
// NOTE: (0x1453ab340, 0xe38 bytes, reads the property bag via sub_14463fe20 and swaps the Tunnels/Walls actor sets); the ctor (0x14538bbf0)
// NOTE: only initialises ILuauPlugin bookkeeping and two FStrings (pooled literals unreadable); slot 102 OnRegister is a plain parent thunk.
// NOTE: BindLuauClasses (impl 0x1453970f0) registers global "LevelSwapper" with an accessor "getLevelSwapper" (closures 0x14537ee20,
// NOTE: 0x145385a80): TODO(luau), the Luau C API is not exposed by the stub module.
#include "ULevelSwapperComponent.h"
#include "Engine/Level.h"
#include "Engine/LatentActionManager.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

void ULevelSwapperComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnloadCurrentLevelGeo();
	Super::EndPlay(EndPlayReason);
}

// 0x1453ca720
void ULevelSwapperComponent::UnloadCurrentLevelGeo()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const TArray<ULevel*> Levels = World->GetLevels();
	for (ULevel* Level : Levels)
	{
		const FName LevelName = Level->GetOuter()->GetFName();
		if (LevelName.ToString().Find(CurrentLevel + FString("_Geo")) != INDEX_NONE)
		{
			FLatentActionInfo LatentInfo;
			UGameplayStatics::UnloadStreamLevel(this, LevelName, LatentInfo, false);
			break;
		}
	}
}

// native thunk 0x14532bf90, impl 0x1453970f0
void ULevelSwapperComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// TODO(luau): lua_getglobal "_G"; create "LevelSwapper" table with metatable; register "getLevelSwapper".
}
