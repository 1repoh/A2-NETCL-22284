// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UModuleState.h"
#include "UObject/NoExportTypes.h"
#include "UModuleStateLuaAPI.generated.h"

class ULoadedGameMode;

// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UModuleStateLuaAPI : public UObject
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnConfigChanged);
	UPROPERTY()
	TObjectPtr<ULoadedGameMode> TargetGamemode; // 0x0028
	UPROPERTY()
	FOnConfigChanged OnConfigChanged; // 0x0030

	UFUNCTION()
	void BroadcastEvent(const FString& EventName); // thunk 0x1446a57a0
	UFUNCTION()
	void BroadcastEventBool(const FString& EventName, bool Value); // thunk 0x1446a5890
	UFUNCTION()
	void BroadcastEventNumber(const FString& EventName, float Value); // thunk 0x1446a59c0
	UFUNCTION()
	void BroadcastEventString(const FString& EventName, const FString& String); // thunk 0x1446a5b00
	UFUNCTION()
	void EmitStatEventForAllPlayers(const FString& String, int32 I); // thunk 0x1446a5c80
	UFUNCTION()
	void EmitStatEventForAllPlayersOnTeam(int32 TeamIndex, const FString& String, int32 I); // thunk 0x1446a5d60
	UFUNCTION()
	bool GetBoolConfigVariable(const FString& EventName); // thunk 0x1446a6080
	UFUNCTION()
	void GetIsGameRunning(); // thunk 0x1446a6180
	UFUNCTION()
	float GetNumberConfigVariable(const FString& EventName); // thunk 0x1446a62a0
	UFUNCTION()
	FString GetStringConfigVariable(const FString& EventName); // thunk 0x1446a64e0
	UFUNCTION()
	static FString LUA_GenerateDeclaration(); // thunk 0x1446a6750
	UFUNCTION()
	void SetBoolVariable(const FString& EventName, bool Value); // thunk 0x1446a6900
	UFUNCTION()
	void SetNumberVariable(const FString& EventName, float Value); // thunk 0x1446a6b70
	UFUNCTION()
	void SetQuestCompletedForAllPlayers(const FString& String); // thunk 0x1446a6cb0
	UFUNCTION()
	void SetQuestCompletedForAllPlayersOnTeam(int32 TeamIndex, const FString& String); // thunk 0x1446a6d50
	UFUNCTION()
	void SetStringVariable(const FString& EventName, const FString& String); // thunk 0x1446a6fb0
	UFUNCTION()
	void SetTeamRoundsWon(int32 TeamNum, int32 Rounds); // thunk 0x1446a7130
	UFUNCTION()
	void SetTeamScore(int32 TeamNum, int32 Score); // thunk 0x1446a7200
	UFUNCTION()
	void ShuffleTeams(); // thunk 0x1446a72d0
	UFUNCTION()
	void StartGame(); // thunk 0x1446a72f0
	UFUNCTION()
	void StopGame(); // thunk 0x1446a7310
};
