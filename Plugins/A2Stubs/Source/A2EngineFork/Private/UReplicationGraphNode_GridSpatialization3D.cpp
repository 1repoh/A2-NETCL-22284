// Reconstructed from the shipping binary (A2's ReplicationGraph fork). Addresses are shipping addresses.
// NOTE: The fork is the UE 5.1-era GridSpatialization2D extended to 3D cells; it is compiled against the 5.4 base classes (it uses the 5.4
// ConditionalGatherDormantDynamicActors(RepList, Params, RemovedList, bEnforceUniqueness, RemoveFromList) signature).
// NOTE: Deviations: (1) PrepareForReplication's partial-overlap update (shipping walks each axis slab, 0x1451bde60) is done as a cell-set
//   difference (cells of the old box outside the new one lose the actor, cells of the new box outside the old one gain it): same final
//   cell membership, different call order. (2) Gather reads the previous cell's Z slot without growing the Z array in shipping (possible
//   out-of-bounds read); here a missing Z slot reads as no cell. (3) The module-private ReplicationGraph console variables are read
//   through IConsoleManager.
#include "UReplicationGraphNode_GridSpatialization3D.h"
#include "Engine/Engine.h"
#include "Engine/NetConnection.h"
#include "GameFramework/Actor.h"
#include "HAL/IConsoleManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogReplicationGraph3D, Log, All);

namespace
{
	// The ReplicationGraph module's own console variables (not exported): Net.RepGraph.* (0x149c4c728 / 0x1495bc5f8 / 0x1495bc5f0 / 0x1495bc604).
	int32 GetRepGraphCVarInt(const TCHAR* Name, int32 Default)
	{
		if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(Name))
		{
			return CVar->GetInt();
		}
		return Default;
	}

	constexpr double RepGraphHalfWorldMax3D = 1048576.0; // HALF_WORLD_MAX
	constexpr double RepGraphWorldMax3D = 2097152.0;     // WORLD_MAX

	FString Vec3String(double X, double Y, double Z)
	{
		return FString::Printf(TEXT("X=%3.3f Y=%3.3f Z=%3.3f"), X, Y, Z);
	}
}

// ---------------------------------------------------------------------------------------------------------------------------------------
// UReplicationGraphNode_GridCell3D (code-identical to UReplicationGraphNode_GridCell; shipping folds the two)

// slot 95, 0x1451b7820 (DebugInfo.Log inlined as Printf("%s%s", Indent, Name); "Static" list, then "Dynamic" / "Dormant" via vtable +0x2F8)
void UReplicationGraphNode_GridCell3D::LogNode(FReplicationGraphDebugInfo& DebugInfo, const FString& NodeName) const
{
	DebugInfo.Log(NodeName);
	DebugInfo.PushIndent();
	Super::LogNode(DebugInfo, TEXT("Static")); // inlined in shipping: Log, PushIndent, LogActorRepList("World") 0x1451b63a0, streaming levels 0x1451b6320, PopIndent
	if (DynamicNode)
	{
		DynamicNode->LogNode(DebugInfo, TEXT("Dynamic"));
	}
	if (DormancyNode)
	{
		DormancyNode->LogNode(DebugInfo, TEXT("Dormant"));
	}
	DebugInfo.PopIndent();
}

// slot 94, 0x1451b2630 = jmp 0x1451b24a0 (UReplicationGraphNode_ActorList::GetAllActorsInNode_Debugging): Super only
void UReplicationGraphNode_GridCell3D::GetAllActorsInNode_Debugging(TArray<FActorRepListType>& OutArray) const
{
	Super::GetAllActorsInNode_Debugging(OutArray);
}

void UReplicationGraphNode_GridCell3D::AddStaticActor(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool bParentNodeHandlesDormancyChange)
{
	if (ActorRepInfo.bWantsToBeDormant)
	{
		GetDormancyNode()->AddDormantActor(ActorInfo, ActorRepInfo);
	}
	else
	{
		Super::NotifyAddNetworkActor(ActorInfo);
	}
	if (!bParentNodeHandlesDormancyChange)
	{
		ActorRepInfo.Events.DormancyChange.AddUObject(this, &UReplicationGraphNode_GridCell3D::OnStaticActorNetDormancyChange);
	}
}

void UReplicationGraphNode_GridCell3D::AddDynamicActor(const FNewReplicatedActorInfo& ActorInfo)
{
	GetDynamicNode()->NotifyAddNetworkActor(ActorInfo);
}

void UReplicationGraphNode_GridCell3D::RemoveStaticActor(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool bWasAddedAsDormantActor)
{
	if (bWasAddedAsDormantActor)
	{
		GetDormancyNode()->RemoveDormantActor(ActorInfo, ActorRepInfo);
	}
	else
	{
		Super::NotifyRemoveNetworkActor(ActorInfo);
	}
	ActorRepInfo.Events.DormancyChange.RemoveAll(this);
}

void UReplicationGraphNode_GridCell3D::RemoveDynamicActor(const FNewReplicatedActorInfo& ActorInfo)
{
	GetDynamicNode()->NotifyRemoveNetworkActor(ActorInfo);
}

