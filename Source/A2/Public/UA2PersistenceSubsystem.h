// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2PersistenceSubsystem.generated.h"


// shipping size 0x70
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2PersistenceSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UFUNCTION(Server, Reliable)
	void LoadData_Server(const FString& NetId, const FString& Token, const FString& KeyName); // thunk 0x1452ef440
	UFUNCTION(Server, Reliable)
	void SaveData_Server(const FString& NetId, const FString& Token, const FString& Name, const FString& JsonData); // thunk 0x1452efec0
};
