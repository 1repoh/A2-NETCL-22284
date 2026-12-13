// @reconstructed
// NOTE: done: SetPuppetMode, ShouldCreateSubsystem (slot 87), Initialize (88), Deinitialize (89), GetStatId (trivial), Tick (clamp only).
// NOTE: done (anim helper #1): native manager FA2AnimationSubsystemImpl (+0x40, 0x230 B, layout asserted) with ctor 0x14535c7f0,
// NOTE:   AllocateInstance 0x1453764f0, FindDataAssetIndex 0x145370050, InitInstanceState 0x145362100; subsystem API RegisterInstance
// NOTE:   0x145376800, UnregisterInstance 0x14537c9d0, SetAnimationInputs 0x14537d3c0, SetInstanceVectors
// NOTE:   0x145378d80, SetInstanceFlags 0x145379110, GetInstanceAnimationData 0x145370bc0.
// NOTE: vtable: the primary vtable has 95 slots; "slots 95..103" in the virtuals decomp are the FTickableGameObject sub-vtable at
// NOTE:   +0x30 (Tick 0x14537c630, engine GetTickableTickType/IsTickable/IsAllowedToTick, GetStatId 0x140fb5b60, dtor thunk,
// NOTE:   IsTickableWhenPaused/InEditor=false, GetTickableGameObjectWorld). Only Tick and GetStatId are game overrides.
// NOTE: done: post-init LoadDataAssets 0x1453650a0 + BakedData ctor 0x14535ea30 + bake step 1 (BakeSkeleton 0x145367380, BakeSockets
// NOTE:   0x145367b50, BakeSocketBone 0x145367560), bake step 2 BakeBoneLists 0x145364f40 (+ BakeSwayBones 0x145368270, BakeFingerLists 0x1453655d0 /
// NOTE:   0x145369160), bake step 3 BakePoses 0x145366d30 (base poses, BakeArm 0x145364ae0, look + hand pose sets), and the
// NOTE:   manager Tick 0x145378380 skeleton: BuildBatches 0x145368810, UpdateRootRotations 0x145365900, base-pose reset, ToComponentSpace
// NOTE:   0x145369f80, attachments via UpdateSocket 0x14537d850; all pose stages (body facing 0x145369340, head 0x14536db20, sway
// NOTE:   0x14536d150, pogo 0x14536cae0, arms 0x14536c8b0, hands 0x14537cf20 / 0x14537d0a0 / 0x14536d740) and GatherComponents 0x14536f8f0.
// NOTE: (mc helper #46) done: AttachToSocket 0x1453623c0, DetachFromSocket 0x14536afa0, the attachment loop of UnregisterInstance
// NOTE:   (0x14537ca60), FA2AnimAttachment non-reflected layout (A2Types.h), AttachedComponents = TMap<USceneComponent*, int32>,
// NOTE:   baked-data socket table +0xC10 (the former NumC18 is its Num).
#include "UA2AnimationSubsystem.h"
#include "APlayerRenderer.h"
#include "Animation/Skeleton.h"
#include "Engine/SkinnedAsset.h"
#include "Engine/SkeletalMeshSocket.h"
#include "Engine/AssetManager.h"
#include "Algo/Reverse.h"
#include "Animation/PoseAsset.h"
#include "Animation/AnimationPoseData.h"
#include "Animation/AttributesRuntime.h"
#include "BonePose.h"
#include "BoneContainer.h"
#include "UA2AnimationSubsystemDataAsset.h"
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
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, FrameCounter) == 0x0B8, "Impl +0x0B8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceInputs) == 0x0C0, "Impl +0x0C0");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, FirstPersonInstanceId) == 0x0D0, "Impl +0x0D0");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, FirstPersonHandInputs) == 0x0D4, "Impl +0x0D4");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, HandSprings) == 0x0E4, "Impl +0x0E4");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceVectors) == 0x118, "Impl +0x118");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, DataAssetRecords) == 0x128, "Impl +0x128");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, BakedData) == 0x138, "Impl +0x138");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceAnimationData) == 0x148, "Impl +0x148");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceLocalPose) == 0x158, "Impl +0x158");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceRootRotation) == 0x168, "Impl +0x168");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceRootRotationInverse) == 0x178, "Impl +0x178");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceSocketWorld) == 0x188, "Impl +0x188");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceSocketComponent) == 0x198, "Impl +0x198");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceSocketFrame) == 0x1A8, "Impl +0x1A8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceLookAmount) == 0x1B8, "Impl +0x1B8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceSmoothedVelocity) == 0x1C8, "Impl +0x1C8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceStates0) == 0x1D8, "Impl +0x1D8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceStates1) == 0x1E8, "Impl +0x1E8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstanceTransforms) == 0x1F8, "Impl +0x1F8");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, InstancePogoCompression) == 0x208, "Impl +0x208");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, Batches) == 0x218, "Impl +0x218");
static_assert(STRUCT_OFFSET(FA2AnimationSubsystemImpl, bBakeSucceeded) == 0x228, "Impl +0x228");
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
	InstanceLocalPose.SetNumZeroed(MaxInstances);
	for (int32 Id = 0; Id < MaxInstances; ++Id)
	{
		InstanceAnimationData[Id].SetNumZeroed(MaxBones);
		InstanceLocalPose[Id].SetNumZeroed(MaxBones);
	}
	InstanceSocketWorld.SetNumZeroed(MaxInstances);
	InstanceSocketComponent.SetNumZeroed(MaxInstances);
	InstanceRootRotation.SetNumZeroed(MaxInstances);
	InstanceRootRotationInverse.SetNumZeroed(MaxInstances);
	InstanceLookAmount.SetNumZeroed(MaxInstances);
	InstanceSmoothedVelocity.SetNumZeroed(MaxInstances);
	InstanceStates0.SetNum(MaxInstances);
	InstanceStates1.SetNum(MaxInstances);
	InstanceTransforms.SetNumZeroed(MaxInstances);
	for (int32 Id = 0; Id < MaxInstances; ++Id)
	{
		InstanceTransforms[Id].SetNum(MaxBones); // FTransform3f default = identity (constants 0x147362c30/c10/c50)
	}
	InstancePogoCompression.SetNumZeroed(MaxInstances);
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
		FMemory::Memzero(FirstPersonHandInputs, sizeof(FirstPersonHandInputs));
		FirstPersonInstanceId = Id;
	}

	// Shipping indexes with AssetIndex unchecked (a -1 from FindDataAssetIndex reads before the array).
	FA2AnimBakedData& Baked = BakedData[DataAssetRecords[AssetIndex].BakedDataIndex];
	InitInstanceState(Baked.Set0, InstanceStates0[Id]);
	InitInstanceState(Baked.Set1, InstanceStates1[Id]);
	InstanceSocketWorld[Id].SetNumZeroed(Baked.Sockets.Num());
	InstanceSocketComponent[Id].SetNumZeroed(Baked.Sockets.Num());
	if (InstanceSocketFrame.Num() <= Id)
	{
		InstanceSocketFrame.SetNumZeroed(Id + 1);
	}
	InstanceSocketFrame[Id].SetNumZeroed(Baked.Sockets.Num());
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
	// +0x1D0 = the first named pose's BoneIndices.Num() (inline storage, read without a Num check); layers: Neutral.BoneIndices (+0x48).
	State.Transforms.SetNumZeroed(Set.NamedPoses.GetData()[0].BoneIndices.Num());
	State.bInitialized = true;
	State.Layers.SetNumZeroed(Set.Layers.Num());
	for (int32 i = 0; i < Set.Layers.Num(); ++i)
	{
		State.Layers[i].Transforms.SetNumZeroed(Set.Layers[i].Neutral.BoneIndices.Num());
	}
}

// ---- FA2AnimBakedData

// 0x14535ea30. The -1 / Max stores are member initialisers (header); the ctor body is the two 64-entry matrix arrays (0x143015260).
FA2AnimBakedData::FA2AnimBakedData()
{
	// +0x28 (Num) = 64 then the allocation grows (0x143015260); +0x38 is grown to 64 the same way.
	LocalBasePose.SetNumUninitialized(FA2AnimationSubsystemImpl::MaxBones);
	ComponentBasePose.SetNumUninitialized(FA2AnimationSubsystemImpl::MaxBones);
}

// ---- Bake (post-init helpers). Skeleton = DataAsset->PlayerSkeleton (+0x30), RefSkel = Skeleton +0x48 (FinalRefBoneInfo +0x20, stride 12),
// ---- 0x142f76180 = FReferenceSkeleton::FindBoneIndex, 0x1436268d0 = USkeleton::FindSocket.

// 0x145367560
void FA2AnimationSubsystemImpl::BakeSocketBone(const USkeleton* Skeleton, FName SocketName, int32& OutBoneIndex, FMatrix44f& OutMatrix, FMatrix44f& OutInverse)
{
	if (const USkeletalMeshSocket* Socket = Skeleton->FindSocket(SocketName))
	{
		OutBoneIndex = Skeleton->GetReferenceSkeleton().FindBoneIndex(Socket->BoneName); // +0x30
		// FTransform(RelativeRotation +0x50 (FRotator::Quaternion 0x1430f9650), RelativeLocation +0x38) with unit scale, built inline as a
		// double matrix and narrowed to floats; the inverse is the float FMatrix44f::Inverse.
		OutMatrix = FMatrix44f(FTransform(Socket->RelativeRotation, Socket->RelativeLocation).ToMatrixWithScale());
		OutInverse = OutMatrix.Inverse();
	}
	else
	{
		// LogTemp (0x1496d89f8) Error, A2AnimationSubsystemImpl.cpp:1282
		UE_LOG(LogTemp, Error, TEXT("Could not find socket named %s in skeleton %s"), *SocketName.ToString(), *Skeleton->GetName());
		bBakeSucceeded = false;
	}
}

// 0x145367b50. The bone lookup is the inlined FinalNameToIndexMap find (RefSkel +0x90) = FindBoneIndex; GetSocketLocalTransform 0x143e65050
// (rotation, location and scale) is expanded inline to a double matrix and narrowed.
void FA2AnimationSubsystemImpl::BakeSockets(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked)
{
	const USkeleton* Skeleton = DataAsset->PlayerSkeleton;
	const TArray<TObjectPtr<USkeletalMeshSocket>>& SkeletonSockets = Skeleton->Sockets; // +0x190
	Baked.Sockets.Empty(SkeletonSockets.Num());
	Baked.SocketLocalMatrices.Empty(SkeletonSockets.Num());
	for (const USkeletalMeshSocket* Socket : SkeletonSockets)
	{
		FA2AnimSocketRecord& Record = Baked.Sockets.AddDefaulted_GetRef();
		Record.SocketName = Socket->SocketName; // +0x28
		Record.BoneIndex = Skeleton->GetReferenceSkeleton().FindBoneIndex(Socket->BoneName); // +0x30
		Baked.SocketLocalMatrices.Add(FMatrix44f(Socket->GetSocketLocalTransform().ToMatrixWithScale()));
	}
	BakeSocketBone(Skeleton, DataAsset->HeadSocket, Baked.HeadBoneIndex, Baked.HeadSocketMatrix, Baked.HeadSocketInverse);               // +0xF8
	BakeSocketBone(Skeleton, DataAsset->LeftHandSocket, Baked.LeftArm.HandBoneIndex, Baked.LeftArm.HandSocketMatrix, Baked.LeftArm.HandSocketInverse);    // +0x100
	BakeSocketBone(Skeleton, DataAsset->RightHandSocket, Baked.RightArm.HandBoneIndex, Baked.RightArm.HandSocketMatrix, Baked.RightArm.HandSocketInverse); // +0x108
}

// Shared tail of 0x145367380 for each arm (written out twice in shipping).
static void BakeArmBones(const FReferenceSkeleton& RefSkel, FName ShoulderBone, FName ElbowBone, FA2AnimArmData& Arm)
{
	Arm.ShoulderBoneIndex = RefSkel.FindBoneIndex(ShoulderBone);
	Arm.ElbowBoneIndex = RefSkel.FindBoneIndex(ElbowBone);
	if (Arm.ElbowBoneIndex != INDEX_NONE)
	{
		const int32 ElbowParent = RefSkel.GetParentIndex(Arm.ElbowBoneIndex);
		if (ElbowParent != INDEX_NONE && ElbowParent != Arm.ShoulderBoneIndex)
		{
			Arm.ElbowParentBoneIndex = ElbowParent;
		}
	}
	if (Arm.HandBoneIndex != INDEX_NONE)
	{
		const int32 HandParent = RefSkel.GetParentIndex(Arm.HandBoneIndex);
		if (HandParent != INDEX_NONE && HandParent != Arm.ElbowBoneIndex)
		{
			Arm.HandParentBoneIndex = HandParent;
		}
	}
}

