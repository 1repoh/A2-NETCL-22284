// @reconstructed
// NOTE: Done. Real vtable 0x1484f16e8 (decomp\virtuals entry is a sibling's). Overrides: Initialize 0x1454b1fe0,
// NOTE:   Deinitialize 0x1454a6bc0, DoesSupportWorldType 0x143d6d6d0. Logs from GrabbableComponentCache.cpp:9/28 (LogTemp, Display).
// NOTE: The spawned actor's grabbableComp bIsPooledGrabbable (+0x260, non-reflected) is set together with bIsClimbable via one
// NOTE:   16-bit store 0x0101.
// NOTE: Findings: 0x1440299F0 = FActorSpawnParameters ctor; 0x143ABC570 = UWorld::SpawnActor(UClass*, const FVector*, const FRotator*, const FActorSpawnParameters&).
#include "UGrabbableComponentCache.h"
#include "AGrabbableActor.h"
#include "UGrabbableComponent.h"
#include "Engine/World.h"
#include "Subsystems/SubsystemCollection.h"

// slot 88, 0x1454b1fe0
void UGrabbableComponentCache::Initialize(FSubsystemCollectionBase& Collection)
{
	UE_LOG(LogTemp, Display, TEXT("Creating grab pool, size: %i"), GrabPool.Num());
	GrabPool.Empty(2);

	// Unrolled twice in shipping.
	for (int32 Index = 0; Index < 2; ++Index)
	{
		AGrabbableActor* GrabbableActor = Cast<AGrabbableActor>(GetWorld()->SpawnActor(AGrabbableActor::StaticClass(), nullptr, nullptr, FActorSpawnParameters()));
		// 0x1454b20ac: one 16-bit store 0x0101 sets +0x260 (non-reflected) and +0x261 together.
		GrabbableActor->grabbableComp->bIsPooledGrabbable = true;
		GrabbableActor->grabbableComp->bIsClimbable = true;
		GrabPool.Add(GrabbableActor);
	}
}

// slot 89, 0x1454a6bc0
void UGrabbableComponentCache::Deinitialize()
{
	UE_LOG(LogTemp, Display, TEXT("destroying grab pool, size: %i"), GrabPool.Num());
	GrabPool.Empty();
}

// slot 94, 0x143d6d6d0
bool UGrabbableComponentCache::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}
