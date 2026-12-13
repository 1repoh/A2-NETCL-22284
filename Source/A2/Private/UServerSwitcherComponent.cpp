// @reconstructed
// NOTE: Exec thunk 0x14533e400 calls RequestServerTravel_Validate (vtable +0x4A8) then _Implementation (vtable +0x4B0);
// NOTE:   on failure it reports "RequestServerTravel_Validate" (RPC validation failure). Vtable 0x148527b00: slot 149 / 150.
// NOTE: BeginPlay 0x145364360 binds ALevelSwitcher::OnLevelSwitchRequested (global 0x1495df8a0) to a this-capturing lambda that calls the
// NOTE:   RequestServerTravel RPC; EndPlay 0x14536ef10 (vtable slot 119) removes it. Handle at +0xA8.
#include "UServerSwitcherComponent.h"
#include "Engine/World.h"
#include "ALevelSwitcher.h"

// native thunk 0x14533e400 (vtable slot 150, 0x145377470)
void UServerSwitcherComponent::RequestServerTravel_Implementation(const FString& map)
{
	// WorldPrivate (+0xA0) or GetWorld() 0x14371bbd0, then UWorld::ServerTravel 0x14404b6c0(map, false, false).
	GetWorld()->ServerTravel(map, false, false);
}

// vtable slot 149: the shared `mov al,1; ret` 0x140b9c1f0
bool UServerSwitcherComponent::RequestServerTravel_Validate(const FString& map)
{
	return true;
}

// slot 118, 0x145364360
void UServerSwitcherComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x143709dd0
	// Lambda instance vtable 0x1485539b0 (Execute slot 0x14536f0a0 -> the RequestServerTravel RPC stub 0x14533d3b0), capturing this.
	// Shipping only adds it when the new instance reports IsSafeToExecute, which a raw lambda always does.
	LevelSwitchRequestedHandle = ALevelSwitcher::OnLevelSwitchRequested.AddLambda([this](const FString& Map)
	{
		RequestServerTravel(Map);
	});
}

// slot 119, 0x14536ef10
void UServerSwitcherComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x143715a90
	if (LevelSwitchRequestedHandle.IsValid()) // +0xA8
	{
		ALevelSwitcher::OnLevelSwitchRequested.Remove(LevelSwitchRequestedHandle); // 0x142fed760
	}
}
