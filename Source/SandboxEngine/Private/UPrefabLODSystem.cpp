// @reconstructed
// NOTE: ctor 0x1446a2e20 / dtor 0x1446a4460 (member defaults in the header). RegisterPrefab 0x1446f3690, UpdateViewLocation 0x1446fe2f0,
// NOTE:   IsEntryVisible 0x1446ccf00. The gamemode's LOD overrides (ULoadedGameMode +0x260..+0x28B, from settings.DefaultLODSettings) apply
// NOTE:   on top of the definition's settings in shipping; they are not decoded here, so the definition's settings are used as-is.
#include "UPrefabLODSystem.h"
#include "GameFramework/Actor.h"
#include "UObjectPrefabDefinition.h"
#include "UObjectPrefabDefinitionSettings.h"
#include "UPrefabComponent.h"

static_assert(sizeof(FPrefabLODEntry) == 0x38, "shipping entry stride 0x38");

// 0x1446f3690
void UPrefabLODSystem::RegisterPrefab(UPrefabComponent* Prefab)
{
	RegisteredPrefabs.Add(Prefab); // +0x68
	FPrefabLODEntry Entry;
	if (Prefab->prefabDefinition != nullptr && Prefab->prefabDefinition->Settings != nullptr)
	{
		Entry.Settings = Prefab->prefabDefinition->Settings->LODSettings; // definition settings +0xF8
	}
	if (const AActor* Actor = Prefab->actor)
	{
		Entry.Location = FVector3f(Actor->GetActorLocation());
	}
	Prefab->LODIndex = LODEntries.Add(Entry); // +0x394
}

// 0x1446ccf00
bool UPrefabLODSystem::IsEntryVisible(int32 Index, const FVector& ViewLocation) const
{
	const FPrefabLODEntry& Entry = LODEntries[Index];
	const FPrefabLODSettings& Settings = Entry.Settings;
	if (Settings.VisibleNever)
	{
		return false;
	}
	if (Settings.VisibleAlways || (Settings.ShowImportanceVolume && Entry.bInImportanceVolume))
	{
		return true;
	}
	if (Settings.HideOutsideImportanceVolume && !Entry.bInImportanceVolume)
	{
		return false;
	}
	const double Distance = FVector::Dist(ViewLocation, FVector(Entry.Location));
	if (Settings.MinDrawDistance > 0.f && Distance < Settings.MinDrawDistance)
	{
		return false;
	}
	return Settings.MaxDrawDistance <= 0.f || Distance <= Settings.MaxDrawDistance;
}

// 0x1446fe2f0
void UPrefabLODSystem::UpdateViewLocation(const FVector& ViewLocation)
{
	Vector48 = ViewLocation; // +0x48
	const int32 Count = LODEntries.Num();
	if (Count == 0)
	{
		return;
	}
	for (int32 Step = 0; Step < Int60; ++Step) // +0x60 entries per call
	{
		if (++Int40 >= Count) // +0x40 round robin cursor
		{
			Int40 = 0;
		}
		const bool bVisible = IsEntryVisible(Int40, ViewLocation);
		UPrefabComponent* Prefab = RegisteredPrefabs.IsValidIndex(Int40) ? RegisteredPrefabs[Int40].Get() : nullptr;
		if (Prefab != nullptr && IsValid(Prefab->actor))
		{
			Prefab->actor->SetActorHiddenInGame(!bVisible); // vtable +0x360
			if (Prefab->bShouldTickWhenVisible)             // prefab +0x238
			{
				Prefab->actor->SetActorTickEnabled(bVisible); // vtable +0x480
			}
			LODEntries[Int40].bVisible = bVisible; // +0x18
		}
	}
}

// 0x1446f8f00
void UPrefabLODSystem::SetPrefabHidden(UPrefabComponent* Prefab, bool bHidden)
{
	const int32 Index = Prefab->LODIndex; // +0x394
	if (!LODEntries.IsValidIndex(Index))
	{
		return;
	}
	LODEntries[Index].bHidden = bHidden; // +0x1A
	const bool bVisible = IsEntryVisible(Index, Vector48); // 0x1446ccf00 with the last view location (+0x48)
	if (UPrefabComponent* Registered = RegisteredPrefabs[Index].Get()) // +0x68 (shipping indexes it unchecked)
	{
		Registered->actor->SetActorHiddenInGame(!bVisible); // prefab +0x3E8, vtable +0x360
		if (Registered->bShouldTickWhenVisible)             // prefab +0x238
		{
			Registered->actor->SetActorTickEnabled(bVisible); // vtable +0x480
		}
		LODEntries[Index].bVisible = bVisible; // +0x18
	}
}
