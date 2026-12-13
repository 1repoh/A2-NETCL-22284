// @reconstructed
// NOTE: done: all 7 test UFUNCTIONs (Luau binding tests). Each one only logs "worked" (LogTemp, Log); the bodies were in
// NOTE: Game/TestObj.h. Test7 returns an uninitialized FVector in shipping.
#include "UTestObj.h"

// native thunk 0x145355f90
void UTestObj::Test(const FString& Name, const FString& Name2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x145355950
void UTestObj::Test2(bool Num, const FString& Name)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x145355a90
void UTestObj::Test3(float Num, const FVector& Vector, const TArray<FString>& List)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x145355c30
void UTestObj::Test4(bool Bool, bool Bool2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x145355d00
void UTestObj::Test5(bool Bool, int32 Bool2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x145355dd0
void UTestObj::Test6(bool Bool, int32 Bool2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x145355ea0
FVector UTestObj::Test7(bool Bool, int32 Bool2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
	return FVector();
}