void UReplicationGraphNode_GridCell3D::OnStaticActorNetDormancyChange(FActorRepListType Actor, FGlobalActorReplicationInfo& GlobalInfo, ENetDormancy NewValue, ENetDormancy OldValue)
{
	const bool bCurrentDormant = NewValue > DORM_Awake;
	const bool bPreviousDormant = OldValue > DORM_Awake;
	if (!bCurrentDormant && bPreviousDormant)
	{
		FNewReplicatedActorInfo ActorInfo(Actor);
		GetDormancyNode()->RemoveDormantActor(ActorInfo, GlobalInfo);
		Super::NotifyAddNetworkActor(ActorInfo);
	}
	else if (bCurrentDormant && !bPreviousDormant)
	{
		FNewReplicatedActorInfo ActorInfo(Actor);
		Super::NotifyRemoveNetworkActor(ActorInfo);
		GetDormancyNode()->AddDormantActor(ActorInfo, GlobalInfo);
	}
}

UReplicationGraphNode* UReplicationGraphNode_GridCell3D::GetDynamicNode()
{
	if (DynamicNode == nullptr)
	{
		if (CreateDynamicNodeOverride)
		{
			DynamicNode = CreateDynamicNodeOverride(this);
		}
		else
		{
			DynamicNode = CreateChildNode<UReplicationGraphNode_ActorListFrequencyBuckets>();
		}
	}
	return DynamicNode;
}

UReplicationGraphNode_DormancyNode* UReplicationGraphNode_GridCell3D::GetDormancyNode(bool bInCreateIfMissing)
{
	if (DormancyNode == nullptr && bInCreateIfMissing)
	{
		DormancyNode = CreateChildNode<UReplicationGraphNode_DormancyNode>();
	}
	return DormancyNode;
}

// ---------------------------------------------------------------------------------------------------------------------------------------
// UReplicationGraphNode_GridSpatialization3D

// ictor 0x1451a18d0
UReplicationGraphNode_GridSpatialization3D::UReplicationGraphNode_GridSpatialization3D()
	: CellSize(0.f)
	, SpatialBias(ForceInitToZero)
	, ConnectionMaxZ(RepGraphWorldMax3D)
	, GridBounds(ForceInitToZero)
{
	bRequiresPrepareForReplicationCall = true; // +0x48
	bDestroyDormantDynamicActors = GetRepGraphCVarInt(TEXT("Net.RepGraph.GridSpatialization2DDestroyDormantDynamicActorsDefault"), 1) != 0; // dword 0x1495bc604
}

// 0x1451c8c70
void UReplicationGraphNode_GridSpatialization3D::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	if (Ar.IsCountingMemory())
	{
		ClassRebuildDenyList.CountBytes(Ar);
		DynamicSpatializedActors.CountBytes(Ar);
		StaticSpatializedActors.CountBytes(Ar);
		PendingStaticSpatializedActors.CountBytes(Ar);
		Grid.CountBytes(Ar);
		GatheredNodes.CountBytes(Ar);
	}
}

// 0x1451a91a0
void UReplicationGraphNode_GridSpatialization3D::AddActor_Dormancy(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo)
{
	if (ActorRepInfo.bWantsToBeDormant)
	{
		AddActorInternal_Static(ActorInfo, ActorRepInfo, true);
	}
	else
	{
		AddActorInternal_Dynamic(ActorInfo);
	}
	ActorRepInfo.Events.DormancyChange.AddUObject(this, &UReplicationGraphNode_GridSpatialization3D::OnNetDormancyChange);
}

// 0x1451c4230
void UReplicationGraphNode_GridSpatialization3D::RemoveActor_Static(const FNewReplicatedActorInfo& ActorInfo)
{
	if (GraphGlobals.IsValid())
	{
		FGlobalActorReplicationInfo& GlobalInfo = GraphGlobals->GlobalActorReplicationInfoMap->Get(ActorInfo.Actor);
		RemoveActorInternal_Static(ActorInfo, GlobalInfo, GlobalInfo.bWantsToBeDormant);
	}
}

// 0x1451c41c0
void UReplicationGraphNode_GridSpatialization3D::RemoveActor_Dormancy(const FNewReplicatedActorInfo& ActorInfo)
{
	if (GraphGlobals.IsValid())
	{
		FGlobalActorReplicationInfo& ActorRepInfo = GraphGlobals->GlobalActorReplicationInfoMap->Get(ActorInfo.Actor);
		if (ActorRepInfo.bWantsToBeDormant)
		{
			RemoveActorInternal_Static(ActorInfo, ActorRepInfo, true);
		}
		else
		{
			RemoveActorInternal_Dynamic(ActorInfo);
		}
		ActorRepInfo.Events.DormancyChange.RemoveAll(this);
	}
}

// 0x1451a8cf0
void UReplicationGraphNode_GridSpatialization3D::AddActorInternal_Dynamic(const FNewReplicatedActorInfo& ActorInfo)
{
	DynamicSpatializedActors.Emplace(ActorInfo.Actor, ActorInfo);
}