// 0x145367380
void FA2AnimationSubsystemImpl::BakeSkeleton(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked)
{
	const FReferenceSkeleton& RefSkel = DataAsset->PlayerSkeleton->GetReferenceSkeleton();
	const int32 NumBones = RefSkel.GetNum(); // FinalRefBoneInfo.Num() (RefSkel +0x28)
	Baked.ParentIndices.SetNumZeroed(NumBones);
	for (int32 BoneIndex = 0; BoneIndex < NumBones; ++BoneIndex)
	{
		Baked.ParentIndices[BoneIndex] = RefSkel.GetParentIndex(BoneIndex);
	}
	Baked.NumBones = NumBones;
	BakeSockets(DataAsset, Baked); // 0x145367b50 (fills the hand bone indices used below)
	BakeArmBones(RefSkel, DataAsset->LeftShoulderBone, DataAsset->LeftElbowBone, Baked.LeftArm);    // +0x120 / +0x110
	BakeArmBones(RefSkel, DataAsset->RightShoulderBone, DataAsset->RightElbowBone, Baked.RightArm); // +0x128 / +0x118
}

// Chain of BoneIndex and its ancestors up to the root (FinalRefBoneInfo parents, stride 12).
static void AddBoneChainUnique(const FReferenceSkeleton& RefSkel, int32 BoneIndex, TArray<int32>& Out)
{
	for (int32 Bone = BoneIndex; Bone != INDEX_NONE; Bone = RefSkel.GetParentIndex(Bone))
	{
		Out.AddUnique(Bone);
	}
}

// 0x145368270. The name lookup is the inlined FinalNameToIndexMap find; a None name, a missing bone or an empty list clear bBakeSucceeded.
// 0x1431a12f0 = FName == TCHAR* ("Chest"); stiffness 0x3F99999A (1.2f) / 0x3F000000 (0.5f). 0x143d8c6e0 sorts the 8-byte records.
void FA2AnimationSubsystemImpl::BakeSwayBones(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked)
{
	const FReferenceSkeleton& RefSkel = DataAsset->PlayerSkeleton->GetReferenceSkeleton();
	Baked.SwayBones.Reset();
	Baked.SwayChainBones.Reset();
	if (DataAsset->SwayBones.Num() == 0 || RefSkel.FindBoneIndex(DataAsset->SwayBones[0]) == INDEX_NONE)
	{
		bBakeSucceeded = false;
		return;
	}
	for (const FName& BoneName : DataAsset->SwayBones)
	{
		const int32 BoneIndex = BoneName.IsNone() ? INDEX_NONE : RefSkel.FindBoneIndex(BoneName);
		if (BoneIndex == INDEX_NONE)
		{
			bBakeSucceeded = false;
			return;
		}
		FA2AnimSwayBone& Sway = Baked.SwayBones.AddDefaulted_GetRef();
		Sway.BoneIndex = BoneIndex;
		Sway.Stiffness = BoneName == TEXT("Chest") ? 1.2f : 0.5f;
	}
	Baked.SwayBones.Sort([](const FA2AnimSwayBone& A, const FA2AnimSwayBone& B) { return A.BoneIndex < B.BoneIndex; });
	for (const FA2AnimSwayBone& Sway : Baked.SwayBones)
	{
		AddBoneChainUnique(RefSkel, Sway.BoneIndex, Baked.SwayChainBones);
	}
	Baked.SwayChainBones.Sort(); // 0x1433c94b0
}

// 0x145364f40 (bake step 2). 0x1453647b0 builds ArmChainBones through a TSet; 0x145365770 builds HeadChainBones and adds the direct
// children of its top bone (0x1436535f0 = FReferenceSkeleton::GetDirectChildBones); both lists are sorted (0x1433c94b0).
void FA2AnimationSubsystemImpl::BakeBoneLists(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked)
{
	const USkeleton* Skeleton = DataAsset->PlayerSkeleton;
	const FReferenceSkeleton& RefSkel = Skeleton->GetReferenceSkeleton();

	// 0x1453647b0
	Baked.ArmChainBones.Reset();
	AddBoneChainUnique(RefSkel, Baked.LeftArm.HandBoneIndex, Baked.ArmChainBones);
	AddBoneChainUnique(RefSkel, Baked.RightArm.HandBoneIndex, Baked.ArmChainBones);
	Baked.ArmChainBones.Sort();

	// 0x145365770 (shipping reads the last element unchecked; the head bone is always valid once step 1 succeeded)
	Baked.HeadChainBones.Reset();
	for (int32 Bone = Baked.HeadBoneIndex; Bone != INDEX_NONE; Bone = RefSkel.GetParentIndex(Bone))
	{
		Baked.HeadChainBones.Add(Bone);
	}
	if (Baked.HeadChainBones.Num() > 0)
	{
		TArray<int32> Children;
		RefSkel.GetDirectChildBones(Baked.HeadChainBones.Last(), Children);
		for (const int32 Child : Children)
		{
			Baked.HeadChainBones.AddUnique(Child);
		}
	}
	Baked.HeadChainBones.Sort();

	BakeSwayBones(DataAsset, Baked); // 0x145368270

	// Optional pogo socket (+0x169 bEnablePogo, +0x16C PogoSocket): bone, matrices (+0xB90 / +0xBD0) and its chain, root first (0x1413294b0).
	Baked.PogoChainBones.Reset();
	if (DataAsset->bEnablePogo)
	{
		BakeSocketBone(Skeleton, DataAsset->PogoSocket, Baked.PogoBoneIndex, Baked.PogoSocketMatrix, Baked.PogoSocketInverse);
		for (int32 Bone = Baked.PogoBoneIndex; Bone != INDEX_NONE; Bone = RefSkel.GetParentIndex(Bone))
		{
			Baked.PogoChainBones.Add(Bone);
		}
		Algo::Reverse(Baked.PogoChainBones);
	}

	BakeFingerLists(DataAsset, Baked); // 0x1453655d0
}

// 0x145357570: Root, then breadth-first every child (Children[bone] lists), Root dropped unless bIncludeRoot, sorted ascending.
static void CollectBoneDescendants(TArray<int32>& Out, int32 Root, const TArray<TArray<int32, TInlineAllocator<32>>>& Children, bool bIncludeRoot)
{
	Out.Add(Root);
	for (int32 Index = 0; Index < Out.Num(); ++Index)
	{
		Out.Append(Children[Out[Index]]);
	}
	if (!bIncludeRoot)
	{
		Out.RemoveAt(0);
	}
	Out.Sort();
}

// 0x1453655d0: per-bone child lists (TInlineAllocator<32>, 136-byte records) from the reference skeleton, then 0x145369160 per arm with
// its thumb / trigger finger roots (data asset +0x130 / +0x138 left, +0x140 / +0x148 right).
void FA2AnimationSubsystemImpl::BakeFingerLists(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked)
{
	const FReferenceSkeleton& RefSkel = DataAsset->PlayerSkeleton->GetReferenceSkeleton();
	const TArray<FMeshBoneInfo>& BoneInfo = RefSkel.GetRefBoneInfo();
	TArray<TArray<int32, TInlineAllocator<32>>> Children;
	Children.SetNum(BoneInfo.Num());
	for (int32 BoneIndex = 0; BoneIndex < BoneInfo.Num(); ++BoneIndex)
	{
		if (BoneInfo[BoneIndex].ParentIndex != INDEX_NONE)
		{
			Children[BoneInfo[BoneIndex].ParentIndex].Add(BoneIndex);
		}
	}
	BakeArmFingerLists(RefSkel, Children, DataAsset->LeftHandThumbRootBone, DataAsset->LeftHandTriggerFingerRootBone, Baked.LeftArm);
	BakeArmFingerLists(RefSkel, Children, DataAsset->RightHandThumbRootBone, DataAsset->RightHandTriggerFingerRootBone, Baked.RightArm);
}

// 0x145369160: HandBones = the hand's descendants. With both finger roots named: thumb list = thumb root + descendants, trigger list =
// trigger root + descendants, grip list = every other hand bone. A missing root name clears bBakeSucceeded.
void FA2AnimationSubsystemImpl::BakeArmFingerLists(const FReferenceSkeleton& RefSkel, const TArray<TArray<int32, TInlineAllocator<32>>>& Children,
	FName ThumbRoot, FName TriggerRoot, FA2AnimArmData& Arm)
{
	if (Arm.HandBoneIndex < 0) // shipping indexes the child lists unchecked
	{
		bBakeSucceeded = false;
		return;
	}
	CollectBoneDescendants(Arm.HandBones, Arm.HandBoneIndex, Children, false); // +0xF0
	if (ThumbRoot.IsNone() || TriggerRoot.IsNone())
	{
		bBakeSucceeded = false; // +0x228
		return;
	}
	Arm.FingerBoneLists.SetNumZeroed(3); // +0x100, Num +0x130
	const int32 ThumbBone = RefSkel.FindBoneIndex(ThumbRoot);     // 0x142F76180
	const int32 TriggerBone = RefSkel.FindBoneIndex(TriggerRoot);
	if (ThumbBone == INDEX_NONE || TriggerBone == INDEX_NONE)   // shipping indexes the child lists with -1 here
	{
		bBakeSucceeded = false;
		return;
	}
	CollectBoneDescendants(Arm.FingerBoneLists[0], ThumbBone, Children, true);
	CollectBoneDescendants(Arm.FingerBoneLists[1], TriggerBone, Children, true);
	for (const int32 Bone : Arm.HandBones)
	{
		if (!Arm.FingerBoneLists[0].Contains(Bone) && !Arm.FingerBoneLists[1].Contains(Bone))
		{
			Arm.FingerBoneLists[2].Add(Bone);
		}
	}
}

// 0x14536a130 (the base pose) and the per-instance loop body of 0x145369f80: index 0 is copied as is (not Order[0]), then every later
// bone of Order is Local[b] * Out[Parent[b]] (0x14312c910 = FMatrix44f multiply).
void FA2AnimationSubsystemImpl::AccumulateComponentSpace(const TArray<int32>& ParentIndices, const FMatrix44f* Local, FMatrix44f* Out, const TArray<int32>& BoneOrder)
{
	Out[0] = Local[0];
	for (int32 OrderIndex = 1; OrderIndex < BoneOrder.Num(); ++OrderIndex)
	{
		const int32 Bone = BoneOrder[OrderIndex];
		Out[Bone] = Local[Bone] * Out[ParentIndices[Bone]];
	}
}

