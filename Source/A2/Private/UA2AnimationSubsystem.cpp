// @reconstructed
// NOTE: done: SetPuppetMode, ShouldCreateSubsystem (slot 87), Initialize (88), Deinitialize (89), GetStatId (trivial), Tick (clamp only).
// NOTE: done (anim helper #1): native manager FA2AnimationSubsystemImpl (+0x40, 0x230 B, layout asserted) with ctor 0x14535c7f0,
// NOTE:   AllocateInstance 0x1453764f0, FindDataAssetIndex 0x145370050, InitInstanceState 0x145362100; subsystem API RegisterInstance
// NOTE:   0x145376800, UnregisterInstance 0x14537c9d0 (attachment loop TODO), SetAnimationInputs 0x14537d3c0, SetInstanceVectors
// NOTE:   0x145378d80, SetInstanceFlags 0x145379110, GetInstanceAnimationData 0x145370bc0.
// NOTE: vtable: the primary vtable has 95 slots; "slots 95..103" in the virtuals decomp are the FTickableGameObject sub-vtable at
// NOTE:   +0x30 (Tick 0x14537c630, engine GetTickableTickType/IsTickable/IsAllowedToTick, GetStatId 0x140fb5b60, dtor thunk,
// NOTE:   IsTickableWhenPaused/InEditor=false, GetTickableGameObjectWorld). Only Tick and GetStatId are game overrides.
// NOTE: left: post-init 0x1453650a0 (fills DataAssetRecords/BakedData from ReferencedDataAssets), manager Tick 0x145378380,
// NOTE:   GatherComponents 0x14536f8f0, BakedData element dtor 0x145360e90.
// NOTE: (mc helper #46) done: AttachToSocket 0x1453623c0, DetachFromSocket 0x14536afa0, the attachment loop of UnregisterInstance
// NOTE:   (0x14537ca60), FA2AnimAttachment non-reflected layout (A2Types.h), AttachedComponents = TMap<USceneComponent*, int32>,
// NOTE:   baked-data socket table +0xC10 (the former NumC18 is its Num).
#include "UA2AnimationSubsystem.h"
#include "APlayerRenderer.h"
#include "Animation/Skeleton.h"
#include "Engine/SkinnedAsset.h"
#include "Engine/World.h"
#include "Components/SceneComponent.h"

static_assert(STRUCT_OFFSET(FA2AnimAttachment, SocketIndex) == 0x02, "FA2AnimAttachment +0x02 (0x1453623c0)");
static_assert(STRUCT_OFFSET(FA2AnimAttachment, LocalTransform) == 0x10, "FA2AnimAttachment +0x10 (0x1453623c0)");
static_assert(STRUCT_OFFSET(FA2AnimAttachment, Component) == 0x90, "FA2AnimAttachment reflected +0x90");
static_assert(sizeof(FA2AnimAttachment) == 0xA0, "FA2AnimAttachment shipping size 0xA0 (stride 160)");
static_assert(sizeof(TSetElement<TPair<USceneComponent*, int32>>) == 24, "AttachedComponents pair stride 24 (0x14536afa0)");

