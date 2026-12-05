// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ALevelEditorGizmoParent.h"
#include "ALevelEditorPositionGizmo.generated.h"

class UActorComponent;

// shipping size 0x2C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ALevelEditorPositionGizmo : public ALevelEditorGizmoParent
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UActorComponent> PositionWidget; // 0x02B8
};
