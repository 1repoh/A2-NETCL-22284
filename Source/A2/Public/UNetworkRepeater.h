// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UNetworkRepeater.generated.h"

class ULuauVM;

// shipping size 0x490
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UNetworkRepeater : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x145330560
};