// ---- Layout (shipping offsets; the class is plain C++, so these hold in every configuration).
static_assert(sizeof(FA2AnimationSubsystemImpl) == 0x230, "FA2AnimationSubsystemImpl is 0x230 (Malloc in 0x1453736e0)");
static_assert(alignof(FA2AnimationSubsystemImpl) == 16, "FA2AnimationSubsystemImpl is allocated with alignment 16");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, FreeInstanceIds) == 0x008, "Impl +0x008");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceOwners) == 0x018, "Impl +0x018");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceUnknown28) == 0x028, "Impl +0x028");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceDataAssetIndices) == 0x038, "Impl +0x038");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceFlags) == 0x048, "Impl +0x048");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, FreeAttachmentIndices) == 0x058, "Impl +0x058");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, AttachedComponents) == 0x068, "Impl +0x068");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Unknown0B8) == 0x0B8, "Impl +0x0B8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceInputs) == 0x0C0, "Impl +0x0C0");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, FirstPersonInstanceId) == 0x0D0, "Impl +0x0D0");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Unknown0D4) == 0x0D4, "Impl +0x0D4");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Unknown0E4) == 0x0E4, "Impl +0x0E4");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceVectors) == 0x118, "Impl +0x118");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, DataAssetRecords) == 0x128, "Impl +0x128");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, BakedData) == 0x138, "Impl +0x138");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceAnimationData) == 0x148, "Impl +0x148");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceUnknown158) == 0x158, "Impl +0x158");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Unknown168) == 0x168, "Impl +0x168");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Unknown178) == 0x178, "Impl +0x178");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceUnknown188) == 0x188, "Impl +0x188");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceUnknown198) == 0x198, "Impl +0x198");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceUnknown1A8) == 0x1A8, "Impl +0x1A8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Unknown1B8) == 0x1B8, "Impl +0x1B8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Unknown1C8) == 0x1C8, "Impl +0x1C8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceStates0) == 0x1D8, "Impl +0x1D8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceStates1) == 0x1E8, "Impl +0x1E8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceTransforms) == 0x1F8, "Impl +0x1F8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Unknown208) == 0x208, "Impl +0x208");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Unknown218) == 0x218, "Impl +0x218");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, bUnknown228) == 0x228, "Impl +0x228");
// The manager pointer sits right after UTickableWorldSubsystem (shipping Tick thunk 0x14537c630: FTickableGameObject +0x30, then +0x10).
// Editor builds: UObjectBase::NamePrivate is a 0xC-byte case-preserving FName, so UObject is 0x30 there and everything shifts by 8.
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2AnimationSubsystem, AnimationManager) == 0x40, "UA2AnimationSubsystem::AnimationManager +0x40");
static_assert(STRUCT_OFFSET(UA2AnimationSubsystem, ReferencedDataAssets) == 0x48, "UA2AnimationSubsystem::ReferencedDataAssets +0x48");
#elif WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UObject) == 0x30, "editor UObject is 0x30 (12-byte FName)");
static_assert(STRUCT_OFFSET(UA2AnimationSubsystem, AnimationManager) == 0x48, "editor: shipping +0x40 shifted by the 8-byte UObject delta");
static_assert(STRUCT_OFFSET(UA2AnimationSubsystem, ReferencedDataAssets) == 0x50, "editor: shipping +0x48 shifted by 8");
#endif

// ---- FA2AnimationSubsystemImpl

// 0x14535c7f0. Member initialisers are the inlined zero stores (TSet ctor: +0x94 = 0x80, +0x98 = -1; +0xB8 = 1; +0x228 = 1).
FA2AnimationSubsystemImpl::FA2AnimationSubsystemImpl(UA2AnimationSubsystem* InSubsystem)
	: Subsystem(InSubsystem)
{
	InstanceInputs.SetNumZeroed(MaxInstances);   // 0x200 * 0xF0 = 0x1E000 memset
	InstanceVectors.SetNumZeroed(MaxInstances);
	for (int32 Id = MaxInstances - 1; Id >= 0; --Id)
	{
		FreeInstanceIds.Add(Id);
	}
	InstanceOwners.SetNumZeroed(MaxInstances);
	InstanceUnknown28.SetNumZeroed(MaxInstances);
	InstanceDataAssetIndices.SetNumUninitialized(MaxInstances);
	for (int32 i = 0; i < InstanceDataAssetIndices.Num(); ++i)
	{
		InstanceDataAssetIndices[i] = -1;
	}
	InstanceFlags.SetNumZeroed(MaxInstances);
	InstanceAnimationData.SetNumZeroed(MaxInstances);
	InstanceUnknown158.SetNumZeroed(MaxInstances);
	for (int32 Id = 0; Id < MaxInstances; ++Id)
	{
		InstanceAnimationData[Id].SetNumZeroed(MaxBones);
		InstanceUnknown158[Id].SetNumZeroed(MaxBones);
	}
	InstanceUnknown188.SetNumZeroed(MaxInstances);
	InstanceUnknown198.SetNumZeroed(MaxInstances);
	Unknown168.SetNumZeroed(MaxInstances);
	Unknown178.SetNumZeroed(MaxInstances);
	Unknown1B8.SetNumZeroed(MaxInstances);
	Unknown1C8.SetNumZeroed(MaxInstances);
	InstanceStates0.SetNum(MaxInstances);
	InstanceStates1.SetNum(MaxInstances);
	InstanceTransforms.SetNumZeroed(MaxInstances);
	for (int32 Id = 0; Id < MaxInstances; ++Id)
	{
		InstanceTransforms[Id].SetNum(MaxBones); // FTransform3f default = identity (constants 0x147362c30/c10/c50)
	}
	Unknown208.SetNumZeroed(MaxInstances);
	FirstPersonInstanceId = -1;
}