// 0x1453662c0. 0x1437e7950 = UPoseAsset::GetTrackNames (copied, then sorted by skeleton bone index by 0x1453588f0); the track lookup is
// the inlined FinalNameToIndexMap find (LogTemp Error, record 0x14855ea20, when a track is not in the skeleton). The evaluation is the
// engine's: FBoneContainer over FilterBones (0x1436e17e0), FCompactPose / FBlendedCurve / attributes -> FAnimationPoseData, and
// UPoseAsset::GetAnimationPose (0x143650560) with one FPoseCurve {GetPoseFNames()[0], index 0, 1.0}. 0x145366010 then narrows the compact
// pose's transforms (rotation multiplied by FQuat::Identity and normalized).
void FA2AnimationSubsystemImpl::BakePose(const USkeleton* Skeleton, UPoseAsset* PoseAsset, const TArray<int32>& FilterBones, FA2AnimPoseRecord& Record, const TCHAR* DebugName)
{
	if (PoseAsset == nullptr)
	{
		bBakeSucceeded = false;
		return;
	}
	const FReferenceSkeleton& RefSkel = Skeleton->GetReferenceSkeleton();
	TArray<FName> Tracks = PoseAsset->GetTrackNames();
	Tracks.Sort([&RefSkel](const FName& A, const FName& B) { return RefSkel.FindBoneIndex(A) < RefSkel.FindBoneIndex(B); });
	if (Record.BoneNames.Num() == 0)
	{
		Record.BoneNames.Reset();
		Record.BoneIndices.Reset();
		for (const FName& Track : Tracks)
		{
			const int32 BoneIndex = Track.IsNone() ? INDEX_NONE : RefSkel.FindBoneIndex(Track);
			if (BoneIndex == INDEX_NONE)
			{
				// A2AnimationSubsystemImpl.cpp:1142
				UE_LOG(LogTemp, Error, TEXT("A2 Animation Subsystem: Bone %s referenced by pose %s not found in skeleton %s"), *Track.ToString(), DebugName,
					*Skeleton->GetName());
			}
			if (FilterBones.Contains(BoneIndex))
			{
				Record.BoneNames.Add(Track);
				Record.BoneIndices.Add(BoneIndex);
			}
		}
	}

	// FMemMark (inlined in shipping; IDA labels the push K2_StartProfilingTimer): FCompactPose allocates from the thread's FMemStack.
	FMemMark Mark(FMemStack::Get());
	TArray<FBoneIndexType> RequiredBones;
	RequiredBones.Reserve(FilterBones.Num());
	for (const int32 BoneIndex : FilterBones)
	{
		RequiredBones.Add((FBoneIndexType)BoneIndex);
	}
	FBoneContainer BoneContainer(RequiredBones, UE::Anim::FCurveFilterSettings(), *const_cast<USkeleton*>(Skeleton));
	FCompactPose Pose;
	Pose.SetBoneContainer(&BoneContainer);
	FBlendedCurve Curve;
	Curve.InitFrom(BoneContainer);
	UE::Anim::FStackAttributeContainer Attributes;
	FAnimationPoseData PoseData(Pose, Curve, Attributes);
	FAnimExtractContext ExtractContext;
	if (PoseAsset->GetPoseFNames().Num() > 0)
	{
		ExtractContext.PoseCurves.Add(FPoseCurve(0, PoseAsset->GetPoseFNames()[0], 1.0f));
	}
	PoseAsset->GetAnimationPose(PoseData, ExtractContext);

	const TArray<FTransform, FAnimStackAllocator>& Bones = Pose.GetBones();
	Record.Transforms.SetNumUninitialized(Bones.Num());
	for (int32 Index = 0; Index < Bones.Num(); ++Index)
	{
		const FTransform& Bone = Bones[Index];
		Record.Transforms[Index] = FTransform3f(FQuat4f((FQuat::Identity * Bone.GetRotation()).GetNormalized()), FVector3f(Bone.GetTranslation()), FVector3f(Bone.GetScale3D()));
	}
}

// 0x145366d30 (bake step 3). Base poses first: 0x145365c80 writes FinalRefBonePose[i] (RefSkel +0x30) as a float matrix into
// LocalBasePose straight through its data pointer; 0x14536a130 accumulates it along 0..NumBones-1.
void FA2AnimationSubsystemImpl::BakePoses(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked)
{
	const USkeleton* Skeleton = DataAsset->PlayerSkeleton;
	if (Skeleton == nullptr)
	{
		return;
	}
	const FReferenceSkeleton& RefSkel = Skeleton->GetReferenceSkeleton();
	const TArray<FTransform>& RefPose = RefSkel.GetRefBonePose();
	// Shipping writes NumBones matrices into the 64-entry arrays unchecked; clamped here (every instance palette is 64 bones too).
	const int32 NumBones = FMath::Min(RefSkel.GetNum(), Baked.LocalBasePose.Num());
	for (int32 BoneIndex = 0; BoneIndex < NumBones; ++BoneIndex)
	{
		Baked.LocalBasePose[BoneIndex] = FMatrix44f(RefPose[BoneIndex].ToMatrixWithScale());
	}
	TArray<int32> AllBones;
	AllBones.Reserve(NumBones);
	for (int32 BoneIndex = 0; BoneIndex < NumBones; ++BoneIndex)
	{
		AllBones.Add(BoneIndex);
	}
	AccumulateComponentSpace(Baked.ParentIndices, Baked.LocalBasePose.GetData(), Baked.ComponentBasePose.GetData(), AllBones);

	// 0x1453662c0 with DataAsset +0x38 / +0x40 over HeadChainBones (+0x840).
	BakePose(Skeleton, DataAsset->LookStraightPose, Baked.HeadChainBones, Baked.LookStraightPose, TEXT("Look Straight"));
	BakePose(Skeleton, DataAsset->LookDownPose, Baked.HeadChainBones, Baked.LookDownPose, TEXT("Look Down"));

	BakeArm(Baked, Baked.LeftArm);  // 0x145364ae0(true, Baked, LeftArm)
	BakeArm(Baked, Baked.RightArm); // 0x145364ae0(false, Baked, RightArm)

	// Per hand (Left/RightHandPoses +0x48 / +0xA0 -> Set0 / Set1): the 11 named poses over the arm's HandBones (+0xF0), then the finger
	// layers over the arm's finger lists (+0x100 / +0x110 / +0x120), each from three of those pose assets.
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		const FA2HandPoseSet& Poses = Hand == 0 ? DataAsset->LeftHandPoses : DataAsset->RightHandPoses;
		FA2AnimBakedSet& Set = Hand == 0 ? Baked.Set0 : Baked.Set1;
		const FA2AnimArmData& Arm = Hand == 0 ? Baked.LeftArm : Baked.RightArm;
		if (Set.NamedPoses.Num() != (int32)EA2AnimNamedHandPose::Num)
		{
			Set.NamedPoses.SetNumZeroed((int32)EA2AnimNamedHandPose::Num);
		}
		UPoseAsset* const NamedAssets[] = { Poses.Neutral, Poses.Flat, Poses.Closed, Poses.GrabBall, Poses.Horns, Poses.OK, Poses.Peace,
			Poses.Point, Poses.Shaka, Poses.ThumbsUp, Poses.FingerGun };
		const TCHAR* const NamedNames[] = { TEXT("Neutral"), TEXT("Flat"), TEXT("Closed"), TEXT("Grab Ball"), TEXT("Horns"), TEXT("OK"),
			TEXT("Peace"), TEXT("Point"), TEXT("Shaka"), TEXT("Thumbs Up"), TEXT("Finger Gun") };
		for (int32 PoseIndex = 0; PoseIndex < (int32)EA2AnimNamedHandPose::Num; ++PoseIndex)
		{
			BakePose(Skeleton, NamedAssets[PoseIndex], Arm.HandBones, Set.NamedPoses[PoseIndex], NamedNames[PoseIndex]);
		}
		if (Set.Layers.Num() != 3)
		{
			Set.Layers.SetNumZeroed(3);
		}
		// Shipping reads the three finger lists without checking FingerBoneLists.Num() (inline storage); when the finger-list bake failed
		// (bBakeSucceeded already false) that storage is unconstructed here, so skip instead.
		if (Arm.FingerBoneLists.Num() != 3)
		{
			continue;
		}
		const TArray<int32>* FingerLists = Arm.FingerBoneLists.GetData();
		BakePose(Skeleton, Poses.ThumbsUp, FingerLists[0], Set.Layers[0].Extended, TEXT("Thumb Extended"));
		BakePose(Skeleton, Poses.Neutral, FingerLists[0], Set.Layers[0].Neutral, TEXT("Thumb Neutral"));
		BakePose(Skeleton, Poses.Closed, FingerLists[0], Set.Layers[0].Closed, TEXT("Thumb Closed"));
		BakePose(Skeleton, Poses.Point, FingerLists[1], Set.Layers[1].Extended, TEXT("Trigger Extended"));
		BakePose(Skeleton, Poses.Neutral, FingerLists[1], Set.Layers[1].Neutral, TEXT("Trigger Neutral"));
		BakePose(Skeleton, Poses.Closed, FingerLists[1], Set.Layers[1].Closed, TEXT("Trigger Closed"));
		BakePose(Skeleton, Poses.Flat, FingerLists[2], Set.Layers[2].Extended, TEXT("Grip Extended"));
		BakePose(Skeleton, Poses.Neutral, FingerLists[2], Set.Layers[2].Neutral, TEXT("Grip Neutral"));
		BakePose(Skeleton, Poses.Closed, FingerLists[2], Set.Layers[2].Closed, TEXT("Grip Closed"));
	}
}

// ---- Per-frame update

// 0x145368810. One batch per DataAssetRecords entry plus a trailing first-person batch (Num = records + 1; new slots zeroed, each
// batch reset to {Index, false, empty x3}). Non-first-person ids go to the batch of their data asset by InstanceFlags bits 1 / 4 / 2;
// the first-person id goes into all three lists of the trailing batch.
void FA2AnimationSubsystemImpl::BuildBatches(const TArray<int32>& ActiveIds)
{
	Batches.SetNum(DataAssetRecords.Num() + 1);
	for (int32 BatchIndex = 0; BatchIndex < Batches.Num(); ++BatchIndex)
	{
		FA2AnimBatch& Batch = Batches[BatchIndex];
		Batch.DataAssetIndex = BatchIndex;
		Batch.bFirstPerson = false;
		Batch.InstanceIds.Reset();
		Batch.Flag4Ids.Reset();
		Batch.Flag2Ids.Reset();
	}
	for (const int32 Id : ActiveIds)
	{
		if (Id == FirstPersonInstanceId)
		{
			continue;
		}
		FA2AnimBatch& Batch = Batches[InstanceDataAssetIndices[Id]];
		const int32 Flags = InstanceFlags[Id];
		if (Flags & 1)
		{
			Batch.InstanceIds.Add(Id);
		}
		if (Flags & 2)
		{
			Batch.Flag2Ids.Add(Id);
		}
		if (Flags & 4)
		{
			Batch.Flag4Ids.Add(Id);
		}
	}
	if (FirstPersonInstanceId != INDEX_NONE)
	{
		FA2AnimBatch& Batch = Batches.Last();
		Batch.DataAssetIndex = InstanceDataAssetIndices[FirstPersonInstanceId];
		Batch.bFirstPerson = true;
		Batch.InstanceIds.Add(FirstPersonInstanceId);
		Batch.Flag4Ids.Add(FirstPersonInstanceId);
		Batch.Flag2Ids.Add(FirstPersonInstanceId);
	}
}

// 0x145365900. sincos of (0, -90, 0) (0x148553b60) * (PI / 180) (0x147362e10), zero translation (0x1494bc230): the rotation matrix of
// FRotator(0, -90, 0). The inverse is FMatrix44f::Inverse (0x1430f2830), or Identity when the 3x3 part is all (near) zero.
void FA2AnimationSubsystemImpl::UpdateRootRotations(const TArray<int32>& Ids)
{
	const FMatrix44f RootRotation = FRotationMatrix44f(FRotator3f(0.f, -90.f, 0.f));
	for (const int32 Id : Ids)
	{
		InstanceRootRotation[Id] = RootRotation;
		InstanceRootRotationInverse[Id] = RootRotation.Inverse();
	}
}

// 0x145369f80
void FA2AnimationSubsystemImpl::ToComponentSpace(const FA2AnimBakedData& Baked, const TArray<int32>& Ids, const TArray<int32>& BoneOrder)
{
	for (const int32 Id : Ids)
	{
		AccumulateComponentSpace(Baked.ParentIndices, InstanceLocalPose[Id].GetData(), InstanceAnimationData[Id].GetData(), BoneOrder);
	}
}

// 0x14537d850. Cached per FrameCounter (InstanceSocketFrame). Component space = SocketLocalMatrices[s] * bone (component space) * root
// rotation (float, kept in InstanceSocketComponent); world = that (widened, 0x1410cc9a0 loop) * the owner's RootComponent ComponentToWorld
// (+0x1A8 -> +0x1D0, or FTransform::Identity) as a matrix (0x14312ca50 = FMatrix multiply), kept in InstanceSocketWorld.
void FA2AnimationSubsystemImpl::UpdateSocket(int32 InstanceId, int32 SocketIndex)
{
	if (InstanceSocketFrame[InstanceId][SocketIndex] == FrameCounter)
	{
		return;
	}
	const FA2AnimBakedData& Baked = BakedData[DataAssetRecords[InstanceDataAssetIndices[InstanceId]].BakedDataIndex];
	const int32 BoneIndex = Baked.Sockets[SocketIndex].BoneIndex;
	const FMatrix44f SocketComponent = Baked.SocketLocalMatrices[SocketIndex] * InstanceAnimationData[InstanceId][BoneIndex] * InstanceRootRotation[InstanceId];
	const AActor* Owner = Cast<AActor>(InstanceOwners[InstanceId]);
	const USceneComponent* Root = Owner != nullptr ? Owner->GetRootComponent() : nullptr;
	const FTransform& OwnerTransform = Root != nullptr ? Root->GetComponentTransform() : FTransform::Identity;
	InstanceSocketWorld[InstanceId][SocketIndex] = FMatrix(SocketComponent) * OwnerTransform.ToMatrixWithScale();
	InstanceSocketComponent[InstanceId][SocketIndex] = SocketComponent;
	InstanceSocketFrame[InstanceId][SocketIndex] = FrameCounter;
}

