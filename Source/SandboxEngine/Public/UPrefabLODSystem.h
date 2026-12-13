// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UPrefabLODSystem.generated.h"

class UPrefabComponent;
class USandboxEngine;

// Native per-prefab LOD record (shipping element stride 0x38: 0x1446d2a23 `imul rdx,rdx,0x38`). Trivially destructible in
// shipping (dtor 0x1446a4460 frees the array with no per-element dtor), so the unknown bytes are safe as pads.
struct FPrefabLODEntry
{
	// Filled by RegisterPrefab 0x1446f3690.
	FVector3f Location = FVector3f::ZeroVector; // +0x00 the prefab's position (16 bytes from the prefab +0x230 getter)
	float Radius = 0.f;                         // +0x0C
	uint8 Pad_10[0x8] = {};                     // +0x10
	bool bVisible = false;                      // +0x18 the last result of the visibility test (UpdateViewLocation 0x1446fe2f0)
	bool bInImportanceVolume = false;           // +0x19 (EnterImportanceVolume 0x1446d2a27 =1, Exit 0x1446d3be0 =0)
	bool bHidden = false;                       // +0x1A forced hidden by SetPrefabHidden 0x1446f8f00
	uint8 Pad_1B = 0;                           // +0x1B
	FPrefabLODSettings Settings;                // +0x1C the definition's LOD settings (UObjectPrefabDefinitionSettings +0xF8)
};

// shipping size 0x78
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UPrefabLODSystem : public UObject
{
	GENERATED_BODY()

public:
	// Layout (nfix #1), from ctor 0x1446a2e20 / dtor 0x1446a4460.
	TArray<FPrefabLODEntry> LODEntries; // shipping +0x28, indexed by UPrefabComponent::LODIndex (dtor frees +0x28)
	UPROPERTY(Transient)
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0038
	// Non-reflected, names unknown; defaults are the ctor's stores.
	int32 Int40 = -1;                         // shipping +0x40 (ctor `= -1`)
	FVector Vector48 = FVector::ZeroVector;   // shipping +0x48 (ctor copies 0x1494BC2E0 = FVector::ZeroVector)
	int32 Int60 = 50;                         // shipping +0x60 (ctor `= 50`)
	UPROPERTY(Transient)
	TArray<TObjectPtr<UPrefabComponent>> RegisteredPrefabs; // 0x0068

	// 0x1446f3690: adds Prefab and its LOD entry (settings of its definition); Prefab->LODIndex = the entry index.
	void RegisterPrefab(UPrefabComponent* Prefab);
	// 0x1446fe2f0 (the sandbox engine's 60 Hz timer): Vector48 = the view location; Int60 entries per call (round robin from Int40) are
	// re-tested and their actors hidden / shown (ticking with visibility when the prefab asks for it).
	void UpdateViewLocation(const FVector& ViewLocation);
	// 0x1446ccf00: the visibility test of an entry.
	bool IsEntryVisible(int32 Index, const FVector& ViewLocation) const;
	// 0x1446f8f00 (callers: AA2ProgressionButtonActor / AA2TimedQuestActor OnLocalQuestUpdated): stores the forced-hidden flag of
	// Prefab's entry, re-tests the entry against the last view location and applies the result to the prefab's actor like
	// UpdateViewLocation does. Name INFERRED.
	void SetPrefabHidden(UPrefabComponent* Prefab, bool bHidden);
};