// 0x1453764f0
int32 FA2AnimationSubsystemImpl::AllocateInstance(UObject* Owner, FName DataAssetName, bool bInUnknown28, bool bFirstPerson)
{
	if (FreeInstanceIds.Num() == 0)
	{
		return -1;
	}
	const int32 Id = FreeInstanceIds.Pop();
	InstanceOwners[Id] = Owner;
	InstanceUnknown28[Id] = bInUnknown28;
	const int32 AssetIndex = FindDataAssetIndex(Owner, DataAssetName);
	InstanceDataAssetIndices[Id] = AssetIndex;
	InstanceFlags[Id] = 0xFF;
	FMemory::Memzero(&InstanceInputs[Id], sizeof(FA2AnimationInputs));
	FMemory::Memzero(&InstanceVectors[Id], sizeof(FA2AnimInstanceVectors));
	if (bFirstPerson)
	{
		FMemory::Memzero(Unknown0D4, sizeof(Unknown0D4));
		FirstPersonInstanceId = Id;
	}

	// Shipping indexes with AssetIndex unchecked (a -1 from FindDataAssetIndex reads before the array).
	FA2AnimBakedData& Baked = BakedData[DataAssetRecords[AssetIndex].BakedDataIndex];
	InitInstanceState(Baked.Set0, InstanceStates0[Id]);
	InitInstanceState(Baked.Set1, InstanceStates1[Id]);
	InstanceUnknown188[Id].SetNumZeroed(Baked.Sockets.Num());
	InstanceUnknown198[Id].SetNumZeroed(Baked.Sockets.Num());
	if (InstanceUnknown1A8.Num() <= Id)
	{
		InstanceUnknown1A8.SetNumZeroed(Id + 1);
	}
	InstanceUnknown1A8[Id].SetNumZeroed(Baked.Sockets.Num());
	return Id;
}

// 0x145370050 (this = &DataAssetRecords in shipping). LogTemp (0x1496d89f8), Error; records 0x1485526c8 (Impl.cpp:323), 0x1485527b0 (:341).
// Owner is cast to APlayerRenderer (StaticClass 0x145332cf0) and its CurrentSkinnedMesh (+0x968) -> GetSkeleton() (vtable +0x410) is
// read without a null check on the cast result.
int32 FA2AnimationSubsystemImpl::FindDataAssetIndex(UObject* Owner, FName DataAssetName) const
{
	if (!DataAssetName.IsNone())
	{
		for (int32 i = 0; i < DataAssetRecords.Num(); ++i)
		{
			if (DataAssetRecords[i].DataAssetName == DataAssetName)
			{
				return i;
			}
		}
		if (Owner != nullptr)
		{
			USkeleton* Skeleton = Cast<APlayerRenderer>(Owner)->CurrentSkinnedMesh->GetSkeleton();
			UE_LOG(LogTemp, Error, TEXT("Animation data asset %s for skeleton %s not found"), *DataAssetName.ToString(), *Skeleton->GetName());
		}
		return -1;
	}

	USkeleton* Skeleton = Cast<APlayerRenderer>(Owner)->CurrentSkinnedMesh->GetSkeleton();
	for (int32 i = 0; i < DataAssetRecords.Num(); ++i)
	{
		if (DataAssetRecords[i].SkeletonName == Skeleton->GetFName())
		{
			return i;
		}
	}
	UE_LOG(LogTemp, Error, TEXT("Animation data asset for skeleton %s not found"), *Skeleton->GetName());
	return -1;
}

