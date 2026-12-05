// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// (mc helper #27) ctor + slot 118/206 overrides added. Not marked: slot 206 keeps an ImGui TODO (see the .cpp NOTE).
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UTriggerComponent.generated.h"

class UStaticMeshComponent;

// shipping size 0x460
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UTriggerComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> meshComponent; // 0x0450

	UTriggerComponent(); // 0x14538cb80

	virtual void BeginPlay() override; // slot 118, 0x145395300 (jmp ULuauBehavior::BeginPlay 0x1446cc040)
	virtual void LuauSlot206_DrawImGuiDebug() override; // slot 206, 0x1453ba310
};