// 0x145371350. The socket is found by a linear FName (qword) compare over the baked socket table; UpdateSocket refreshes the cache first.
// Spaces 1-3 multiply the float matrices (0x14312c910) and widen the result to double (cvtps2pd loop).
void FA2AnimationSubsystemImpl::GetSocketMatrix(int32 InstanceId, FName SocketName, int32 Space, FMatrix& OutMatrix)
{
	const FA2AnimBakedData& Baked = BakedData[DataAssetRecords[InstanceDataAssetIndices[InstanceId]].BakedDataIndex];
	const int32 SocketIndex = Baked.Sockets.IndexOfByPredicate([&SocketName](const FA2AnimSocketRecord& Socket) { return Socket.SocketName == SocketName; });
	if (SocketIndex == INDEX_NONE)
	{
		return;
	}
	UpdateSocket(InstanceId, SocketIndex); // 0x14537d850
	const FMatrix44f& SocketLocal = Baked.SocketLocalMatrices[SocketIndex];
	const FMatrix44f& Bone = InstanceAnimationData[InstanceId][Baked.Sockets[SocketIndex].BoneIndex];
	switch (Space)
	{
	case 0:
		OutMatrix = InstanceSocketWorld[InstanceId][SocketIndex];
		break;
	case 1:
		OutMatrix = FMatrix(SocketLocal * Bone * InstanceRootRotation[InstanceId]);
		break;
	case 2:
		OutMatrix = FMatrix(SocketLocal * Bone);
		break;
	case 3:
		OutMatrix = FMatrix(SocketLocal);
		break;
	default:
		break;
	}
}

// 0x14536FC20. The attachment is found through AttachedComponents (unchecked: an unattached component reads entry 0 in shipping; here
// nothing is written). Space 0 refreshes the attachment's socket (UpdateSocket 0x14537d850 with the attachment's own instance id) and uses
// the cached socket world; 1 / 2 rebuild the socket in component space (with / without the root rotation); 3 is the local transform.
void FA2AnimationSubsystemImpl::GetAttachmentMatrix(int32 InstanceId, USceneComponent* Component, int32 Space, FMatrix& OutMatrix)
{
	const int32* AttachmentIndex = AttachedComponents.Find(Component);
	if (AttachmentIndex == nullptr)
	{
		return;
	}
	const FA2AnimAttachment& Attachment = Subsystem->Attachments[*AttachmentIndex];
	UpdateSocket(Attachment.InstanceId, Attachment.SocketIndex);
	const FA2AnimBakedData& Baked = BakedData[DataAssetRecords[InstanceDataAssetIndices[InstanceId]].BakedDataIndex];
	const int32 SocketIndex = Attachment.SocketIndex;
	switch (Space)
	{
	case 0:
		OutMatrix = Attachment.LocalTransform * InstanceSocketWorld[InstanceId][SocketIndex]; // 0x14312CA50
		break;
	case 1:
		OutMatrix = Attachment.LocalTransform * FMatrix(Baked.SocketLocalMatrices[SocketIndex] * InstanceAnimationData[InstanceId][Baked.Sockets[SocketIndex].BoneIndex]
			* InstanceRootRotation[InstanceId]);
		break;
	case 2:
		OutMatrix = Attachment.LocalTransform * FMatrix(Baked.SocketLocalMatrices[SocketIndex] * InstanceAnimationData[InstanceId][Baked.Sockets[SocketIndex].BoneIndex]);
		break;
	case 3:
		OutMatrix = Attachment.LocalTransform;
		break;
	default:
		break;
	}
}

// 0x14537CBD0: LocalTransform = World * Inverse(cached socket world) (0x1430F2F20; identity when the socket matrix's 3x3 is all ~0).
void FA2AnimationSubsystemImpl::SetAttachmentWorldMatrix(int32 InstanceId, USceneComponent* Component, const FMatrix& World)
{
	const int32* AttachmentIndex = AttachedComponents.Find(Component);
	if (AttachmentIndex == nullptr)
	{
		return;
	}
	FA2AnimAttachment& Attachment = Subsystem->Attachments[*AttachmentIndex];
	const FMatrix& SocketWorld = InstanceSocketWorld[InstanceId][Attachment.SocketIndex];
	bool bNonZero = false;
	for (int32 Row = 0; Row < 3 && !bNonZero; ++Row)
	{
		for (int32 Col = 0; Col < 3; ++Col)
		{
			if (FMath::Abs(SocketWorld.M[Row][Col]) > 1e-8)
			{
				bNonZero = true;
				break;
			}
		}
	}
	Attachment.LocalTransform = World * (bNonZero ? SocketWorld.Inverse() : FMatrix::Identity);
}

// Row helpers for the float matrices (UE row-vector convention: row 0..2 = axes, row 3 = translation).
static FORCEINLINE FVector3f MatrixRow(const FMatrix44f& M, int32 Row)
{
	return FVector3f(M.M[Row][0], M.M[Row][1], M.M[Row][2]);
}
static FORCEINLINE void SetMatrixRow(FMatrix44f& M, int32 Row, const FVector3f& V, float W)
{
	M.M[Row][0] = V.X;
	M.M[Row][1] = V.Y;
	M.M[Row][2] = V.Z;
	M.M[Row][3] = W;
}
// The inline normalize used throughout these stages: only when SizeSquared > 1e-8, otherwise unchanged.
static FORCEINLINE void NormalizeIfLarge(FVector3f& V)
{
	const float SizeSquared = V.SizeSquared();
	if (SizeSquared > 1e-8f)
	{
		V *= 1.0f / FMath::Sqrt(SizeSquared);
	}
}

// 0x145369340 (stage 1). Up = InstanceVectors[Id].Vector0, Forward = .Vector1 (re-orthogonalized each frame). The target blends the
// flattened head forward (weight 2 * clamp((HeadUp.Z - 0.1) * 5)) and the flattened hand directions (weight clamp(|hand - head| / 100)),
// each hand pushed to at least 30 units along the reference direction (head forward lerped from the head up axis by clamp(HeadUp.Z)).
// Forward turns toward it by Slerp(Identity, FindBetweenNormals(Forward, Target), clamp(angle^2 * 20 * dt)) (0x1430ea670 / 0x143101470).
void FA2AnimationSubsystemImpl::UpdateBodyFacing(const TArray<int32>& Ids, float DeltaTime)
{
	for (const int32 Id : Ids)
	{
		FA2AnimInstanceVectors& Vectors = InstanceVectors[Id]; // +0x118, stride 36
		const FVector3f Up = Vectors.Vector0;
		FVector3f& Forward = Vectors.Vector1;
		Forward -= Up * (Up | Forward);
		NormalizeIfLarge(Forward);

		const FA2AnimationInputs& Inputs = InstanceInputs[Id]; // +0xC0, stride 240
		const FVector3f HeadPosition = MatrixRow(Inputs.Head, 3);
		const FVector3f LeftHand = MatrixRow(Inputs.LeftHand, 3) - HeadPosition;
		const FVector3f RightHand = MatrixRow(Inputs.RightHand, 3) - HeadPosition;
		const float LeftWeight = FMath::Max(FMath::Min(LeftHand.Size() * 0.01f, 1.0f), 0.0f);
		const float RightWeight = FMath::Max(FMath::Min(RightHand.Size() * 0.01f, 1.0f), 0.0f);
		const FVector3f HeadUp = MatrixRow(Inputs.Head, 2);
		const float HeadWeight = FMath::Clamp((HeadUp.Z - 0.1f) * 4.9999995f, 0.0f, 1.0f) * 2.0f;

		FVector3f HeadForward = MatrixRow(Inputs.Head, 0);
		HeadForward -= Up * (Up | HeadForward);
		NormalizeIfLarge(HeadForward);
		const float UprightAlpha = FMath::Clamp(HeadUp.Z, 0.0f, 1.0f);
		const FVector3f Blend = (HeadForward - HeadUp) * UprightAlpha + HeadUp;
		const float BlendSizeSquared = Blend.SizeSquared();
		FVector3f Reference;
		if (BlendSizeSquared == 1.0f)
		{
			Reference = Blend;
		}
		else if (BlendSizeSquared >= 1e-8f)
		{
			Reference = Blend * (1.0f / FMath::Sqrt(BlendSizeSquared));
		}
		else
		{
			Reference = Forward;
		}

		auto ProjectHand = [&Up, &Reference](FVector3f Hand)
		{
			Hand -= Up * (Up | Hand);
			Hand -= Reference * FMath::Min((Hand | Reference) - 30.0f, 0.0f);
			NormalizeIfLarge(Hand);
			return Hand;
		};
		FVector3f Target = HeadForward * HeadWeight + ProjectHand(LeftHand) * LeftWeight + ProjectHand(RightHand) * RightWeight;
		NormalizeIfLarge(Target);

		const FQuat4f Between = FQuat4f::FindBetweenNormals(Forward, Target);
		const float Angle = FMath::Acos(FMath::Clamp(Target | Forward, -1.0f, 1.0f));
		const float Alpha = FMath::Clamp(Angle * DeltaTime * (Angle * 20.0f), 0.0f, 1.0f);
		const FQuat4f Turn = FQuat4f::Slerp(FQuat4f::Identity, Between, Alpha);
		Forward = Turn.RotateVector(Forward);
	}
}

