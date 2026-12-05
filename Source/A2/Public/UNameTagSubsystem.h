// NOTE: (mc helper #46) non-reflected layout + RegisterNameTag/UnregisterNameTag added; the class is NOT complete (see the .cpp NOTE).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UNameTagSubsystem.generated.h"

class USceneComponent;

// shipping size 0x10: one parked name tag (element of UNameTagSubsystem +0x40; written by 0x1453f3800 as two qwords). Names INFERRED.
struct FA2ParkedNameTag
{
	USceneComponent* NameTag = nullptr;        // +0x00 the detached name-tag component
	USceneComponent* OriginalParent = nullptr; // +0x08 its AttachParent (+0xB8) before RegisterNameTag detached it
};

// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class A2_API UNameTagSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	// shipping 0x1453f3800 (only caller APlayerRenderer::BeginPlay 0x145417460; name INFERRED): parks NameTag (world origin, absolute
	// location/rotation/scale, detached, hidden) and records it with its old parent.
	void RegisterNameTag(USceneComponent* NameTag);
	// shipping 0x145404a80 (only caller APlayerRenderer::EndPlay 0x145421cb0; name INFERRED): undoes RegisterNameTag.
	void UnregisterNameTag(USceneComponent* NameTag);

	// Non-reflected (shipping offsets; the ictor 0x14532f1c0 zeroes +0x40/+0x48 and stores byte +0x50 = 1). Names INFERRED.
	TArray<FA2ParkedNameTag> ParkedNameTags; // +0x40
	bool bUnknown50 = true;                  // +0x50 TODO(ida 0x1453f95c0): reader not reconstructed (Tick)
};
