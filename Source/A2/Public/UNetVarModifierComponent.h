// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UNetVarModifierComponent.generated.h"

class ULuauVM;

// shipping size 0x480
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UNetVarModifierComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UNetVarModifierComponent(); // ctor 0x14538bd50

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x1453304e0
};
