// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LuauTypes.h"
#include "ULuauPlugin.h"
#include "UBasePlugin.generated.h"

class ULuauVM;

// shipping size 0xB0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class LUAU_API UBasePlugin : public UActorComponent, public ILuauPlugin
{
	GENERATED_BODY()

public:

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x144624c50

	// ILuauPlugin slot 2, shipping 0x144616870
	virtual void PreScriptLoad(ScriptInfo& Context) override;
};