// 0x1451a8e30
void UReplicationGraphNode_GridSpatialization3D::AddActorInternal_Static(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool bDormancyDriven)
{
	AActor* Actor = ActorInfo.Actor;
	if (Actor->IsActorInitialized())
	{
		AddActorInternal_Static_Implementation(ActorInfo, ActorRepInfo, bDormancyDriven);
		return;
	}
	for (int32 idx = PendingStaticSpatializedActors.Num() - 1; idx >= 0; --idx)
	{
		if (PendingStaticSpatializedActors[idx].Actor == ActorInfo.Actor)
		{
			UE_LOG(LogReplicationGraph3D, Warning, TEXT("UReplicationGraphNode_GridSpatialization3D::AddActorInternal_Static was called on %s when it was already in the PendingStaticSpatializedActors list!"), *Actor->GetPathName());
			return;
		}
	}
	PendingStaticSpatializedActors.Emplace(ActorInfo.Actor, bDormancyDriven);
}

// 0x1451a9070
void UReplicationGraphNode_GridSpatialization3D::AddActorInternal_Static_Implementation(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool bDormancyDriven)
{
	AActor* Actor = ActorInfo.Actor;
	const FVector Location3D = Actor->GetActorLocation();
	ActorRepInfo.WorldLocation = Location3D;

	// WillActorLocationGrowSpatialBounds (inlined): only X and Y are tested.
	if (!GridBounds.IsValid && (Location3D.X < SpatialBias.X || Location3D.Y < SpatialBias.Y))
	{
		HandleActorOutOfSpatialBounds(Actor, Location3D, true);
	}

	StaticSpatializedActors.Emplace(Actor, FCachedStaticActorInfo(ActorInfo, bDormancyDriven));

	if (!bNeedsRebuild)
	{
		PutStaticActorIntoCell(ActorInfo, ActorRepInfo, bDormancyDriven);
	}
}

// 0x1451c3ac0
void UReplicationGraphNode_GridSpatialization3D::RemoveActorInternal_Dynamic(const FNewReplicatedActorInfo& ActorInfo)
{
	if (FCachedDynamicActorInfo* DynamicActorInfo = DynamicSpatializedActors.Find(ActorInfo.Actor))
	{
		if (DynamicActorInfo->CellInfo.IsValid())
		{
			GetGridNodesForActor(ActorInfo.Actor, DynamicActorInfo->CellInfo, GatheredNodes);
			for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
			{
				Node->RemoveDynamicActor(ActorInfo);
			}
		}
		DynamicSpatializedActors.Remove(ActorInfo.Actor);
	}
	else
	{
		UE_LOG(LogReplicationGraph3D, Warning, TEXT("UReplicationGraphNode_Simple2DSpatialization::RemoveActorInternal_Dynamic attempted remove %s from streaming dynamic list but it was not there."), *GetActorRepListTypeDebugString(ActorInfo.Actor));
		if (StaticSpatializedActors.Remove(ActorInfo.Actor) > 0)
		{
			UE_LOG(LogReplicationGraph3D, Warning, TEXT("   It was in StaticSpatializedActors!"));
		}
	}
}

// 0x1451c3f20
void UReplicationGraphNode_GridSpatialization3D::RemoveActorInternal_Static(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool bWasAddedAsDormantActor)
{
	if (StaticSpatializedActors.Remove(ActorInfo.Actor) <= 0)
	{
		// May have been a pending actor
		for (int32 idx = PendingStaticSpatializedActors.Num() - 1; idx >= 0; --idx)
		{
			if (PendingStaticSpatializedActors[idx].Actor == ActorInfo.Actor)
			{
				PendingStaticSpatializedActors.RemoveAtSwap(idx, 1, EAllowShrinking::No);
				return;
			}
		}
		UE_LOG(LogReplicationGraph3D, Warning, TEXT("UReplicationGraphNode_Simple2DSpatialization::RemoveActorInternal_Static attempted remove %s from static list but it was not there."), *GetActorRepListTypeDebugString(ActorInfo.Actor));
		if (DynamicSpatializedActors.Remove(ActorInfo.Actor) > 0)
		{
			UE_LOG(LogReplicationGraph3D, Warning, TEXT("   It was in DynamicStreamingSpatializedActors!"));
		}
	}

	GetGridNodesForActor(ActorInfo.Actor, ActorRepInfo, GatheredNodes);
	for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
	{
		Node->RemoveStaticActor(ActorInfo, ActorRepInfo, bWasAddedAsDormantActor);
	}
}

// 0x1451bb370
void UReplicationGraphNode_GridSpatialization3D::OnNetDormancyChange(FActorRepListType Actor, FGlobalActorReplicationInfo& GlobalInfo, ENetDormancy NewValue, ENetDormancy OldValue)
{
	const bool bCurrentShouldBeStatic = NewValue > DORM_Awake;
	const bool bPreviousShouldBeStatic = OldValue > DORM_Awake;
	if (bCurrentShouldBeStatic && !bPreviousShouldBeStatic)
	{
		FNewReplicatedActorInfo ActorInfo(Actor);
		RemoveActorInternal_Dynamic(ActorInfo);
		AddActorInternal_Static(ActorInfo, GlobalInfo, true);
	}
	else if (!bCurrentShouldBeStatic && bPreviousShouldBeStatic)
	{
		FNewReplicatedActorInfo ActorInfo(Actor);
		RemoveActorInternal_Static(ActorInfo, GlobalInfo, true);
		AddActorInternal_Dynamic(ActorInfo);
	}
}

