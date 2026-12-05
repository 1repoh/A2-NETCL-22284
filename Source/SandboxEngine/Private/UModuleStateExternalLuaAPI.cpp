// @reconstructed
// NOTE: done: all 8 UFUNCTIONs. Set{Bool,Number,String}ConfigVariable are empty in shipping (readonly external API; the impls only
// NOTE:   destroy their by-value args). Get*ConfigVariable forward to UModuleState native accessors (stubs, see UModuleState.cpp).
// NOTE: left: GetTeamRoundsWon/GetTeamScore native team-value table snapshot (same helpers as UModuleState::GetScore).
// NOTE: finding: unlike UModuleState::GetScore these use Find (no insert) and return the float value, 0 if missing or no ModuleState.
#include "UModuleStateExternalLuaAPI.h"
#include "ULoadedGameMode.h"
#include "UModuleState.h"

// native thunk 0x1446a5f80
// impl 0x1446d9fc0
bool UModuleStateExternalLuaAPI::GetBoolConfigVariable(const FString& VariableName)
{
	return TargetGamemode->ModuleState.Get()->GetBoolConfigVariable(VariableName);
}

// native thunk 0x1446a61a0
// impl 0x1446ddab0
float UModuleStateExternalLuaAPI::GetNumberConfigVariable(const FString& VariableName)
{
	return TargetGamemode->ModuleState.Get()->GetNumberConfigVariable(VariableName);
}

// native thunk 0x1446a63a0
// impl 0x1446de740
FString UModuleStateExternalLuaAPI::GetStringConfigVariable(const FString& VariableName)
{
	return TargetGamemode->ModuleState.Get()->GetStringConfigVariable(VariableName);
}

// native thunk 0x1446a6620
// impl 0x1446df260
float UModuleStateExternalLuaAPI::GetTeamRoundsWon(int32 TeamNum)
{
	if (TargetGamemode == nullptr || !TargetGamemode->ModuleState.IsValid())
	{
		return 0.0f;
	}
	// TODO(ida 0x1446B3480/0x1446DC560/0x1446DF8C0/0x1446DF7D0): snapshot TMap<FName, float> of rounds won from the native
	// table held by ModuleState (same source as UModuleState::GetRoundsWon).
	TMap<FName, float> TeamValues;
	const float* Value = TeamValues.Find(FName(*FString::FromInt(TeamNum)));
	return Value ? *Value : 0.0f;
}

// native thunk 0x1446a66c0
// impl 0x1446df470
float UModuleStateExternalLuaAPI::GetTeamScore(float TeamNum)
{
	if (TargetGamemode == nullptr || !TargetGamemode->ModuleState.IsValid())
	{
		return 0.0f;
	}
	// TODO(ida 0x1446B3480/0x1446DC560/0x1446DF8C0/0x1446DF7D0): snapshot TMap<FName, float> of scores (as UModuleState::GetScore).
	TMap<FName, float> TeamValues;
	const float* Value = TeamValues.Find(FName(*FString::FromInt((int32)TeamNum)));
	return Value ? *Value : 0.0f;
}

// native thunk 0x1446a67d0 (impl 0x14138cb50: empty)
void UModuleStateExternalLuaAPI::SetBoolConfigVariable(const FString& VariableName, bool Value)
{
}

// native thunk 0x1446a6a30 (impl 0x14138cb50: empty, shared with SetBoolConfigVariable)
void UModuleStateExternalLuaAPI::SetNumberConfigVariable(const FString& VariableName, float Value)
{
}

// native thunk 0x1446a6e30 (impl 0x1446f9c20: empty)
void UModuleStateExternalLuaAPI::SetStringConfigVariable(const FString& VariableName, const FString& Value)
{
}
