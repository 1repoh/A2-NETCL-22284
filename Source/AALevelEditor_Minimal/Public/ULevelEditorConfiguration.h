// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AALevelEditor_MinimalTypes.h"
#include "UObject/NoExportTypes.h"
#include "ULevelEditorConfiguration.generated.h"

class AActor;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class AALEVELEDITOR_MINIMAL_API ULevelEditorConfiguration : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> SelectableBP; // 0x0028
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> PositionWidget; // 0x0030
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> RotationWidget; // 0x0038
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> ScaleWidget; // 0x0040
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> GamemodeSlotWidget; // 0x0048
};