// 0x1451baed0
void UReplicationGraphNode_GridSpatialization3D::NotifyResetAllNetworkActors()
{
	StaticSpatializedActors.Reset();
	DynamicSpatializedActors.Reset();
	PendingStaticSpatializedActors.Reset();
	Super::NotifyResetAllNetworkActors(); // children +0x2D0
}

// 0x1451cc5d0 (the base TearDown, emitted again for this class)
void UReplicationGraphNode_GridSpatialization3D::TearDown()
{
	Super::TearDown();
}

// 0x1451b2450
void UReplicationGraphNode_GridSpatialization3D::GetAllActorsInNode_Debugging(TArray<FActorRepListType>& OutArray) const
{
	Super::GetAllActorsInNode_Debugging(OutArray);
}

// 0x1451b7360
void UReplicationGraphNode_GridSpatialization3D::LogNode(FReplicationGraphDebugInfo& DebugInfo, const FString& NodeName) const
{
	Super::LogNode(DebugInfo, NodeName);
}

// 0x1451c2d30
void UReplicationGraphNode_GridSpatialization3D::PutStaticActorIntoCell(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool bDormancyDriven)
{
	GetGridNodesForActor(ActorInfo.Actor, ActorRepInfo, GatheredNodes);
	for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
	{
		Node->AddStaticActor(ActorInfo, ActorRepInfo, bDormancyDriven);
	}
}

void UReplicationGraphNode_GridSpatialization3D::GetGridNodesForActor(FActorRepListType Actor, const FGlobalActorReplicationInfo& ActorRepInfo, TArray<UReplicationGraphNode_GridCell3D*>& OutNodes)
{
	GetGridNodesForActor(Actor, GetCellInfoForActor(Actor, ActorRepInfo.WorldLocation, ActorRepInfo.Settings.GetCullDistance()), OutNodes);
}

// 0x1451b2b60
UReplicationGraphNode_GridSpatialization3D::FActorCellInfo UReplicationGraphNode_GridSpatialization3D::GetCellInfoForActor(FActorRepListType Actor, const FVector& Location3D, float CullDistance)
{
	FVector ClampedLocation = Location3D;
	if (Location3D.X < -RepGraphHalfWorldMax3D || Location3D.X > RepGraphHalfWorldMax3D ||
		Location3D.Y < -RepGraphHalfWorldMax3D || Location3D.Y > RepGraphHalfWorldMax3D ||
		Location3D.Z < -RepGraphHalfWorldMax3D || Location3D.Z > RepGraphHalfWorldMax3D)
	{
		UE_LOG(LogReplicationGraph3D, Warning, TEXT("GetCellInfoForActor: Actor %s is outside world bounds with a location of %s. Clamping grid location to world bounds."),
			*GetFullNameSafe(Actor), *Vec3String(Location3D.X, Location3D.Y, Location3D.Z));
		ClampedLocation = Location3D.BoundToCube(RepGraphHalfWorldMax3D);
	}
	if (!FMath::IsFinite(ClampedLocation.X) || !FMath::IsFinite(ClampedLocation.Y) || !FMath::IsFinite(ClampedLocation.Z))
	{
		ClampedLocation = FVector::ZeroVector;
	}

	const double LocationBiasX = ClampedLocation.X - SpatialBias.X;
	const double LocationBiasY = ClampedLocation.Y - SpatialBias.Y;
	const double LocationBiasZ = ClampedLocation.Z - SpatialBias.Z;
	const double Dist = CullDistance;
	double MaxX = LocationBiasX + Dist;
	double MaxY = LocationBiasY + Dist;
	double MaxZ = LocationBiasZ + Dist;
	if (GridBounds.IsValid)
	{
		MaxX = FMath::Min(GridBounds.Max.X - GridBounds.Min.X, MaxX);
		MaxY = FMath::Min(GridBounds.Max.Y - GridBounds.Min.Y, MaxY);
		MaxZ = FMath::Min(GridBounds.Max.Z - GridBounds.Min.Z, MaxZ);
	}

	const double InvCellSize = 1.0 / CellSize;
	FActorCellInfo CellInfo;
	CellInfo.StartX = FMath::Max(0, (int32)(InvCellSize * (LocationBiasX - Dist)));
	CellInfo.StartY = FMath::Max(0, (int32)(InvCellSize * (LocationBiasY - Dist)));
	CellInfo.StartZ = FMath::Max(0, (int32)(InvCellSize * (LocationBiasZ - Dist)));
	CellInfo.EndX = FMath::Max(0, (int32)(InvCellSize * MaxX));
	CellInfo.EndY = FMath::Max(0, (int32)(InvCellSize * MaxY));
	CellInfo.EndZ = FMath::Max(0, (int32)(InvCellSize * MaxZ));
	return CellInfo;
}

