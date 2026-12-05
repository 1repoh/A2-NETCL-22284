// @reconstructed
// NOTE: (mc helper #27) done: ctor 0x1453d82c0, BeginPlay (slot 118) and TickComponent (slot 121) 0x1453fd290; layout asserted. No TODO.
// NOTE: Slots verified against the UActorComponent vtable 0x147c947a0: only 0 (implicit dtor 0x14532b5b0), 118 and 121 differ.
// NOTE: The class is byte-identical to UReactiveHitManagerComponent: ctor, ictor 0x14532a900, dtor and vtable 0x1484fc710 are all
// NOTE:   ICF-folded between the two. No UFUNCTIONs. Components are added/removed by UHUDIndicatorComponent (BeginPlay / 0x145404550).
// NOTE: Tick manually ticks every registered UHUDIndicatorComponent whose own tick is disabled and whose bSubsystemTickEnabled is set.
#include "UHUDIndicatorManagerComponent.h"
#include "UHUDIndicatorComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UActorComponent) == 0xA8, "UActorComponent shipping size 0xA8");
static_assert(STRUCT_OFFSET(UHUDIndicatorManagerComponent, Components) == 0xA8, "shipping +0xA8");
static_assert(sizeof(UHUDIndicatorManagerComponent) == 0xB8, "UHUDIndicatorManagerComponent shipping size 0xB8");
#endif

// 0x1453d82c0: default ctor (FObjectInitializer::Get()). `or byte [this+0x42], 2` = PrimaryComponentTick.bCanEverTick; then
// 0x143729730(this, 5), which stores byte +0x40 (PrimaryComponentTick.TickGroup) = UActorComponent::SetTickGroup(TG_PostUpdateWork).
UHUDIndicatorManagerComponent::UHUDIndicatorManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetTickGroup(TG_PostUpdateWork);
}

// slot 118, 0x1446cc040: jmp UActorComponent::BeginPlay 0x143709dd0
void UHUDIndicatorManagerComponent::BeginPlay()
{
	Super::BeginPlay();
}

// slot 121, 0x1453fd290. Components.Num() and the data pointer are re-read every iteration; no IsValid, only the null check.
// Child calls: vtable +0x3E8 (slot 125 IsComponentTickEnabled), byte +0xA8 (bSubsystemTickEnabled), vtable +0x3C8 (slot 121
// TickComponent) with TickType 0 and the child's own PrimaryComponentTick (+0x38).
void UHUDIndicatorManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	for (int32 Index = 0; Index < Components.Num(); ++Index)
	{
		UHUDIndicatorComponent* Component = Components[Index];
		if (Component && !Component->IsComponentTickEnabled() && Component->bSubsystemTickEnabled)
		{
			Component->TickComponent(DeltaTime, LEVELTICK_TimeOnly, &Component->PrimaryComponentTick);
		}
	}
}
