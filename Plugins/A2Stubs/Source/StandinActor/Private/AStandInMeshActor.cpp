// @reconstructed A2 fork reconstruction: shipping ctor 0x145754FB0 (StaticMeshComponent0 default subobject)
#include "AStandInMeshActor.h"


#include "UObject/LinkerLoad.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"

// A2 fork reconstruction: shipping AStandInMeshActor ctor 0x145754FB0. Cooked StandInMeshActor instances own
// "StaticMeshComponent0" with archetype Default__StandInMeshActor.StaticMeshComponent0; without it the component is dropped on load.
AStandInMeshActor::AStandInMeshActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetCanBeDamaged(false);                                                                          // 0x14351c570(this, 0)
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent0")); // 0x1412cb380
	StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName, true);     // vfunc +0x738, FName "BlockAll"
	StaticMeshComponent->Mobility = EComponentMobility::Static;                                      // +0x193 = 0
	StaticMeshComponent->SetGenerateOverlapEvents(false);                                            // 0x1437a72b0, +0x25a bit 3
	StaticMeshComponent->CastShadow = false;                                                         // +0x25c &= 0x7f
	StaticMeshComponent->bCastStaticShadow = false;                                                  // +0x25d &= 0xdf
	StaticMeshComponent->bCastDynamicShadow = false;                                                 // +0x25d &= 0xef
	StaticMeshComponent->bAllowCullDistanceVolume = false;                                           // +0x25b &= 0xfe
	RootComponent = StaticMeshComponent;                                                             // +0x1a8
}
void AStandInMeshActor::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