// 0x1451b3e30
void UReplicationGraphNode_GridSpatialization3D::GetGridNodesForActor(FActorRepListType Actor, const FActorCellInfo& CellInfo, TArray<UReplicationGraphNode_GridCell3D*>& OutNodes)
{
	if (!CellInfo.IsValid())
	{
		return;
	}
	OutNodes.Reset();

	if (Grid.Num() <= CellInfo.EndX)
	{
		Grid.SetNum(CellInfo.EndX + 1);
	}
	for (int32 X = CellInfo.StartX; X <= CellInfo.EndX; ++X)
	{
		TArray<TArray<UReplicationGraphNode_GridCell3D*>>& GridX = GetGridX(X);
		if (GridX.Num() <= CellInfo.EndY)
		{
			GridX.SetNum(CellInfo.EndY + 1);
		}
		for (int32 Y = CellInfo.StartY; Y <= CellInfo.EndY; ++Y)
		{
			TArray<UReplicationGraphNode_GridCell3D*>& GridY = GetGridY(GridX, Y);
			if (GridY.Num() <= CellInfo.EndZ)
			{
				GridY.SetNum(CellInfo.EndZ + 1);
			}
			for (int32 Z = CellInfo.StartZ; Z <= CellInfo.EndZ; ++Z)
			{
				OutNodes.Add(GetCellNode(GetCell(GridY, Z)));
			}
		}
	}
}

// 0x1451b4a70
void UReplicationGraphNode_GridSpatialization3D::HandleActorOutOfSpatialBounds(AActor* Actor, const FVector& Location3D, const bool bStaticActor)
{
	// Don't rebuild spatialization for denied actors. They will just get clamped to the grid.
	if (ClassRebuildDenyList.Get(Actor->GetClass()) != nullptr)
	{
		return;
	}

	const bool bOldNeedRebuild = bNeedsRebuild;
	if (SpatialBias.X > Location3D.X)
	{
		bNeedsRebuild = true;
		SpatialBias.X = Location3D.X - (CellSize * 0.5f);
	}
	if (Location3D.Y < SpatialBias.Y)
	{
		bNeedsRebuild = true;
		SpatialBias.Y = Location3D.Y - (CellSize * 0.5f);
	}
	if (Location3D.Z < SpatialBias.Z)
	{
		bNeedsRebuild = true;
		SpatialBias.Z = Location3D.Z - (CellSize * 0.5f);
	}

	if (bNeedsRebuild && !bOldNeedRebuild)
	{
		UE_LOG(LogReplicationGraph3D, Warning, TEXT("Spatialization Rebuild caused by: %s at %s. New Bias: %s. IsStatic: %d"), *Actor->GetPathName(),
			*Vec3String(Location3D.X, Location3D.Y, Location3D.Z), *Vec3String(SpatialBias.X, SpatialBias.Y, SpatialBias.Z), (int32)bStaticActor);
	}
}

// 0x1451b8b90
void UReplicationGraphNode_GridSpatialization3D::NotifyActorCullDistChange(AActor* Actor, FGlobalActorReplicationInfo& GlobalInfo, float OldDist)
{
	if (FCachedStaticActorInfo* StaticActorInfo = StaticSpatializedActors.Find(Actor))
	{
		// Remove with the old cull distance, add back with the new one
		GetGridNodesForActor(Actor, GetCellInfoForActor(Actor, GlobalInfo.WorldLocation, OldDist), GatheredNodes);
		for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
		{
			Node->RemoveStaticActor(StaticActorInfo->ActorInfo, GlobalInfo, GlobalInfo.bWantsToBeDormant);
		}
		GetGridNodesForActor(Actor, GetCellInfoForActor(Actor, GlobalInfo.WorldLocation, GlobalInfo.Settings.GetCullDistance()), GatheredNodes);
		for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
		{
			Node->AddStaticActor(StaticActorInfo->ActorInfo, GlobalInfo, StaticActorInfo->bDormancyDriven);
		}
	}
	else if (FCachedDynamicActorInfo* DynamicActorInfo = DynamicSpatializedActors.Find(Actor))
	{
		// Pull it out of its current cells; PrepareForReplication puts it back with the new cull distance.
		if (DynamicActorInfo->CellInfo.IsValid())
		{
			GetGridNodesForActor(Actor, DynamicActorInfo->CellInfo, GatheredNodes);
			for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
			{
				Node->GetDynamicNode()->NotifyRemoveNetworkActor(DynamicActorInfo->ActorInfo);
			}
			DynamicActorInfo->CellInfo.Reset();
		}
	}
}