// 0x14536db20 (stage 2). Runs only when both look poses are baked with the same bone count and the head bone exists.
void FA2AnimationSubsystemImpl::UpdateHeadPose(const FA2AnimBakedData& Baked, const TArray<int32>& Ids, float DeltaTime)
{
	const int32 NumPoseBones = Baked.LookStraightPose.Transforms.Num();
	if (NumPoseBones == 0 || NumPoseBones != Baked.LookDownPose.Transforms.Num() || Baked.HeadBoneIndex == INDEX_NONE)
	{
		return;
	}
	const float SmoothAlpha = FMath::Clamp(DeltaTime * 5.0f, 0.0f, 1.0f);
	for (const int32 Id : Ids)
	{
		// Look amount: |head forward Z| past a 0.2 dead zone, scaled to [0, 1], signed; smoothed per instance (+0x1B8).
		const FA2AnimationInputs& Inputs = InstanceInputs[Id];
		FVector3f HeadForward = MatrixRow(Inputs.Head, 0);
		const float ForwardSizeSquared = HeadForward.SizeSquared();
		const float ForwardZ = ForwardSizeSquared == 1.0f ? HeadForward.Z : (ForwardSizeSquared >= 1e-8f ? HeadForward.Z / FMath::Sqrt(ForwardSizeSquared) : 0.0f);
		float LookTarget = FMath::Max((FMath::Abs(ForwardZ) - 0.2f) * 1.25f, 0.0f);
		if (ForwardZ <= 0.0f)
		{
			LookTarget = ForwardZ >= 0.0f ? 0.0f : -LookTarget;
		}
		float& LookAmount = InstanceLookAmount[Id];
		LookAmount = (LookTarget - LookAmount) * SmoothAlpha + LookAmount;
		const float Weight = FMath::Clamp((LookAmount + 1.0f) * 0.5f, 0.0f, 1.0f);

		// Look pose: per bone, Lerp(LookDown, LookStraight, Weight) with a sign-corrected, unnormalized quaternion lerp, written as a matrix.
		TArray<FMatrix44f>& LocalPose = InstanceLocalPose[Id];
		// Shipping indexes BoneIndices with the transform count unchecked (they match when the pose covers every head-chain bone).
		const int32 NumMapped = FMath::Min(NumPoseBones, Baked.LookStraightPose.BoneIndices.Num());
		for (int32 Index = 0; Index < NumMapped; ++Index)
		{
			const FTransform3f& Straight = Baked.LookStraightPose.Transforms[Index];
			const FTransform3f& Down = Baked.LookDownPose.Transforms[Index];
			const FQuat4f StraightRotation = Straight.GetRotation();
			const FQuat4f DownRotation = Down.GetRotation();
			const float Bias = (DownRotation | StraightRotation) < 0.0f ? -1.0f : 1.0f;
			const FQuat4f Rotation = DownRotation * (Bias - Weight * Bias) + StraightRotation * Weight;
			const FVector3f Translation = (Straight.GetTranslation() - Down.GetTranslation()) * Weight + Down.GetTranslation();
			const FVector3f Scale = (Straight.GetScale3D() - Down.GetScale3D()) * Weight + Down.GetScale3D();
			FMatrix44f& Bone = LocalPose[Baked.LookStraightPose.BoneIndices[Index]];
			SetMatrixRow(Bone, 0, Rotation.RotateVector(FVector3f::XAxisVector) * Scale.X, 0.0f);
			SetMatrixRow(Bone, 1, Rotation.RotateVector(FVector3f::YAxisVector) * Scale.Y, 0.0f);
			SetMatrixRow(Bone, 2, Rotation.RotateVector(FVector3f::ZAxisVector) * Scale.Z, 0.0f);
			SetMatrixRow(Bone, 3, Translation, 1.0f);
		}

		// Root bone axes from the body frame in mesh space (InstanceRootRotationInverse, direction transform): [F ^ U, -U, F], translation kept.
		const FMatrix44f& RootInverse = InstanceRootRotationInverse[Id];
		const FVector3f Forward = FVector3f(RootInverse.TransformVector(InstanceVectors[Id].Vector1));
		const FVector3f Up = FVector3f(RootInverse.TransformVector(InstanceVectors[Id].Vector0));
		FMatrix44f& Root = LocalPose[0];
		SetMatrixRow(Root, 0, Forward ^ Up, 0.0f);
		SetMatrixRow(Root, 1, -Up, 0.0f);
		SetMatrixRow(Root, 2, Forward, 0.0f);
		Root.M[3][3] = 1.0f;
	}

	ToComponentSpace(Baked, Ids, Baked.HeadChainBones); // 0x145369f80 over +0x840

	for (const int32 Id : Ids)
	{
		// Head bone from the HMD: M = Head * RootRotationInverse; bone axes [-M.Y, -M.Z, M.X], relative to the parent's component transform.
		const FMatrix44f Head = InstanceInputs[Id].Head * InstanceRootRotationInverse[Id];
		FMatrix44f HeadAxes = FMatrix44f::Identity;
		SetMatrixRow(HeadAxes, 0, -MatrixRow(Head, 1), 0.0f);
		SetMatrixRow(HeadAxes, 1, -MatrixRow(Head, 2), 0.0f);
		SetMatrixRow(HeadAxes, 2, MatrixRow(Head, 0), 0.0f);
		const FVector3f HeadPosition = MatrixRow(Head, 3);

		const int32 HeadBone = Baked.HeadBoneIndex;
		const FMatrix44f& ParentComponent = InstanceAnimationData[Id][Baked.ParentIndices[HeadBone]];
		const bool bParentHasRotation = !FMath::IsNearlyZero(ParentComponent.M[0][0], 1e-8f) || !FMath::IsNearlyZero(ParentComponent.M[0][1], 1e-8f)
			|| !FMath::IsNearlyZero(ParentComponent.M[0][2], 1e-8f) || !FMath::IsNearlyZero(ParentComponent.M[1][0], 1e-8f)
			|| !FMath::IsNearlyZero(ParentComponent.M[1][1], 1e-8f) || !FMath::IsNearlyZero(ParentComponent.M[1][2], 1e-8f)
			|| !FMath::IsNearlyZero(ParentComponent.M[2][0], 1e-8f) || !FMath::IsNearlyZero(ParentComponent.M[2][1], 1e-8f)
			|| !FMath::IsNearlyZero(ParentComponent.M[2][2], 1e-8f);
		const FMatrix44f ParentInverse = bParentHasRotation ? ParentComponent.Inverse() : FMatrix44f::Identity; // 0x1430f2830

		TArray<FMatrix44f>& LocalPose = InstanceLocalPose[Id];
		const FMatrix44f HeadLocal = HeadAxes * ParentInverse;
		const FVector3f KeptTranslation = MatrixRow(LocalPose[HeadBone], 3);
		LocalPose[HeadBone] = HeadLocal;
		SetMatrixRow(LocalPose[HeadBone], 3, KeptTranslation, HeadLocal.M[3][3]);

		// Move the root so the head socket lands on the HMD position.
		const FMatrix44f HeadComponent = LocalPose[HeadBone] * ParentComponent;
		const FMatrix44f SocketComponent = Baked.HeadSocketMatrix * HeadComponent; // +0xB10
		const FVector3f Offset = HeadPosition - MatrixRow(SocketComponent, 3);
		LocalPose[0].M[3][0] += Offset.X;
		LocalPose[0].M[3][1] += Offset.Y;
		LocalPose[0].M[3][2] += Offset.Z;
	}
}

// 0x145378380
// 0x14536d150 (Tick stage 3, name inferred): body sway. The instance's local XY velocity input is smoothed (alpha = clamp(dt * 10));
// above 1 unit/s every sway bone turns about the horizontal axis perpendicular to the velocity (in root space, then in the bone's
// component frame) by clamp(speed * 0.00125) * 20 degrees * the bone's stiffness. The quaternion is built from sin / cos of that angle
// (not of its half), as in shipping.
void FA2AnimationSubsystemImpl::UpdateSway(const FA2AnimBakedData& Baked, const TArray<int32>& Ids, float DeltaTime)
{
	ToComponentSpace(Baked, Ids, Baked.SwayChainBones); // 0x145369f80 over +0x880
	const double Alpha = FMath::Max(FMath::Min(DeltaTime * 10.0f, 1.0f), 0.0f);
	for (const int32 Id : Ids)
	{
		FVector2D& Smoothed = InstanceSmoothedVelocity[Id];               // +0x1C8
		const FVector2D& Velocity = InstanceInputs[Id].LocalVelocity;      // inputs +0xD0
		Smoothed = (Velocity - Smoothed) * Alpha + Smoothed;
		const double SpeedSquared = Smoothed.X * Smoothed.X + Smoothed.Y * Smoothed.Y;
		if (SpeedSquared < 1.0)
		{
			continue;
		}
		const float Speed = (float)FMath::Sqrt(SpeedSquared);
		const FVector3f Direction = InstanceRootRotationInverse[Id].TransformVector(FVector3f((float)Smoothed.X, (float)Smoothed.Y, 0.f));
		const float InvSpeed = 1.0f / Speed;
		const FVector3f Axis(-(Direction.Y * InvSpeed), Direction.X * InvSpeed, 0.f);
		const float AngleScale = FMath::Max(FMath::Min(Speed * 0.00125f, 1.0f), 0.0f) * 0.34906557f; // 20 degrees
		for (const FA2AnimSwayBone& Sway : Baked.SwayBones) // +0x870
		{
			const FMatrix44f InvComponent = InstanceAnimationData[Id][Sway.BoneIndex].Inverse(); // 0x1430F2830
			FVector3f LocalAxis = InvComponent.TransformVector(Axis);
			LocalAxis *= 1.0f / LocalAxis.Size();
			float Sin = 0.f;
			float Cos = 1.f;
			FMath::SinCos(&Sin, &Cos, AngleScale * Sway.Stiffness);
			const FQuat4f Rotation(LocalAxis.X * Sin, LocalAxis.Y * Sin, LocalAxis.Z * Sin, Cos);
			FMatrix44f& Local = InstanceLocalPose[Id][Sway.BoneIndex];
			Local = Rotation.ToMatrix() * Local; // 0x143102000, 0x14312C910
		}
	}
}

// 0x14536cae0 (Tick stage 4, name inferred): pogo compression. Only with DataAsset->bEnablePogo (+0x169) and a baked pogo bone. The
// pogo socket's world matrix (socket * bone * owner root ComponentToWorld; no root rotation) is measured against the floor plane input:
// the depth below the plane, divided by how vertical the socket's Y axis is (>= 0.01), capped at MaxPogoCompression, is the target. The
// per-instance compression eases toward it (PogoCompressionRate while growing, PogoExtensionRate while shrinking; alpha = min(rate * dt, 1))
// and is subtracted from the pogo bone's local translation Y.
void FA2AnimationSubsystemImpl::UpdatePogo(const UA2AnimationSubsystemDataAsset* DataAsset, const FA2AnimBakedData& Baked, const TArray<int32>& Ids, float DeltaTime)
{
	if (!DataAsset->bEnablePogo || Baked.PogoBoneIndex == -1)
	{
		return;
	}
	ToComponentSpace(Baked, Ids, Baked.PogoChainBones); // 0x145369f80 over +0x860
	static float PogoTime = 0.f; // dword_149C5C36C: accumulated here, not read by this stage
	PogoTime += DeltaTime;
	const float MaxCompression = DataAsset->MaxPogoCompression;  // +0x174
	const float CompressionRate = DataAsset->PogoCompressionRate; // +0x178
	const float ExtensionRate = DataAsset->PogoExtensionRate;     // +0x17C
	for (const int32 Id : Ids)
	{
		const AActor* OwnerActor = Cast<AActor>(InstanceOwners[Id]); // +0x18
		const USceneComponent* Root = OwnerActor != nullptr ? OwnerActor->GetRootComponent() : nullptr;
		const FTransform OwnerTransform = Root != nullptr ? Root->GetComponentTransform() : FTransform::Identity; // 0x14B70D0D0
		const FMatrix44f World = Baked.PogoSocketMatrix * InstanceAnimationData[Id][Baked.PogoBoneIndex] * FMatrix44f(OwnerTransform.ToMatrixWithScale());
		const FPlane4f& Floor = InstanceInputs[Id].FloorPlane; // +0xC0
		const FVector3f Socket = MatrixRow(World, 3);
		const float Depth = FMath::Max(Floor.W - (Floor.X * Socket.X + Floor.Y * Socket.Y + Floor.Z * Socket.Z), 0.0f);
		FVector3f Axis = MatrixRow(World, 1);
		const float AxisSizeSquared = Axis.SizeSquared();
		if (AxisSizeSquared != 1.0f)
		{
			Axis = AxisSizeSquared >= 1e-8f ? Axis * (1.0f / FMath::Sqrt(AxisSizeSquared)) : FVector3f::ZeroVector;
		}
		const float Facing = FMath::Abs(Floor.X * Axis.X + Floor.Y * Axis.Y + Floor.Z * Axis.Z);
		const float Target = FMath::Min(Depth / FMath::Max(Facing, 0.01f), MaxCompression);
		float& Current = InstancePogoCompression[Id]; // +0x208
		const float Rate = Target <= Current ? ExtensionRate : CompressionRate;
		Current = FMath::Min(Rate * DeltaTime, 1.0f) * (Target - Current) + Current;
		InstanceLocalPose[Id][Baked.PogoBoneIndex].M[3][1] -= Current;
	}
}

// ---- Arms (bake 0x145364ae0, Tick stage 0x14536c8b0 -> 0x14536b370 / 0x1453795d0)

// Left hand inputs are used as is (0x14B51C410 = identity); right hand inputs are mirrored on Y and Z first
// (rows 0x1493C71A0 / 0x149D49940 / 0x14A5B3B90 = (1,0,0) (0,-1,0) (0,0,-1), row 3 = (0x14B51C230 zero vector, 1)).
static const FMatrix44f& HandInputMirror(bool bLeft)
{
	static const FMatrix44f RightMirror(FPlane4f(1.f, 0.f, 0.f, 0.f), FPlane4f(0.f, -1.f, 0.f, 0.f), FPlane4f(0.f, 0.f, -1.f, 0.f), FPlane4f(0.f, 0.f, 0.f, 1.f));
	return bLeft ? FMatrix44f::Identity : RightMirror;
}

// The inline "any 3x3 element above 1e-8" test before 0x1430F2830 (FMatrix44f::Inverse); identity (0x14B51C410) otherwise.
static FMatrix44f InverseOrIdentity(const FMatrix44f& M)
{
	for (int32 Row = 0; Row < 3; ++Row)
	{
		for (int32 Col = 0; Col < 3; ++Col)
		{
			if (FMath::Abs(M.M[Row][Col]) > 1e-8f)
			{
				return M.Inverse();
			}
		}
	}
	return FMatrix44f::Identity;
}

