// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UTestObj.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UTestObj : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION()
	void Test(const FString& Name, const FString& Name2); // thunk 0x145355f90
	UFUNCTION()
	void Test2(bool Num, const FString& Name); // thunk 0x145355950
	UFUNCTION()
	void Test3(float Num, const FVector& Vector, const TArray<FString>& List); // thunk 0x145355a90
	UFUNCTION()
	void Test4(bool Bool, bool Bool2); // thunk 0x145355c30
	UFUNCTION()
	void Test5(bool Bool, int32 Bool2); // thunk 0x145355d00
	UFUNCTION()
	void Test6(bool Bool, int32 Bool2); // thunk 0x145355dd0
	UFUNCTION()
	FVector Test7(bool Bool, int32 Bool2); // thunk 0x145355ea0
};