// 0x1451bde60
void UReplicationGraphNode_GridSpatialization3D::PrepareForReplication()
{
	FGlobalActorReplicationInfoMap* GlobalRepMap = GraphGlobals.IsValid() ? GraphGlobals->GlobalActorReplicationInfoMap : nullptr;

	// Update dynamic actors
	for (auto& MapIt : DynamicSpatializedActors)
	{
		FActorRepListType& DynamicActor = MapIt.Key;
		FCachedDynamicActorInfo& DynamicActorInfo = MapIt.Value;
		FActorCellInfo& PreviousCellInfo = DynamicActorInfo.CellInfo;
		FNewReplicatedActorInfo& ActorInfo = DynamicActorInfo.ActorInfo;

		FGlobalActorReplicationInfo& ActorRepInfo = GlobalRepMap->Get(DynamicActor);
		const FVector Location3D = DynamicActor->GetActorLocation();
		ActorRepInfo.WorldLocation = Location3D;

		if (!GridBounds.IsValid && (Location3D.X < SpatialBias.X || Location3D.Y < SpatialBias.Y))
		{
			HandleActorOutOfSpatialBounds(DynamicActor, Location3D, false);
		}

		if (bNeedsRebuild)
		{
			continue;
		}

		const FActorCellInfo NewCellInfo = GetCellInfoForActor(DynamicActor, Location3D, ActorRepInfo.Settings.GetCullDistance());
		if (PreviousCellInfo.IsValid())
		{
			if (NewCellInfo.StartX > PreviousCellInfo.EndX || NewCellInfo.EndX < PreviousCellInfo.StartX ||
				NewCellInfo.StartY > PreviousCellInfo.EndY || NewCellInfo.EndY < PreviousCellInfo.StartY ||
				NewCellInfo.StartZ > PreviousCellInfo.EndZ || NewCellInfo.EndZ < PreviousCellInfo.StartZ)
			{
				// No longer intersecting: remove from all previous cells, add to all new ones
				GetGridNodesForActor(DynamicActor, PreviousCellInfo, GatheredNodes);
				for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
				{
					Node->RemoveDynamicActor(ActorInfo);
				}
				GetGridNodesForActor(DynamicActor, NewCellInfo, GatheredNodes);
				for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
				{
					Node->AddDynamicActor(ActorInfo);
				}
			}
			else
			{
				// Overlap: cells only in the old box lose the actor, cells only in the new box gain it (see the deviation note at the top).
				auto InBox = [](const FActorCellInfo& Box, int32 X, int32 Y, int32 Z)
				{
					return X >= Box.StartX && X <= Box.EndX && Y >= Box.StartY && Y <= Box.EndY && Z >= Box.StartZ && Z <= Box.EndZ;
				};
				for (int32 X = PreviousCellInfo.StartX; X <= PreviousCellInfo.EndX; ++X)
				{
					for (int32 Y = PreviousCellInfo.StartY; Y <= PreviousCellInfo.EndY; ++Y)
					{
						for (int32 Z = PreviousCellInfo.StartZ; Z <= PreviousCellInfo.EndZ; ++Z)
						{
							if (!InBox(NewCellInfo, X, Y, Z))
							{
								if (UReplicationGraphNode_GridCell3D* Node = GetCellNode(GetCell(GetGridY(GetGridX(X), Y), Z)))
								{
									Node->RemoveDynamicActor(ActorInfo);
								}
							}
						}
					}
				}
				for (int32 X = NewCellInfo.StartX; X <= NewCellInfo.EndX; ++X)
				{
					for (int32 Y = NewCellInfo.StartY; Y <= NewCellInfo.EndY; ++Y)
					{
						for (int32 Z = NewCellInfo.StartZ; Z <= NewCellInfo.EndZ; ++Z)
						{
							if (!InBox(PreviousCellInfo, X, Y, Z))
							{
								if (UReplicationGraphNode_GridCell3D* Node = GetCellNode(GetCell(GetGridY(GetGridX(X), Y), Z)))
								{
									Node->AddDynamicActor(ActorInfo);
								}
							}
						}
					}
				}
			}
		}
		else
		{
			// First time - add to all
			GetGridNodesForActor(DynamicActor, NewCellInfo, GatheredNodes);
			for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
			{
				Node->AddDynamicActor(ActorInfo);
			}
		}
		PreviousCellInfo = NewCellInfo;
	}

	// Pending static actors that are now initialized
	for (int32 idx = PendingStaticSpatializedActors.Num() - 1; idx >= 0; --idx)
	{
		FPendingStaticActors& PendingStaticActor = PendingStaticSpatializedActors[idx];
		if (PendingStaticActor.Actor->IsActorInitialized() == false)
		{
			continue;
		}
		FNewReplicatedActorInfo NewActorInfo(PendingStaticActor.Actor);
		FGlobalActorReplicationInfo& GlobalInfo = GraphGlobals->GlobalActorReplicationInfoMap->Get(PendingStaticActor.Actor);
		AddActorInternal_Static_Implementation(NewActorInfo, GlobalInfo, PendingStaticActor.DormancyDriven);
		PendingStaticSpatializedActors.RemoveAtSwap(idx, 1, EAllowShrinking::No);
	}

	// Rebuild
	if (bNeedsRebuild)
	{
		UE_LOG(LogReplicationGraph3D, Warning, TEXT("Rebuilding spatialization graph for bias %s"), *Vec3String(SpatialBias.X, SpatialBias.Y, SpatialBias.Z));

		int32 GridsDestroyed = 0;
		for (TArray<TArray<UReplicationGraphNode_GridCell3D*>>& GridX : Grid)
		{
			for (TArray<UReplicationGraphNode_GridCell3D*>& GridY : GridX)
			{
				for (UReplicationGraphNode_GridCell3D*& N : GridY)
				{
					if (N)
					{
						N->TearDown();
						N = nullptr;
						++GridsDestroyed;
					}
				}
			}
		}
		if (GridsDestroyed >= GetRepGraphCVarInt(TEXT("Net.RepGraph.NbDestroyedGridsToTriggerGC"), 100))
		{
			GEngine->ForceGarbageCollection(true);
		}

		CleanChildNodes(NodeOrdering::IgnoreOrdering);

		for (auto& MapIt : DynamicSpatializedActors)
		{
			FActorRepListType& DynamicActor = MapIt.Key;
			if (IsActorValidForReplicationGather(DynamicActor))
			{
				FCachedDynamicActorInfo& DynamicActorInfo = MapIt.Value;
				const FVector Location3D = DynamicActor->GetActorLocation();
				FGlobalActorReplicationInfo& ActorRepInfo = GlobalRepMap->Get(DynamicActor);
				ActorRepInfo.WorldLocation = Location3D;
				const FActorCellInfo NewCellInfo = GetCellInfoForActor(DynamicActor, Location3D, ActorRepInfo.Settings.GetCullDistance());
				GetGridNodesForActor(DynamicActor, NewCellInfo, GatheredNodes);
				for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
				{
					Node->AddDynamicActor(DynamicActorInfo.ActorInfo);
				}
				DynamicActorInfo.CellInfo = NewCellInfo;
			}
		}

		for (auto& MapIt : StaticSpatializedActors)
		{
			FActorRepListType& StaticActor = MapIt.Key;
			if (IsActorValidForReplicationGather(StaticActor))
			{
				PutStaticActorIntoCell(MapIt.Value.ActorInfo, GlobalRepMap->Get(StaticActor), MapIt.Value.bDormancyDriven);
			}
		}

		bNeedsRebuild = false;
	}
}