// 0x145364ae0 (called per arm from bake step 3 0x145366d30). Lengths from ComponentBasePose translations; the shoulder axis correction is
// the inverse of the orthonormal basis built (0x1430E5580 = FVector3f::CreateOrthonormalBasis) from X = the elbow's local base offset
// (flipped to point along +X), Y = (0,1,0), Z = (0,0,1).
void FA2AnimationSubsystemImpl::BakeArm(const FA2AnimBakedData& Baked, FA2AnimArmData& Arm)
{
	// Shipping reads the bones unchecked; a failed socket bake leaves -1 here.
	if (Arm.HandBoneIndex < 0 || Arm.ElbowBoneIndex < 0 || Arm.ShoulderBoneIndex < 0)
	{
		return;
	}
	auto ComponentLocation = [&Baked](int32 Bone) { return MatrixRow(Baked.ComponentBasePose[Bone], 3); };
	const FVector3f Elbow = ComponentLocation(Arm.ElbowBoneIndex);
	Arm.UpperArmLength = (Elbow - ComponentLocation(Arm.ShoulderBoneIndex)).Size();
	Arm.ForearmLength = (Elbow - ComponentLocation(Arm.HandBoneIndex)).Size();
	if (Arm.ElbowParentBoneIndex != -1)
	{
		Arm.ElbowParentToElbow = (Elbow - ComponentLocation(Arm.ElbowParentBoneIndex)).Size();
	}
	if (Arm.HandParentBoneIndex != -1)
	{
		Arm.HandParentToHand = (ComponentLocation(Arm.HandBoneIndex) - ComponentLocation(Arm.HandParentBoneIndex)).Size();
	}

	FVector3f XAxis = MatrixRow(Baked.LocalBasePose[Arm.ElbowBoneIndex], 3);
	XAxis *= 1.0f / XAxis.Size(); // no zero check in shipping
	if ((XAxis | FVector3f(1.f, 0.f, 0.f)) < 0.f)
	{
		XAxis = -XAxis;
	}
	FVector3f YAxis(0.f, 1.f, 0.f);
	FVector3f ZAxis(0.f, 0.f, 1.f);
	FVector3f::CreateOrthonormalBasis(XAxis, YAxis, ZAxis);
	FMatrix44f Basis = FMatrix44f::Identity;
	SetMatrixRow(Basis, 0, XAxis, 0.f);
	SetMatrixRow(Basis, 1, YAxis, 0.f);
	SetMatrixRow(Basis, 2, ZAxis, 0.f);
	Arm.ShoulderAxisCorrection = InverseOrIdentity(Basis);
}

// 0x14536c8b0 (Tick stage 5). Skipped (with a log in shipping) when any hand / elbow / shoulder bone of either arm is missing.
void FA2AnimationSubsystemImpl::UpdateArms(const UA2AnimationSubsystemDataAsset* DataAsset, const FA2AnimBakedData& Baked, const TArray<int32>& Ids)
{
	const FA2AnimArmData& Left = Baked.LeftArm;
	const FA2AnimArmData& Right = Baked.RightArm;
	if (Left.HandBoneIndex == -1 || Right.HandBoneIndex == -1 || Left.ElbowBoneIndex == -1 || Right.ElbowBoneIndex == -1
		|| Left.ShoulderBoneIndex == -1 || Right.ShoulderBoneIndex == -1)
	{
		return;
	}
	ToComponentSpace(Baked, Ids, Baked.ArmChainBones); // 0x145369f80 over +0x850
	for (const int32 Id : Ids)
	{
		SolveArm(DataAsset, Baked, Id, true);
		SolveArm(DataAsset, Baked, Id, false);
	}
	ToComponentSpace(Baked, Ids, Baked.ArmChainBones);
	for (const int32 Id : Ids)
	{
		SetHandBone(Left, Id, InstanceInputs[Id].LeftHand, true);    // inputs +0x40
		SetHandBone(Right, Id, InstanceInputs[Id].RightHand, false); // inputs +0x80
	}
}

// 0x14536b370. All math in the instance's component space with the root rotation removed (InstanceRootRotationInverse).
//  1. Wrist target T = HandSocketInverse * (mirrored hand input) * RootInverse; shoulder S from the current component pose.
//  2. Segment lengths, optionally stretched (bAllowForearmExtension: both scaled up to MaxArmGrowthPercent; otherwise only the upper arm).
//  3. Shoulder bend angle from the law of cosines; the bend plane comes from a pole H halfway between an elbow guess (straight back from the
//     hand along its X axis, pushed >= 10 units outward) and a fixed point beside / below the shoulder.
//  4. Shoulder: X = upper arm direction, Y = -bend axis; local = ShoulderAxisCorrection * (that * Inverse(parent)).
//  5. Elbow: X = toward the wrist, Y = the wrist Z axis made orthogonal; the old elbow axis scales are kept. Optional twist bones between
//     shoulder/elbow and elbow/hand get pure X offsets.
void FA2AnimationSubsystemImpl::SolveArm(const UA2AnimationSubsystemDataAsset* DataAsset, const FA2AnimBakedData& Baked, int32 Id, bool bLeft)
{
	const FA2AnimArmData& Arm = bLeft ? Baked.LeftArm : Baked.RightArm;
	const float Side = bLeft ? 1.f : -1.f; // v220
	const FVector3f Up(0.f, 0.f, 1.f);     // 0x14B51C2D0
	const FMatrix44f& RootInverse = InstanceRootRotationInverse[Id];
	TArray<FMatrix44f>& Local = InstanceLocalPose[Id];
	const TArray<FMatrix44f>& Component = InstanceAnimationData[Id];

	const FVector3f Forward = RootInverse.TransformVector(InstanceVectors[Id].Vector1); // body forward (stage 1), w = 0
	const FVector3f SideAxis = Forward ^ Up;

	const FMatrix44f HandInput = bLeft ? InstanceInputs[Id].LeftHand : HandInputMirror(false) * InstanceInputs[Id].RightHand;
	const FMatrix44f HandComponent = HandInput * RootInverse;              // v252
	const FMatrix44f Wrist = Arm.HandSocketInverse * HandComponent;       // v243
	const FVector3f Target = MatrixRow(Wrist, 3);
	const FVector3f Shoulder = MatrixRow(Component[Arm.ShoulderBoneIndex], 3);

	const FVector3f ToTarget = Target - Shoulder;
	const float Distance = ToTarget.Size();
	const FVector3f TargetDir = ToTarget * (1.0f / Distance);
	const float Reach = (DataAsset->MinAdditionalArmLengthPercent * 0.01f + 1.0f) * Distance; // +0x160
	const float MaxGrowth = DataAsset->MaxArmGrowthPercent * 0.01f + 1.0f;                    // +0x164
	float UpperLength = Arm.UpperArmLength;
	float LowerLength = Arm.ForearmLength;
	if (DataAsset->bAllowForearmExtension) // +0x168
	{
		const float Scale = FMath::Max(FMath::Min(Reach / (LowerLength + UpperLength), MaxGrowth), 1.0f);
		UpperLength *= Scale;
		LowerLength *= Scale;
	}
	else
	{
		UpperLength = FMath::Max(FMath::Min(MaxGrowth * UpperLength, Reach - LowerLength), UpperLength);
	}
	const float Span = FMath::Min(LowerLength + UpperLength, Distance);
	const float CosShoulder = FMath::Clamp((LowerLength * LowerLength - UpperLength * UpperLength - Span * Span) / (UpperLength * -2.0f * Span), -1.0f, 1.0f);
	const float ShoulderAngle = FMath::Acos(CosShoulder);

	// Elbow guess: straight back from the wrist along the hand's X axis, pushed outward along the bend side.
	const float VerticalBlend = FMath::Square(FMath::Abs(TargetDir.Z));
	const FVector3f ElbowGuessBase = Target - MatrixRow(HandComponent, 0) * LowerLength;
	FVector3f Outward = (((Forward - TargetDir) * VerticalBlend + TargetDir) ^ Up);
	Outward = Outward * (1.0f / Outward.Size()) * Side;
	const FVector3f OutwardDir = Outward * (1.0f / Outward.Size());
	const float Push = FMath::Max(10.0f - (OutwardDir | (ElbowGuessBase - Shoulder)), 0.0f);
	const FVector3f ElbowGuess = ElbowGuessBase + Outward * Push;

	const float SideOffset = (FMath::Max((SideAxis | Target) * Side, (Shoulder | SideAxis) * Side) + 5.0f) * Side;
	const FVector3f PolePoint = Forward * (Shoulder | Forward) + SideAxis * SideOffset + Up * (Shoulder.Z - 30.0f);
	const FVector3f Pole = (PolePoint - ElbowGuess) * 0.5f + ElbowGuess;

	FVector3f BendAxis = (Pole - Shoulder) ^ (Target - Pole);
	const float BendAxisSizeSquared = BendAxis.SizeSquared();
	if (BendAxisSizeSquared != 1.0f)
	{
		BendAxis = BendAxisSizeSquared >= 1e-8f ? BendAxis * (1.0f / FMath::Sqrt(BendAxisSizeSquared)) : Forward * Side;
	}
	BendAxis *= Side;

	FVector3f UpperDir = FQuat4f(BendAxis, -ShoulderAngle * Side).RotateVector(TargetDir);
	UpperDir *= 1.0f / UpperDir.Size();
	const FVector3f UpperArm = UpperDir * UpperLength;
	const FVector3f ElbowLocation = Shoulder + UpperArm;

	FMatrix44f ShoulderMatrix = FMatrix44f::Identity;
	SetMatrixRow(ShoulderMatrix, 0, UpperDir, 0.f);
	SetMatrixRow(ShoulderMatrix, 1, -BendAxis, 0.f);
	SetMatrixRow(ShoulderMatrix, 2, (BendAxis ^ UpperDir) * (1.0f / (BendAxis ^ UpperDir).Size()), 0.f);
	SetMatrixRow(ShoulderMatrix, 3, Shoulder, 1.f);
	const FMatrix44f& ShoulderParent = Component[Baked.ParentIndices[Arm.ShoulderBoneIndex]];
	const FMatrix44f ShoulderLocal = Arm.ShoulderAxisCorrection * (ShoulderMatrix * ShoulderParent.Inverse()); // 0x1430F02E0
	Local[Arm.ShoulderBoneIndex] = ShoulderLocal;
	const FMatrix44f ShoulderComponent = ShoulderLocal * ShoulderParent; // v251

	// Forearm frame.
	FVector3f WristZ = MatrixRow(Wrist, 2);
	const float WristZSizeSquared = WristZ.SizeSquared();
	if (WristZSizeSquared != 1.0f)
	{
		WristZ = WristZSizeSquared >= 1e-8f ? WristZ * (1.0f / FMath::Sqrt(WristZSizeSquared)) : FVector3f::ZeroVector;
	}
	WristZ *= Side;
	const FVector3f ToWrist = Target - ElbowLocation;
	const float ForearmSpan = ToWrist.Size();
	const FVector3f ForearmDir = ToWrist * (1.0f / ForearmSpan);
	FVector3f ForearmY = WristZ - ForearmDir * (ForearmDir | WristZ);
	ForearmY *= 1.0f / ForearmY.Size();
	const FVector3f ForearmZ = ForearmDir ^ ForearmY;
	const FMatrix44f& OldElbow = Component[Arm.ElbowBoneIndex];
	auto RowScale = [&OldElbow](int32 Row) { const float S = MatrixRow(OldElbow, Row).SizeSquared(); return S > 1e-8f ? FMath::Sqrt(S) : 0.f; };
	FMatrix44f ElbowMatrix = FMatrix44f::Identity;
	SetMatrixRow(ElbowMatrix, 0, ForearmDir * RowScale(0), 0.f);
	SetMatrixRow(ElbowMatrix, 1, ForearmY * RowScale(1), 0.f);
	SetMatrixRow(ElbowMatrix, 2, ForearmZ * RowScale(2), 0.f);
	SetMatrixRow(ElbowMatrix, 3, ElbowLocation, 1.f);

	FMatrix44f ElbowParentComponent = ShoulderComponent;
	if (Arm.ElbowParentBoneIndex != -1)
	{
		// upper arm twist bone: identity rotation (0x14B51C2B0/2C0/2D0), offset along X
		FMatrix44f TwistLocal = FMatrix44f::Identity;
		TwistLocal.M[3][0] = UpperArm.Size() - Arm.ElbowParentToElbow;
		Local[Arm.ElbowParentBoneIndex] = TwistLocal;
		ElbowParentComponent = TwistLocal * ShoulderComponent;
	}
	Local[Arm.ElbowBoneIndex] = ElbowMatrix * InverseOrIdentity(ElbowParentComponent);

	if (DataAsset->bAllowForearmExtension && Arm.HandParentBoneIndex != -1)
	{
		// forearm twist bone
		FMatrix44f TwistLocal = FMatrix44f::Identity;
		TwistLocal.M[3][0] = ForearmSpan - Arm.HandParentToHand;
		Local[Arm.HandParentBoneIndex] = TwistLocal;
	}
}

// 0x1453795d0
void FA2AnimationSubsystemImpl::SetHandBone(const FA2AnimArmData& Arm, int32 Id, const FMatrix44f& HandInput, bool bLeft)
{
	const FMatrix44f Target = Arm.HandSocketInverse * HandInputMirror(bLeft) * HandInput * InstanceRootRotationInverse[Id];
	const int32 Parent = Arm.HandParentBoneIndex != -1 ? Arm.HandParentBoneIndex : Arm.ElbowBoneIndex;
	InstanceLocalPose[Id][Arm.HandBoneIndex] = Target * InstanceAnimationData[Id][Parent].Inverse(); // 0x1430F02E0
}

