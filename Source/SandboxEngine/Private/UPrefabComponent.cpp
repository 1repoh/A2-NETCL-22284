// @reconstructed
// NOTE: done: ctor (subobjects), GetLifetimeReplicatedProps, BeginDestroy, BeginPlay/EndPlay/TickComponent, BeginComponent,
// NOTE:   BP_SetEditorRelative{Position,Rotation,Scale} (dispatch to ISelectableTransform virtuals, see TODO).
// NOTE: left: BP_SetEditorAbsolute{Position,Rotation} helpers (0x1446F8660 / 0x1446F8970), the native Luau transform-table write in
// NOTE:   BP_SetEditorAbsoluteScale, EndPlay helper 0x1446FCED0, ISelectableTransform virtual names (interface slots 17/18/19).
// NOTE: finding: GetLifetimeReplicatedProps registers only NetworkGUId in shipping; isLocked is CPF_Net but never registered.
// NOTE: finding: BeginPlay/TickComponent are plain Super tail calls (shared jump thunks with ULuauBehavior).
#include "UPrefabComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "UA2Object.h"
#include "UObjectPrefabDefinitionSettings.h"
#include "ULE_ComponentGenerator.h"

// ctor 0x1446c0470 (forwards its FObjectInitializer)
UPrefabComponent::UPrefabComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bShouldTickWhenVisible = false;
	// TODO(ida 0x1446c0470): shipping clears bit 1 of UActorComponent byte +0x42 and sets native bools at +0x410 (true) / +0x430 (false);
	// it also constructs a native Luau ref at +0x3A0 (0x14469A700) and sets +0x394/+0x398/+0x39C to -1.
	A2Object = CreateDefaultSubobject<UA2Object>(TEXT("A2Object"));
	Settings = CreateDefaultSubobject<UObjectPrefabDefinitionSettings>(TEXT("Default Settings"));
}

void UPrefabComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UPrefabComponent, NetworkGUId);
}

// slot 22, 0x1446cb1c0
void UPrefabComponent::BeginDestroy()
{
	for (AActor* SubActor : subActors)
	{
		SubActor->Destroy(false);
	}
	Super::BeginDestroy();
}

// slot 118 (0x1446cc040, shared jump thunk)
void UPrefabComponent::BeginPlay()
{
	Super::BeginPlay();
}

// slot 119, 0x1446d29c0
void UPrefabComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// TODO(ida 0x1446FCED0): native cleanup helper on this (no args)
}

// slot 121 (0x142f44ce0, jump thunk)
void UPrefabComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// native thunk 0x1446a5700
// impl 0x1446cae90
ULE_ComponentGenerator* UPrefabComponent::BeginComponent(FName ComponentName)
{
	// TODO(ida 0x1412CF6A0 / 0x1446B44E0): outer resolved from `this` through a folded helper; NewObject<ULE_ComponentGenerator>(this) assumed.
	ULE_ComponentGenerator* Generator = NewObject<ULE_ComponentGenerator>(this);
	Generator->PrefabComponent = this;
	Generator->ComponentName = ComponentName;
	ComponentGenerators.Add(Generator);
	return Generator;
}

// native thunk 0x1446a53a0
// impl 0x1446cace0
void UPrefabComponent::BP_SetEditorAbsolutePosition(const FVector& position)
{
	// TODO(ida 0x1446F8660): this->SetEditorAbsolutePosition(FVector copy of position) (native helper)
}

// native thunk 0x1446a5430
// impl 0x1446cad10 (tail jump)
void UPrefabComponent::BP_SetEditorAbsoluteRotation(const FQuat& rotator)
{
	// TODO(ida 0x1446F8970): this->SetEditorAbsoluteRotation(rotator) (native helper)
}

// native thunk 0x1446a54c0
// impl 0x1446cad20
void UPrefabComponent::BP_SetEditorAbsoluteScale(const FVector& scale)
{
	bEditorScaleOverridden = true;
	// TODO(ida 0x1446B5780): shipping, between the flag and the actor call (mc helper #44 identified the data, NetworkedObjectPrefab.h):
	//   FNetworkedObjectPrefabData Copy(*GetPrefabNode(<+0x3A0 FNetVarRef>.Id)->GetData()); // 0x1447236C0, copy ctor 0x1446BEBC0
	//   Copy.Scale = scale;                                                                  // data +0x60
	//   0x1446B5780(&<+0x3A0 FNetVarRef>, Copy);   // writes the data back into the node's children (writer not modelled)
	//   ... after SetActorScale3D: Copy.~FNetworkedObjectPrefabData() (0x1446C1C40).
	// Blocked on: the +0x3A0 FNetVarRef member (ctor 0x14469A700, not declared; same as ULuauBehavior slot 193), the data copy/dtor
	// (container element types, see the TODOs in NetworkedObjectPrefab.h) and the writer 0x1446B5780.
	actor->SetActorScale3D(scale); // sub_14351B380
}

// native thunk 0x1446a5550
// impl 0x1446cae10
void UPrefabComponent::BP_SetEditorRelativePosition(const FVector& position)
{
	// TODO(vtable slot 17, ISelectableTransform +0x88): this->ISelectableTransform::<SetRelativePosition>(position)
}

// native thunk 0x1446a55e0
// impl 0x1446cae50
void UPrefabComponent::BP_SetEditorRelativeRotation(const FQuat& rotator)
{
	// TODO(vtable slot 19, ISelectableTransform +0x98): this->ISelectableTransform::<SetRelativeRotation>(rotator)
}

// native thunk 0x1446a5670
// impl 0x1446cae70
void UPrefabComponent::BP_SetEditorRelativeScale(const FVector& scale)
{
	// TODO(vtable slot 18, ISelectableTransform +0x90): this->ISelectableTransform::<SetRelativeScale>(scale)
}