// 0x145362100 (member of the baked set in shipping: this = Set).
void FA2AnimationSubsystemImpl::InitInstanceState(const FA2AnimBakedSet& Set, FA2AnimInstanceState& State)
{
	State.Transforms.SetNumZeroed(Set.Unknown1C8.Num());
	State.bInitialized = true;
	State.Layers.SetNumZeroed(Set.Layers.Num());
	for (int32 i = 0; i < Set.Layers.Num(); ++i)
	{
		State.Layers[i].Transforms.SetNumZeroed(Set.Layers[i].Unknown40.Num());
	}
}

// ---- UA2AnimationSubsystem

// slot 87, 0x145379a30
bool UA2AnimationSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	UWorld* World = Cast<UWorld>(Outer);
	if (World->IsGameWorld())
	{
		return Super::ShouldCreateSubsystem(Outer);
	}
	return false;
}

// slot 88, 0x1453736e0
void UA2AnimationSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	AnimationManager = new FA2AnimationSubsystemImpl(this); // FMemory::Malloc(0x230, 16) + ctor 0x14535c7f0
	// TODO(ida 0x1453650a0): tail call on this (post-init; presumably loads ReferencedDataAssets into DataAssetRecords/BakedData).
}

// slot 89, 0x14536af60 (no Super call and no reset of the pointer in shipping)
void UA2AnimationSubsystem::Deinitialize()
{
	if (GetWorld()->IsGameWorld())
	{
		delete AnimationManager; // dtor 0x145361280 + FMemory::Free
	}
}

// FTickableGameObject sub-vtable, 0x14537c630
void UA2AnimationSubsystem::Tick(float DeltaTime)
{
	const float ClampedDeltaTime = FMath::Min(DeltaTime, 0.1f); // minss with 0x147366dec (0.1f)
	// TODO(ida 0x145378380): AnimationManager->Tick(ClampedDeltaTime) (no null check in shipping). Not reconstructed.
	(void)ClampedDeltaTime;
}

// FTickableGameObject sub-vtable, 0x140fb5b60 (empty TStatId in shipping)
TStatId UA2AnimationSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UA2AnimationSubsystem, STATGROUP_Tickables);
}

// native thunk 0x1452deac0, impl 0x14536f8f0
void UA2AnimationSubsystem::GatherComponents()
{
	// TODO(ida 0x14536f8f0): copies the manager's registered-component pointer array, then for every still-valid slot whose
	// pointer is unchanged removes it from the manager's sparse array (free-list push, clears its 160-byte entries and their
	// handles via 0x141114ca0). Not reconstructed.
}

// native thunk 0x1452df7b0 (inlined)
void UA2AnimationSubsystem::SetPuppetMode(bool bDoPuppetMode)
{
	bPuppetMode = bDoPuppetMode;
}

// 0x145376800
int32 UA2AnimationSubsystem::RegisterInstance(UObject* Owner, FName DataAssetName, bool bFirstPerson)
{
	return AnimationManager->AllocateInstance(Owner, DataAssetName, false, bFirstPerson);
}

// 0x14537c9d0 (manager part inlined)
void UA2AnimationSubsystem::UnregisterInstance(int32 InstanceId, UObject* Owner)
{
	FA2AnimationSubsystemImpl* Impl = AnimationManager;
	if (Impl->InstanceOwners[InstanceId] != Owner)
	{
		return;
	}
	Impl->FreeInstanceIds.Add(InstanceId);
	Impl->InstanceOwners[InstanceId] = nullptr;
	Impl->InstanceUnknown28[InstanceId] = 0;
	Impl->InstanceDataAssetIndices[InstanceId] = -1;
	if (Impl->FirstPersonInstanceId == InstanceId)
	{
		Impl->FirstPersonInstanceId = -1;
	}
	// 0x14537ca60..0x14537cb8f (mc helper #46): release every attachment of this instance (Num re-read through Impl->Subsystem each pass).
	for (int32 Index = 0; Index < Impl->Subsystem->Attachments.Num(); ++Index)
	{
		if (Impl->Subsystem->Attachments[Index].InstanceId == InstanceId) // movsx word +0x00
		{
			Impl->FreeAttachmentIndices.Add(Index);
			Impl->AttachedComponents.Remove(Impl->Subsystem->Attachments[Index].Component); // 0x141114ca0
			Impl->Subsystem->Attachments[Index] = FA2AnimAttachment(); // {dword -1, zeros}
		}
	}
}

