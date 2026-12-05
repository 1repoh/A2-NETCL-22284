// @reconstructed
// NOTE: done: ctor, InitializeComponent, BeginPlay, EndPlay, TickComponent (no native UFUNCTIONs), GetEntityView 0x145425a80,
// NOTE:   HasValidMassHandle 0x14542ce10 (entity #1, pedis-verified).
// NOTE: left: SpawnRenderer (0x145441ed0) not decompiled (IDA offline). Mass calls were named from usage:
// NOTE:   sub_1448dd970 = FMassEntityConfig::GetOrCreateEntityTemplate, sub_144e5db80 = create entity from template,
// NOTE:   sub_144e5d970 = destroy entity, sub_144754da0 = FMassEntityView::GetFragmentDataPtr(UScriptStruct). Verify when IDA is back.
#include "UA2Entity.h"
#include "UA2EntityRenderer.h"
#include "MassEntitySubsystem.h"
#include "MassEntityView.h"
#include "MassEntityConfigAsset.h"
#include "Engine/World.h"

UA2Entity::UA2Entity()
{
	PrimaryComponentTick.bCanEverTick = true;
	bWantsInitializeComponent = true;
	bAutoSpawnRenderer = true;
	autoCopyTransformToRenderer = true;
	SetIsReplicatedByDefault(true); // sub_143728090(this, true)
}

void UA2Entity::InitializeComponent()
{
	Super::InitializeComponent();
	if (MassConfig == nullptr)
	{
		return;
	}
	UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (EntitySubsystem == nullptr)
	{
		return;
	}
	const FMassEntityTemplate& Template = MassConfig->GetConfig().GetOrCreateEntityTemplate(*GetWorld());
	FMassEntityManager& EntityManager = EntitySubsystem->GetMutableEntityManager();
	// TODO(ida 0x144e5db80): exact creation call on the subsystem
	MassHandle = EntityManager.CreateEntity(Template.GetArchetype(), Template.GetSharedFragmentValues());
	FMassEntityView View(EntityManager, MassHandle);
	if (FA2EntityFragment* Fragment = View.GetFragmentDataPtr<FA2EntityFragment>())
	{
		Fragment->EntityComp = this;
	}
}

void UA2Entity::BeginPlay()
{
	Super::BeginPlay();
	if (bAutoSpawnRenderer)
	{
		SpawnRenderer();
	}
}

void UA2Entity::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (MassHandle.IsSet())
	{
		if (UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>())
		{
			EntitySubsystem->GetMutableEntityManager().DestroyEntity(MassHandle); // TODO(ida 0x144e5d970)
			MassHandle = FMassEntityHandle();
		}
	}
	if (renderer && renderer->GetOwner())
	{
		GetWorld()->DestroyActor(renderer->GetOwner());
		renderer = nullptr;
	}
}

void UA2Entity::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (autoCopyTransformToRenderer && renderer)
	{
		renderer->GetOwner()->SetActorTransform(GetOwner()->GetActorTransform());
	}
}

// shipping 0x145425a80 (pedis): World = cached WorldPrivate (+0xA0) or GetWorld_Uncached 0x14371bbd0 (inlined GetWorld), subsystem
// 0x144e5d860 (world unchecked); subsystem && Index (+0xC8) != 0 && SerialNumber (+0xCC) != 0 (inlined IsSet) -> GetEntityManager
// 0x144e5d990 + FMassEntityView ctor 0x144740130; otherwise a default view (0x145425aeb: zeroed, +0x10 = INDEX_NONE).
FMassEntityView UA2Entity::GetEntityView() const
{
	UMassEntitySubsystem* MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (MassSubsystem && MassHandle.IsSet())
	{
		return FMassEntityView(MassSubsystem->GetEntityManager(), MassHandle);
	}
	return FMassEntityView();
}

// shipping 0x14542ce10 (pedis): cmp [rcx+0xC8],0 / cmp [rcx+0xCC],0 -> FMassEntityHandle::IsSet.
bool UA2Entity::HasValidMassHandle() const
{
	return MassHandle.IsSet();
}

void UA2Entity::SpawnRenderer()
{
	// TODO(ida 0x145441ed0)
}
