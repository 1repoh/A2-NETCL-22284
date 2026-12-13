// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LuauTypes.h"
#include "ULuauPlugin.h"
#include "ULuauInputPlugin.generated.h"

class APlayerController;
class ULuauVM;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class LUAU_API ULuauInputPlugin : public UActorComponent, public ILuauPlugin
{
	GENERATED_BODY()

public:

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x144624cd0

	// shipping ctor 0x1445d7990 (inlined in the ictor; FObjectInitializer::Get() form = default ctor)
	ULuauInputPlugin();

	// slot 116, shipping 0x144611920
	virtual void InitializeComponent() override;
	// slot 121, shipping 0x144620d30
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ILuauPlugin I-vtable slot 2 (secondary vtable 0x148013980 at +0xA8), shipping 0x1446168e0
	virtual void PreScriptLoad(ScriptInfo& Context) override;

	// Non-reflected. Set by InitializeComponent to GetWorld()->GetFirstPlayerController(); the ctor does not touch it.
	APlayerController* PlayerController; // shipping +0xB0 (after the ILuauPlugin vptr at +0xA8)
};
