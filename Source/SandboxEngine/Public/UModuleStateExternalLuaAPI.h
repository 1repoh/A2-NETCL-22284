// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UModuleStateExternalLuaAPI.generated.h"

class ULoadedGameMode;

// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UModuleStateExternalLuaAPI : public UObject
{
	GENERATED_BODY()

public:
	// +0x28 (non-reflected): set by UGamemodesManager::GetGamemode 0x1446dbec0 for the read-only view other scripts get.
	bool bReadonly = false;

	UPROPERTY()
	TObjectPtr<ULoadedGameMode> TargetGamemode; // 0x0030

	UFUNCTION()
	bool GetBoolConfigVariable(const FString& VariableName); // thunk 0x1446a5f80
	UFUNCTION()
	float GetNumberConfigVariable(const FString& VariableName); // thunk 0x1446a61a0
	UFUNCTION()
	FString GetStringConfigVariable(const FString& VariableName); // thunk 0x1446a63a0
	UFUNCTION()
	float GetTeamRoundsWon(int32 TeamNum); // thunk 0x1446a6620
	UFUNCTION()
	float GetTeamScore(float TeamNum); // thunk 0x1446a66c0
	UFUNCTION()
	void SetBoolConfigVariable(const FString& VariableName, bool Value); // thunk 0x1446a67d0
	UFUNCTION()
	void SetNumberConfigVariable(const FString& VariableName, float Value); // thunk 0x1446a6a30
	UFUNCTION()
	void SetStringConfigVariable(const FString& VariableName, const FString& Value); // thunk 0x1446a6e30
};