// 0x1451b0430
void UReplicationGraphNode_GridSpatialization3D::GatherActorListsForConnection(const FConnectionGatherActorListParameters& Params)
{
	struct FCellPair
	{
		FVector Current;
		FVector Previous;
	};
	TArray<FVector, TInlineAllocator<4>> UniqueCurrentLocations;
	TArray<FCellPair, TInlineAllocator<4>> PreviousLocations;

	auto ClampToGrid = [this](FVector Location)
	{
		return GridBounds.IsValid ? GridBounds.GetClosestPointTo(Location) : Location.BoundToCube(RepGraphHalfWorldMax3D);
	};

	for (const FNetViewer& CurViewer : Params.Viewers)
	{
		if (CurViewer.ViewLocation.Z > ConnectionMaxZ)
		{
			continue;
		}

		const FVector ClampedViewLoc = ClampToGrid(CurViewer.ViewLocation);
		int32 CellX = (int32)((ClampedViewLoc.X - SpatialBias.X) / CellSize);
		if (CellX < 0)
		{
			UE_LOG(LogReplicationGraph3D, Verbose, TEXT("Net view location.X %s is less than the spatial bias %s for %s"), *Vec3String(ClampedViewLoc.X, ClampedViewLoc.Y, ClampedViewLoc.Z),
				*Vec3String(SpatialBias.X, SpatialBias.Y, SpatialBias.Z), CurViewer.Connection ? *CurViewer.Connection->Describe() : TEXT("NONE"));
			CellX = 0;
		}
		int32 CellY = (int32)((ClampedViewLoc.Y - SpatialBias.Y) / CellSize);
		if (CellY < 0)
		{
			UE_LOG(LogReplicationGraph3D, Verbose, TEXT("Net view location.Y %s is less than the spatial bias %s for %s"), *Vec3String(ClampedViewLoc.X, ClampedViewLoc.Y, ClampedViewLoc.Z),
				*Vec3String(SpatialBias.X, SpatialBias.Y, SpatialBias.Z), CurViewer.Connection ? *CurViewer.Connection->Describe() : TEXT("NONE"));
			CellY = 0;
		}
		int32 CellZ = (int32)((ClampedViewLoc.Z - SpatialBias.Z) / CellSize);
		if (CellZ < 0)
		{
			UE_LOG(LogReplicationGraph3D, Verbose, TEXT("Net view location.Z %s is less than the spatial bias %s for %s"), *Vec3String(ClampedViewLoc.X, ClampedViewLoc.Y, ClampedViewLoc.Z),
				*Vec3String(SpatialBias.X, SpatialBias.Y, SpatialBias.Z), CurViewer.Connection ? *CurViewer.Connection->Describe() : TEXT("NONE"));
			CellZ = 0;
		}

		// The connection's last gathered location (added with a zero location the first time); no connection -> the current location.
		FVector LastLocation = ClampedViewLoc;
		if (CurViewer.Connection)
		{
			FLastLocationGatherInfo* GatherInfo = Params.ConnectionManager.LastGatherLocations.FindByKey<UNetConnection*>(CurViewer.Connection);
			if (GatherInfo == nullptr)
			{
				FLastLocationGatherInfo& NewInfo = Params.ConnectionManager.LastGatherLocations.AddDefaulted_GetRef();
				NewInfo.Connection = CurViewer.Connection;
				GatherInfo = &NewInfo;
			}
			LastLocation = GatherInfo->LastLocation;
		}
		const FVector ClampedLastLoc = ClampToGrid(LastLocation);
		const double InvCellSize = 1.0 / CellSize;
		const int32 PrevX = FMath::Max(0, (int32)((ClampedLastLoc.X - SpatialBias.X) * InvCellSize));
		const int32 PrevY = FMath::Max(0, (int32)((ClampedLastLoc.Y - SpatialBias.Y) * InvCellSize));
		const int32 PrevZ = FMath::Max(0, (int32)((ClampedLastLoc.Z - SpatialBias.Z) * InvCellSize));

		const FVector CurrentCell((double)CellX, (double)CellY, (double)CellZ);
		if (!UniqueCurrentLocations.Contains(CurrentCell))
		{
			if (UReplicationGraphNode_GridCell3D* CellNode = GetCell(GetGridY(GetGridX(CellX), CellY), CellZ))
			{
				CellNode->GatherActorListsForConnection(Params);
			}
			UniqueCurrentLocations.Add(CurrentCell);
		}
		PreviousLocations.Add({ CurrentCell, FVector((double)PrevX, (double)PrevY, (double)PrevZ) });
	}

	if (!bDestroyDormantDynamicActors || GetRepGraphCVarInt(TEXT("Net.RepGraph.DormantDynamicActorsDestruction"), 0) <= 0)
	{
		return;
	}

	FActorRepListRefView& PrevDormantActorList = Params.ConnectionManager.GetPrevDormantActorListForNode(this);
	for (const FCellPair& CellPair : PreviousLocations)
	{
		const int32 PrevX = (int32)CellPair.Previous.X;
		const int32 PrevY = (int32)CellPair.Previous.Y;
		const int32 PrevZ = (int32)CellPair.Previous.Z;
		const int32 CurX = (int32)CellPair.Current.X;
		const int32 CurY = (int32)CellPair.Current.Y;
		const int32 CurZ = (int32)CellPair.Current.Z;
		if ((PrevX == CurX && PrevY == CurY && PrevZ == CurZ) || UniqueCurrentLocations.Contains(CellPair.Previous))
		{
			continue;
		}

		FActorRepListRefView DormantActorList;
		TArray<UReplicationGraphNode_GridCell3D*>& PrevGridY = GetGridY(GetGridX(PrevX), PrevY);
		if (UReplicationGraphNode_GridCell3D* PrevCell = PrevGridY.IsValidIndex(PrevZ) ? PrevGridY[PrevZ] : nullptr)
		{
			if (UReplicationGraphNode_DormancyNode* DormancyNode = PrevCell->GetDormancyNode())
			{
				DormancyNode->ConditionalGatherDormantDynamicActors(DormantActorList, Params, nullptr, false, &PrevDormantActorList);
			}
		}
		if (UReplicationGraphNode_GridCell3D* CurrentCell = GetCell(GetGridY(GetGridX(CurX), CurY), CurZ))
		{
			if (UReplicationGraphNode_DormancyNode* DormancyNode = CurrentCell->GetDormancyNode())
			{
				DormancyNode->ConditionalGatherDormantDynamicActors(PrevDormantActorList, Params, &DormantActorList, true);
			}
		}
	}

	if (PrevDormantActorList.Num() <= 0)
	{
		return;
	}

	int32 NumActorsToRemove = GetRepGraphCVarInt(TEXT("Net.RepGraph.ReplicatedDormantDestructionInfosPerFrame"), MAX_int32);
	UE_LOG(LogReplicationGraph3D, Verbose, TEXT("UReplicationGraphNode_GridSpatialization3D::GatherActorListsForConnection: Removing %d Actors (List size: %d)"),
		FMath::Min(NumActorsToRemove, PrevDormantActorList.Num()), PrevDormantActorList.Num());

	FGlobalActorReplicationInfoMap* GlobalRepMap = GraphGlobals.IsValid() ? GraphGlobals->GlobalActorReplicationInfoMap : nullptr;
	for (int32 i = 0; i < PrevDormantActorList.Num() && NumActorsToRemove > 0; i++)
	{
		FActorRepListType Actor = PrevDormantActorList[i];
		const FGlobalActorReplicationInfo* GlobalActorInfo = GlobalRepMap != nullptr ? GlobalRepMap->Find(Actor) : nullptr;
		FConnectionReplicationActorInfo* ActorInfo = Params.ConnectionManager.ActorInfoMap.Find(Actor);
		if (ActorInfo == nullptr)
		{
			continue;
		}
		if (ActorInfo->bDormantOnConnection)
		{
			// shipping: no cull-distance check before the destruction info
			Params.ConnectionManager.NotifyAddDormantDestructionInfo(Actor);
			ActorInfo->bDormantOnConnection = false;
			ActorInfo->bGridSpatilization_AlreadyDormant = false;

			const FVector ActorLocation = GlobalActorInfo != nullptr ? GlobalActorInfo->WorldLocation : Actor->GetActorLocation();
			GetGridNodesForActor(Actor, GetCellInfoForActor(Actor, ActorLocation, ActorInfo->GetCullDistance()), GatheredNodes);
			for (UReplicationGraphNode_GridCell3D* Node : GatheredNodes)
			{
				if (UReplicationGraphNode_DormancyNode* DormancyNode = Node->GetDormancyNode())
				{
					if (UReplicationGraphNode_ConnectionDormancyNode* ConnectionDormancyNode = DormancyNode->GetExistingConnectionNode(Params))
					{
						ConnectionDormancyNode->NotifyActorDormancyFlush(Actor);
					}
				}
			}
			NumActorsToRemove--;
			PrevDormantActorList.RemoveAtSwap(i--);
		}
		else if (ActorInfo->Channel == nullptr)
		{
			ActorInfo->bGridSpatilization_AlreadyDormant = false;
			PrevDormantActorList.RemoveAtSwap(i--);
		}
	}
}
