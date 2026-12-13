// @wip ctor 0x145453710 done (mc #47); BeginPlay 0x14545ad20 override not declared yet
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2ProgressionButtonActor.h"
#include "AA2ProgressionButtonGlyphActor.generated.h"

class UA2GlyphMeshComponent;
class UA2QuestProgressComponent;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2ProgressionButtonGlyphActor : public AA2ProgressionButtonActor
{
	GENERATED_BODY()

public:
	// shipping ctor 0x145453710 (ictor 0x1452f3a50); calls AA2ProgressionButtonActor::AA2ProgressionButtonActor() 0x1454534f0
	AA2ProgressionButtonGlyphActor();

	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2GlyphMeshComponent> GlyphMeshComponent; // 0x02E0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2QuestProgressComponent> QuestProgressComponent; // 0x02E8
};