// ---- Hands (Tick, after the arms: 0x14537cf20 / 0x14537d0a0 for the first-person instance, 0x14536d740 for the others)

// 0x14537cf20: critically damped springs (stiffness 44.444443) per finger value: [0..1] grip -> GripTarget, [2..3] trigger -> TriggerTarget
// (-1 while pose bit 4 is set), [4..5] thumb -> 0 with pose bit 1, else 1.
static void UpdateHandSprings(uint8 HandPose, float TriggerTarget, float GripTarget, float* Spring, float DeltaTime)
{
	if ((HandPose & 4) != 0)
	{
		TriggerTarget = -1.0f;
	}
	const float Damping = 1.0f / (((DeltaTime * DeltaTime * 508.14084f + 1.0074606f) + DeltaTime * 20.023956f) * (DeltaTime * 44.444443f) + 1.0f);
	auto Step = [Damping, DeltaTime](float& Position, float& Velocity, float Target)
	{
		const float Offset = Position - Target;
		const float Impulse = (Offset * 44.444443f + Velocity) * DeltaTime;
		Position = (Impulse + Offset) * Damping + Target;
		Velocity = (Velocity - Impulse * 44.444443f) * Damping;
	};
	Step(Spring[2], Spring[3], TriggerTarget);
	Step(Spring[0], Spring[1], GripTarget);
	Step(Spring[4], Spring[5], (HandPose & 1) != 0 ? 0.0f : 1.0f);
}

// Local bone matrix of a (possibly unnormalised) rotation / translation / scale, built as shipping does: each row is the quaternion's
// RotateVector of the scaled unit axis (0x14B51C2B0 / 2C0 / 2D0), row 3 the translation.
static FMatrix44f HandPoseMatrix(const FQuat4f& Rotation, const FVector3f& Translation, const FVector3f& Scale)
{
	FMatrix44f Result;
	SetMatrixRow(Result, 0, Rotation.RotateVector(FVector3f(Scale.X, 0.f, 0.f)), 0.f);
	SetMatrixRow(Result, 1, Rotation.RotateVector(FVector3f(0.f, Scale.Y, 0.f)), 0.f);
	SetMatrixRow(Result, 2, Rotation.RotateVector(FVector3f(0.f, 0.f, Scale.Z)), 0.f);
	SetMatrixRow(Result, 3, Translation, 1.f);
	return Result;
}

static void WriteHandBone(int32 Bone, const FQuat4f& Rotation, const FVector3f& Translation, const FVector3f& Scale, TArray<FMatrix44f>& Local,
	TArray<FTransform3f>& Current)
{
	FTransform3f& Transform = Current[Bone];
	Transform.SetRotation(Rotation);
	Transform.SetTranslation(Translation);
	Transform.SetScale3D(Scale);
	Local[Bone] = HandPoseMatrix(Rotation, Translation, Scale);
}

// 0x145359160 (instance state: byte pose id) / 0x145359cd0 (layer state: int pose id): show Pose. A changed pose id (unless the state was
// just initialised) snapshots the current bone transforms and starts a blend; while blending, rotation = snapshot * (+-(1 - a)) + pose * a
// (not normalised, sign by the quaternion dot), translation / scale lerped, a = min(dt + alpha, 1). The vtable +0x408 call shipping makes on
// the renderer's CurrentSkinnedMesh (+0x968) has no used result and is not reproduced.
template<typename TPoseId>
static void ApplyHandPose(const FA2AnimPoseRecord& Pose, TPoseId PoseId, TPoseId& StatePose, bool bSkipSnapshot, uint8& bBlending, float& Alpha,
	TArray<FTransform3f>& Snapshot, TArray<FMatrix44f>& Local, TArray<FTransform3f>& Current, float DeltaTime)
{
	const int32 Num = Pose.BoneIndices.Num();
	if (Num == 0)
	{
		return;
	}
	if (StatePose != PoseId && !bSkipSnapshot)
	{
		for (int32 Index = 0; Index < Num; ++Index)
		{
			Snapshot[Index] = Current[Pose.BoneIndices[Index]];
		}
		Alpha = 0.f;
		bBlending = 1;
	}
	StatePose = PoseId;
	if (bBlending == 0)
	{
		for (int32 Index = 0; Index < Num; ++Index)
		{
			const FTransform3f& Target = Pose.Transforms[Index];
			WriteHandBone(Pose.BoneIndices[Index], Target.GetRotation(), Target.GetTranslation(), Target.GetScale3D(), Local, Current);
		}
		return;
	}
	const float A = FMath::Min(DeltaTime + Alpha, 1.0f);
	for (int32 Index = 0; Index < Num; ++Index)
	{
		const FTransform3f& From = Snapshot[Index];
		const FTransform3f& To = Pose.Transforms[Index];
		const FQuat4f FromQ = From.GetRotation();
		const FQuat4f ToQ = To.GetRotation();
		const float Dot = FromQ.X * ToQ.X + FromQ.Y * ToQ.Y + FromQ.Z * ToQ.Z + FromQ.W * ToQ.W;
		const float FromWeight = Dot < 0.f ? A - 1.0f : 1.0f - A;
		const FQuat4f Rotation(FromQ.X * FromWeight + ToQ.X * A, FromQ.Y * FromWeight + ToQ.Y * A, FromQ.Z * FromWeight + ToQ.Z * A,
			FromQ.W * FromWeight + ToQ.W * A);
		const FVector3f Translation = (To.GetTranslation() - From.GetTranslation()) * A + From.GetTranslation();
		const FVector3f Scale = (To.GetScale3D() - From.GetScale3D()) * A + From.GetScale3D();
		WriteHandBone(Pose.BoneIndices[Index], Rotation, Translation, Scale, Local, Current);
	}
	if (A == 1.0f)
	{
		bBlending = 0;
		Alpha = 0.f;
	}
	else
	{
		Alpha = A;
	}
}

// 0x14535a840: a finger layer shown at a continuous Weight between two of its poses (rotation = normalised slerp 0x143101470, translation /
// scale lerped), blended in from a snapshot like ApplyHandPose (rotation slerped and normalised).
static void BlendHandLayerPose(const FA2AnimPoseRecord& From, const FA2AnimPoseRecord& To, float Weight, int32 PoseId, FA2AnimInstanceLayerState& State,
	TArray<FMatrix44f>& Local, TArray<FTransform3f>& Current, float DeltaTime)
{
	const int32 Num = From.BoneIndices.Num();
	if (Num == 0)
	{
		return;
	}
	if (State.Pose != PoseId && State.bInitialized == 0)
	{
		for (int32 Index = 0; Index < Num; ++Index)
		{
			State.Transforms[Index] = Current[From.BoneIndices[Index]];
		}
		State.Alpha = 0.f;
		State.bBlending = 1;
	}
	State.Pose = PoseId;
	const float A = State.bBlending != 0 ? FMath::Min(DeltaTime + State.Alpha, 1.0f) : 1.0f;
	for (int32 Index = 0; Index < Num; ++Index)
	{
		const FTransform3f& PoseA = From.Transforms[Index];
		const FTransform3f& PoseB = To.Transforms[Index];
		FQuat4f Rotation = FQuat4f::Slerp_NotNormalized(PoseA.GetRotation(), PoseB.GetRotation(), Weight).GetNormalized();
		FVector3f Translation = (PoseB.GetTranslation() - PoseA.GetTranslation()) * Weight + PoseA.GetTranslation();
		FVector3f Scale = (PoseB.GetScale3D() - PoseA.GetScale3D()) * Weight + PoseA.GetScale3D();
		if (State.bBlending != 0)
		{
			const FTransform3f& Snapshot = State.Transforms[Index];
			Rotation = FQuat4f::Slerp_NotNormalized(Snapshot.GetRotation(), Rotation, A).GetNormalized();
			Translation = (Translation - Snapshot.GetTranslation()) * A + Snapshot.GetTranslation();
			Scale = (Scale - Snapshot.GetScale3D()) * A + Snapshot.GetScale3D();
		}
		WriteHandBone(From.BoneIndices[Index], Rotation, Translation, Scale, Local, Current);
	}
	if (State.bBlending != 0)
	{
		if (A == 1.0f)
		{
			State.bBlending = 0;
			State.Alpha = 0.f;
		}
		else
		{
			State.Alpha = A;
		}
	}
}

// 0x1453622b0: the named pose of the pose byte's high nibble; afterwards the instance state is no longer "just initialised" and every
// layer state forgets its pose (3), so returning to the layered mode blends in again.
static void ApplyNamedHandPose(const FA2AnimBakedSet& Set, uint8 HandPose, FA2AnimInstanceState& State, TArray<FMatrix44f>& Local,
	TArray<FTransform3f>& Current, float DeltaTime)
{
	const uint8 Named = HandPose >> 4;
	if (Named < Set.NamedPoses.Num()) // shipping indexes the inline storage unchecked
	{
		ApplyHandPose<uint8>(Set.NamedPoses[Named], Named, State.HandPose, State.bInitialized, State.bBlending, State.Alpha, State.Transforms, Local,
			Current, DeltaTime); // 0x145359160
	}
	State.bInitialized = false;
	for (FA2AnimInstanceLayerState& Layer : State.Layers)
	{
		Layer.Pose = 3;
	}
}

// 0x14537d0a0: first-person hand. Pose bytes with high nibble 0xB use the finger layers driven by the springs (thumb Neutral..Extended by
// spring[4]; trigger Neutral..Closed by spring[2], or Neutral..Extended by |spring[2]| when negative; grip Neutral..Closed by spring[0]),
// anything else shows a named pose.
void FA2AnimationSubsystemImpl::UpdateFirstPersonHand(const FA2AnimBakedSet& Set, uint8 HandPose, const float* Spring, FA2AnimInstanceState& State,
	TArray<FMatrix44f>& Local, TArray<FTransform3f>& Current, float DeltaTime)
{
	if (State.bInitialized)
	{
		HandPose &= 0xF;
	}
	if ((HandPose & 0xF0) != 0xB0)
	{
		ApplyNamedHandPose(Set, HandPose, State, Local, Current, DeltaTime);
		return;
	}
	if (Set.Layers.Num() < 3 || State.Layers.Num() < 3) // shipping reads the inline storage unchecked
	{
		return;
	}
	BlendHandLayerPose(Set.Layers[0].Neutral, Set.Layers[0].Extended, Spring[4], 1, State.Layers[0], Local, Current, DeltaTime);
	float TriggerWeight = Spring[2];
	const FA2AnimPoseRecord* TriggerPose = &Set.Layers[1].Closed;
	if (TriggerWeight < 0.f)
	{
		TriggerWeight = FMath::Abs(TriggerWeight);
		TriggerPose = &Set.Layers[1].Extended;
	}
	BlendHandLayerPose(Set.Layers[1].Neutral, *TriggerPose, TriggerWeight, 0, State.Layers[1], Local, Current, DeltaTime);
	BlendHandLayerPose(Set.Layers[2].Neutral, Set.Layers[2].Closed, Spring[0], 0, State.Layers[2], Local, Current, DeltaTime);
	State.HandPose = 11;
}

// 0x14537d250: other players' hands. Layered pose bytes pick discrete layer poses from the pose bits: thumb Neutral (bit 1) / Extended,
// trigger Extended (bit 4) / Closed (bit 2) / Neutral, grip Closed (bit 8) / Neutral.
void FA2AnimationSubsystemImpl::UpdateRemoteHand(const FA2AnimBakedSet& Set, uint8 HandPose, FA2AnimInstanceState& State, TArray<FMatrix44f>& Local,
	TArray<FTransform3f>& Current, float DeltaTime)
{
	if (State.bInitialized)
	{
		HandPose &= 0xF;
	}
	if ((HandPose & 0xF0) != 0xB0)
	{
		ApplyNamedHandPose(Set, HandPose, State, Local, Current, DeltaTime);
		return;
	}
	if (Set.Layers.Num() < 3 || State.Layers.Num() < 3)
	{
		return;
	}
	auto ShowLayer = [&](int32 LayerIndex, int32 PoseId, const FA2AnimPoseRecord& Pose)
	{
		FA2AnimInstanceLayerState& Layer = State.Layers[LayerIndex];
		ApplyHandPose<int32>(Pose, PoseId, Layer.Pose, Layer.bInitialized != 0, Layer.bBlending, Layer.Alpha, Layer.Transforms, Local, Current, DeltaTime);
	};
	const bool bThumbDown = (HandPose & 1) != 0;
	ShowLayer(0, bThumbDown ? 1 : 2, bThumbDown ? Set.Layers[0].Neutral : Set.Layers[0].Extended);
	if ((HandPose & 4) != 0)
	{
		ShowLayer(1, 2, Set.Layers[1].Extended);
	}
	else if ((HandPose & 2) != 0)
	{
		ShowLayer(1, 0, Set.Layers[1].Closed);
	}
	else
	{
		ShowLayer(1, 1, Set.Layers[1].Neutral);
	}
	const bool bGrip = (HandPose & 8) != 0;
	ShowLayer(2, bGrip ? 0 : 1, bGrip ? Set.Layers[2].Closed : Set.Layers[2].Neutral);
	State.HandPose = 11;
}