// 0x14537d3c0. The 0xF0 bytes are staged on the stack, then copied to the slot. Owner (r8) is not read.
void UA2AnimationSubsystem::SetAnimationInputs(int32 InstanceId, UObject* Owner, const FA2AnimationInputs& Inputs)
{
	AnimationManager->InstanceInputs[InstanceId] = Inputs;
}

// 0x145378d80. Owner (r8) is not read.
void UA2AnimationSubsystem::SetInstanceVectors(int32 InstanceId, UObject* Owner, const FVector3f& A, const FVector3f& B, bool bSetB)
{
	FA2AnimationSubsystemImpl* Impl = AnimationManager;
	Impl->InstanceVectors[InstanceId].Vector0 = A;
	if (bSetB)
	{
		Impl->InstanceVectors[InstanceId].Vector1 = B;
	}
}

// 0x145379110
void UA2AnimationSubsystem::SetInstanceFlags(int32 InstanceId, int32 Flags)
{
	AnimationManager->InstanceFlags[InstanceId] = Flags;
}

// 0x145370bc0
TArray<FA2AnimBlock64>* UA2AnimationSubsystem::GetInstanceAnimationData(int32 InstanceId)
{
	return &AnimationManager->InstanceAnimationData[InstanceId];
}

// 0x1453623c0 (mc helper #46). Callers include APlayerRenderer 0x145416360 (ball sockets, FMatrix::Identity 0x1494bc450).
void UA2AnimationSubsystem::AttachToSocket(int32 InstanceId, FName SocketName, const FMatrix& LocalTransform, USceneComponent* Component)
{
	FA2AnimationSubsystemImpl* Impl = AnimationManager; // +0x40
	int32 AttachmentIndex;
	if (Impl->FreeAttachmentIndices.Num() == 0)
	{
		AttachmentIndex = Impl->Subsystem->Attachments.AddDefaulted(); // growth 0x14303d570; default ctor = dword -1 at +0x00, +0x90 = 0
	}
	else
	{
		AttachmentIndex = Impl->FreeAttachmentIndices.Pop(); // shrink 0x140fccc90
	}
	FA2AnimAttachment& Attachment = Impl->Subsystem->Attachments[AttachmentIndex];
	Attachment.InstanceId = (int16)InstanceId;
	const FA2AnimBakedData& Baked = Impl->BakedData[Impl->DataAssetRecords[Impl->InstanceDataAssetIndices[InstanceId]].BakedDataIndex];
	Attachment.SocketIndex = (int16)Baked.Sockets.IndexOfByPredicate([&SocketName](const FA2AnimSocketRecord& Socket)
	{
		return Socket.SocketName == SocketName;
	});
	Attachment.LocalTransform = LocalTransform;
	Attachment.Component = Component;
	Impl->AttachedComponents.Add(Component, AttachmentIndex); // Emplace 0x1413685e0
}

// 0x14536afa0 (mc helper #46). InstanceId (edx) and SocketName (r8) are not read. The map lookup result is used unchecked.
void UA2AnimationSubsystem::DetachFromSocket(int32 InstanceId, FName SocketName, USceneComponent* Component)
{
	FA2AnimationSubsystemImpl* Impl = AnimationManager;
	const int32 AttachmentIndex = Impl->AttachedComponents.FindChecked(Component);
	Impl->FreeAttachmentIndices.Add(AttachmentIndex); // growth 0x140fcc4f0
	Impl->Subsystem->Attachments[AttachmentIndex] = FA2AnimAttachment(); // {dword -1, zeros} (value-initialised temporary)
	Impl->AttachedComponents.Remove(Component); // 0x141114ca0
}
