// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UA2Object.generated.h"


// shipping size 0x450
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API UA2Object : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UA2Object(); // ctor 0x1446c0080

	UFUNCTION()
	FVector GetGamePosition(); // thunk 0x14469e850
};