// 0x14536d740: other players' hands, only when both baked hand sets are complete and consistent (named poses present and all over the same
// bones as the first one; three finger layers whose poses (layers 1..) share their Closed pose's bones).
void FA2AnimationSubsystemImpl::UpdateRemoteHands(const FA2AnimBakedData& Baked, const TArray<int32>& Ids, float DeltaTime)
{
	auto SetIsConsistent = [](const FA2AnimBakedSet& Set)
	{
		if (Set.NamedPoses.Num() == 0 || Set.NamedPoses[0].BoneIndices.Num() == 0 || Set.Layers.Num() != 3)
		{
			return false;
		}
		for (int32 PoseIndex = 1; PoseIndex < Set.NamedPoses.Num(); ++PoseIndex)
		{
			if (Set.NamedPoses[PoseIndex].BoneIndices != Set.NamedPoses[0].BoneIndices)
			{
				return false;
			}
		}
		for (int32 LayerIndex = 1; LayerIndex < Set.Layers.Num(); ++LayerIndex)
		{
			const FA2AnimBakedLayer& Layer = Set.Layers[LayerIndex];
			if (Layer.Extended.BoneIndices != Layer.Closed.BoneIndices || Layer.Neutral.BoneIndices != Layer.Closed.BoneIndices)
			{
				return false;
			}
		}
		return true;
	};
	if (!SetIsConsistent(Baked.Set0) || !SetIsConsistent(Baked.Set1))
	{
		return;
	}
	const float PoseDeltaTime = DeltaTime * 10.0f;
	for (const int32 Id : Ids)
	{
		UpdateRemoteHand(Baked.Set0, InstanceInputs[Id].LeftHandPose, InstanceStates0[Id], InstanceLocalPose[Id], InstanceTransforms[Id], PoseDeltaTime);
		UpdateRemoteHand(Baked.Set1, InstanceInputs[Id].RightHandPose, InstanceStates1[Id], InstanceLocalPose[Id], InstanceTransforms[Id], PoseDeltaTime);
	}
}

void FA2AnimationSubsystemImpl::Tick(float DeltaTime)
{
	if (!bBakeSucceeded)
	{
		return;
	}
	++FrameCounter;

	// Active = owned and with inputs set (the first row of the head matrix is not zero).
	TArray<int32> ActiveIds;
	for (int32 Id = 0; Id < MaxInstances; ++Id)
	{
		const FMatrix44f& Head = InstanceInputs[Id].Head;
		if (InstanceOwners[Id] != nullptr && Head.M[0][0] * Head.M[0][0] + Head.M[0][1] * Head.M[0][1] + Head.M[0][2] * Head.M[0][2] != 0.f)
		{
			ActiveIds.Add(Id);
		}
	}
	BuildBatches(ActiveIds); // 0x145368810

	for (const FA2AnimBatch& Batch : Batches)
	{
		if (Batch.InstanceIds.Num() == 0)
		{
			continue;
		}
		const FA2AnimDataAssetRecord& Record = DataAssetRecords[Batch.DataAssetIndex];
		const FA2AnimBakedData& Baked = BakedData[Record.BakedDataIndex];
		UpdateRootRotations(Batch.InstanceIds); // 0x145365900
		for (const int32 Id : Batch.InstanceIds)
		{
			FMemory::Memcpy(InstanceLocalPose[Id].GetData(), Baked.LocalBasePose.GetData(), Baked.LocalBasePose.Num() * sizeof(FMatrix44f));
		}

		UpdateBodyFacing(Batch.InstanceIds, DeltaTime);       // 0x145369340 (stage 1)
		UpdateHeadPose(Baked, Batch.InstanceIds, DeltaTime);  // 0x14536db20 (stage 2)
		UpdateSway(Baked, Batch.InstanceIds, DeltaTime);                      // 0x14536d150 (stage 3)
		UpdatePogo(Record.DataAsset, Baked, Batch.InstanceIds, DeltaTime);    // 0x14536cae0 (stage 4)
		UpdateArms(Record.DataAsset, Baked, Batch.InstanceIds); // 0x14536c8b0 (stage 5)
		if (Batch.bFirstPerson)
		{
			if (Batch.Flag4Ids.Num() > 0) // shipping reads the last entry unchecked
			{
				const int32 Id = Batch.Flag4Ids.Last();
				const FA2AnimationInputs& Inputs = InstanceInputs[Id];
				UpdateHandSprings(Inputs.LeftHandPose, FirstPersonHandInputs[1], FirstPersonHandInputs[0], HandSprings[1], DeltaTime);  // +0xFC
				UpdateHandSprings(Inputs.RightHandPose, FirstPersonHandInputs[3], FirstPersonHandInputs[2], HandSprings[0], DeltaTime); // +0xE4
				UpdateFirstPersonHand(Baked.Set0, Inputs.LeftHandPose, HandSprings[1], InstanceStates0[Id], InstanceLocalPose[Id], InstanceTransforms[Id],
					DeltaTime * 10.0f); // 0x14537d0a0
				UpdateFirstPersonHand(Baked.Set1, Inputs.RightHandPose, HandSprings[0], InstanceStates1[Id], InstanceLocalPose[Id], InstanceTransforms[Id],
					DeltaTime * 10.0f);
			}
		}
		else
		{
			UpdateRemoteHands(Baked, Batch.Flag4Ids, DeltaTime); // 0x14536d740
		}

		// Thread-safe static bone order 0..NumBones-1 (guard dword_149C5C368), emptied after use.
		static TArray<int32> BoneOrder;
		for (int32 BoneIndex = 0; BoneIndex < Baked.NumBones; ++BoneIndex)
		{
			BoneOrder.Add(BoneIndex);
		}
		ToComponentSpace(Baked, Batch.InstanceIds, BoneOrder); // 0x145369f80
		BoneOrder.Reset();
	}

	// Attached components (Subsystem->Attachments, stride 0xA0): world = LocalTransform * socket world (0x14312ca50); the component is
	// moved by the delta to its current world location (ComponentToWorld translation +0x1F0) with the matrix rotation
	// (0x1430fd430 = FMatrix::Rotator), via USceneComponent::MoveComponent (IDA mislabels it K2_SetActorRotation), bSweep = true.
	for (FA2AnimAttachment& Attachment : Subsystem->Attachments)
	{
		USceneComponent* Component = Attachment.Component;
		// Shipping does not check SocketIndex; -1 (socket not found in AttachToSocket) is skipped here to stay in bounds.
		if (Component == nullptr || Attachment.SocketIndex < 0)
		{
			continue;
		}
		UpdateSocket(Attachment.InstanceId, Attachment.SocketIndex); // 0x14537d850
		const FMatrix World = Attachment.LocalTransform * InstanceSocketWorld[Attachment.InstanceId][Attachment.SocketIndex];
		const FVector Delta = World.GetOrigin() - Component->GetComponentLocation();
		Component->MoveComponent(Delta, World.Rotator(), true);
	}
}

// ---- UA2AnimationSubsystem

// 0x1453650a0 (tail call of Initialize). 0x143628c90 = UAssetManager::GetIfInitialized, vtable +0x318 = GetPrimaryAssetDataList (FAssetData
// stride 0x68), 0x144081150 = FAssetData::FastGetAsset(bLoad = true, {}). The loaded object is Cast to UA2AnimationSubsystemDataAsset and
// then used without a null check (as here). Per asset: a DataAssetRecords entry, BakedData.AddUninitialized + ctor 0x14535ea30, then the
// bake steps; the last two only run while bBakeSucceeded (+0x228) holds.
void UA2AnimationSubsystem::LoadDataAssets()
{
	ReferencedDataAssets.Reset();
	UAssetManager* AssetManager = UAssetManager::GetIfInitialized();
	if (AssetManager == nullptr)
	{
		return;
	}
	TArray<FAssetData> AssetDataList;
	if (!AssetManager->GetPrimaryAssetDataList(FPrimaryAssetType(FName(TEXT("A2AnimationSubsystem"))), AssetDataList))
	{
		return;
	}
	for (const FAssetData& AssetData : AssetDataList)
	{
		UA2AnimationSubsystemDataAsset* DataAsset = Cast<UA2AnimationSubsystemDataAsset>(AssetData.FastGetAsset(true));
		ReferencedDataAssets.Add(DataAsset);

		FA2AnimationSubsystemImpl* Impl = AnimationManager;
		FA2AnimDataAssetRecord& Record = Impl->DataAssetRecords.AddDefaulted_GetRef();
		Record.DataAssetName = DataAsset->GetFName();
		Record.SkeletonName = DataAsset->PlayerSkeleton->GetFName();
		Record.BakedDataIndex = Impl->BakedData.Num();
		Record.DataAsset = DataAsset;

		FA2AnimBakedData& Baked = Impl->BakedData.AddDefaulted_GetRef();
		Impl->BakeSkeleton(DataAsset, Baked); // 0x145367380
		if (Impl->bBakeSucceeded)
		{
			Impl->BakeBoneLists(DataAsset, Baked); // 0x145364f40
			if (Impl->bBakeSucceeded)
			{
				Impl->BakePoses(DataAsset, Baked); // 0x145366d30
			}
		}
	}
}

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
	LoadDataAssets(); // 0x1453650a0 (tail call)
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
	AnimationManager->Tick(ClampedDeltaTime); // 0x145378380 (no null check in shipping)
}

// FTickableGameObject sub-vtable, 0x140fb5b60 (empty TStatId in shipping)
TStatId UA2AnimationSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UA2AnimationSubsystem, STATGROUP_Tickables);
}

// native thunk 0x1452deac0, impl 0x14536f8f0
void UA2AnimationSubsystem::GatherComponents()
{
	// Snapshot of InstanceOwners (+0x18); every instance whose +0x28 flag is set and whose owner still equals the snapshot is freed exactly
	// as UnregisterInstance 0x14537c9d0 does (same inlined body, including the attachment release loop).
	FA2AnimationSubsystemImpl* Impl = AnimationManager;
	const TArray<UObject*> Owners = Impl->InstanceOwners;
	for (int32 InstanceId = 0; InstanceId < Owners.Num(); ++InstanceId)
	{
		if (Impl->InstanceUnknown28[InstanceId] != 0 && Impl->InstanceOwners[InstanceId] == Owners[InstanceId])
		{
			UnregisterInstance(InstanceId, Owners[InstanceId]);
		}
	}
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

// 0x145371690
void UA2AnimationSubsystem::GetSocketMatrix(int32 InstanceId, FName SocketName, int32 Space, FMatrix& OutMatrix)
{
	AnimationManager->GetSocketMatrix(InstanceId, SocketName, Space, OutMatrix); // 0x145371350
}
// 0x14536FFD0
void UA2AnimationSubsystem::GetAttachmentMatrix(int32 InstanceId, USceneComponent* Component, int32 Space, FMatrix& OutMatrix)
{
	AnimationManager->GetAttachmentMatrix(InstanceId, Component, Space, OutMatrix);
}

// 0x14537CF10
void UA2AnimationSubsystem::SetAttachmentWorldMatrix(int32 InstanceId, USceneComponent* Component, const FMatrix& World)
{
	AnimationManager->SetAttachmentWorldMatrix(InstanceId, Component, World);
}

// 0x14537d240 (16-byte copy to manager +0xD4)
void UA2AnimationSubsystem::SetFirstPersonHandInputs(const float Values[4])
{
	FMemory::Memcpy(AnimationManager->FirstPersonHandInputs, Values, sizeof(AnimationManager->FirstPersonHandInputs));
}

// 0x145379110
void UA2AnimationSubsystem::SetInstanceFlags(int32 InstanceId, int32 Flags)
{
	AnimationManager->InstanceFlags[InstanceId] = Flags;
}

// 0x145370bc0
TArray<FMatrix44f>* UA2AnimationSubsystem::GetInstanceAnimationData(int32 InstanceId)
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
