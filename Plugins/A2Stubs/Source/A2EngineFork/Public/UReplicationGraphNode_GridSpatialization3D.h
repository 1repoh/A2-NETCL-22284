// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// Shipping: /Script/ReplicationGraph (A2's engine fork of the ReplicationGraph plugin). UReplicationGraphNode_GridSpatialization3D is a fork of
// the (5.1-era) UReplicationGraphNode_GridSpatialization2D with a Z axis: 3D cells, FVector spatial bias, FIntVector-style cell ranges.
// UReplicationGraphNode_GridCell3D is code-identical to UReplicationGraphNode_GridCell (shipping folds its InternalConstructor 0x1451a1840
// and vtable 0x1483dfe28 with GridCell's), but is its own UClass (super UReplicationGraphNode_ActorList, size 0x120).
#pragma once

#include "CoreMinimal.h"
#include "A2EngineForkTypes.h"
#include "ReplicationGraph.h"
#include "UReplicationGraphNode_GridSpatialization3D.generated.h"

class UReplicationGraphNode_GridSpatialization3D;

// shipping size 0x120 (StaticClass 0x14519cc90, ictor 0x1451a1840)
UCLASS(Transient)
class A2ENGINEFORK_API UReplicationGraphNode_GridCell3D : public UReplicationGraphNode_ActorList
{
	GENERATED_BODY()

public:
	virtual void NotifyAddNetworkActor(const FNewReplicatedActorInfo& ActorInfo) override { }
	virtual bool NotifyRemoveNetworkActor(const FNewReplicatedActorInfo& ActorInfo, bool bWarnIfNotFound=true) override { return false; }
	virtual void LogNode(FReplicationGraphDebugInfo& DebugInfo, const FString& NodeName) const override;
	virtual void GetAllActorsInNode_Debugging(TArray<FActorRepListType>& OutArray) const override;

	void AddStaticActor(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& GlobalRepInfo, bool bParentNodeHandlesDormancyChange); // 0x1451a97e0
	void AddDynamicActor(const FNewReplicatedActorInfo& ActorInfo);
	void RemoveStaticActor(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool bWasAddedAsDormantActor); // 0x1451c4fa0
	void RemoveDynamicActor(const FNewReplicatedActorInfo& ActorInfo);

	// Allow graph to override function for creating the dynamic node in the cell (+0xD0)
	TFunction<UReplicationGraphNode*(UReplicationGraphNode_GridCell3D* Parent)> CreateDynamicNodeOverride;

	UReplicationGraphNode_DormancyNode* GetDormancyNode(bool bInCreateIfMissing = true); // 0x14519ed00
	UReplicationGraphNode* GetDynamicNode();                                             // 0x1451b36c0

private:
	UPROPERTY()
	TObjectPtr<UReplicationGraphNode> DynamicNode = nullptr; // 0x0110

	UPROPERTY()
	TObjectPtr<UReplicationGraphNode_DormancyNode> DormancyNode = nullptr; // 0x0118

	void OnStaticActorNetDormancyChange(FActorRepListType Actor, FGlobalActorReplicationInfo& GlobalInfo, ENetDormancy NewValue, ENetDormancy OldValue);
};

// shipping size 0x270 (StaticClass 0x14519ca50, ictor 0x1451a18d0, vtable 0x1483e0488)
UCLASS(Blueprintable, BlueprintType, Transient)
class A2ENGINEFORK_API UReplicationGraphNode_GridSpatialization3D : public UReplicationGraphNode
{
	GENERATED_BODY()

public:
	UReplicationGraphNode_GridSpatialization3D(); // ictor 0x1451a18d0

	virtual void Serialize(FArchive& Ar) override;                        // 0x1451c8c70 (+ the structured-archive thunk 0x1451c8e00)
	// NotifyAdd / NotifyRemove: the shipping bodies are the folded empty / `return false` stubs (the 2D fork only ensured there);
	// NotifyActorRenamed is not overridden (the base PURE_VIRTUAL, vtable +0x2C8 0x1451b99f0).
	virtual void NotifyAddNetworkActor(const FNewReplicatedActorInfo& Actor) override { }
	virtual bool NotifyRemoveNetworkActor(const FNewReplicatedActorInfo& ActorInfo, bool bWarnIfNotFound=true) override { return false; }
	virtual void NotifyResetAllNetworkActors() override;                  // +0x2D0, 0x1451baed0
	virtual void TearDown() override;                                     // +0x2D8, 0x1451cc5d0
	virtual void GatherActorListsForConnection(const FConnectionGatherActorListParameters& Params) override; // +0x2E0, 0x1451b0430
	virtual void PrepareForReplication() override;                        // +0x2E8, 0x1451bde60
	virtual void GetAllActorsInNode_Debugging(TArray<FActorRepListType>& OutArray) const override; // +0x2F0, 0x1451b2450
	virtual void LogNode(FReplicationGraphDebugInfo& DebugInfo, const FString& NodeName) const override; // +0x2F8, 0x1451b7360

	void AddActor_Static(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo) { AddActorInternal_Static(ActorInfo, ActorRepInfo, false); }
	void AddActor_Dynamic(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo) { AddActorInternal_Dynamic(ActorInfo); }
	void AddActor_Dormancy(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo); // 0x1451a91a0

	void RemoveActor_Static(const FNewReplicatedActorInfo& ActorInfo);   // 0x1451c4230
	void RemoveActor_Dynamic(const FNewReplicatedActorInfo& ActorInfo) { RemoveActorInternal_Dynamic(ActorInfo); }
	void RemoveActor_Dormancy(const FNewReplicatedActorInfo& ActorInfo); // 0x1451c41c0

	// Called if cull distance changes. Note the caller must update Global/Connection actor rep infos. This just changes cached state within this node
	virtual void NotifyActorCullDistChange(AActor* Actor, FGlobalActorReplicationInfo& GlobalInfo, float OldDist); // +0x318, 0x1451b8b90

	float CellSize;              // +0x50
	FVector SpatialBias;         // +0x58
	double ConnectionMaxZ;       // +0x70 (ictor: 2097152 = WORLD_MAX)

	// Allow graph to override function for creating cell nodes in this grid. (+0x78)
	TFunction<UReplicationGraphNode_GridCell3D*(UReplicationGraphNode_GridSpatialization3D* Parent)> CreateCellNodeOverride;

	void ForceRebuild() { bNeedsRebuild = true; }

	// Marks a class as preventing spatial rebuilds when an instance leaves the grid
	void AddToClassRebuildDenyList(UClass* Class) { ClassRebuildDenyList.Set(Class, true); }

	// When enabled the RepGraph tells clients to destroy dormant dynamic actors when they go out of relevancy. (+0xC0, ictor: the
	// Net.RepGraph.GridSpatialization2DDestroyDormantDynamicActorsDefault console variable)
	bool bDestroyDormantDynamicActors = true;

protected:
	virtual void AddActorInternal_Dynamic(const FNewReplicatedActorInfo& ActorInfo);                                                     // +0x320, 0x1451a8cf0
	virtual void AddActorInternal_Static(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool IsDormancyDriven); // +0x328, 0x1451a8e30
	virtual void AddActorInternal_Static_Implementation(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool IsDormancyDriven); // +0x330, 0x1451a9070
	virtual void RemoveActorInternal_Dynamic(const FNewReplicatedActorInfo& Actor);                                                      // +0x338, 0x1451c3ac0
	virtual void RemoveActorInternal_Static(const FNewReplicatedActorInfo& Actor, FGlobalActorReplicationInfo& ActorRepInfo, bool WasAddedAsDormantActor); // +0x340, 0x1451c3f20

private:
	/** Called when an actor is out of spatial bounds */
	void HandleActorOutOfSpatialBounds(AActor* Actor, const FVector& Location3D, const bool bStaticActor); // 0x1451b4a70

	// Optional value to limit the grid to a specific region (+0xC8, IsValid +0xF8)
	FBox GridBounds;

	// Classmap of actor classes which CANNOT force a rebuild of the spatialization tree. They will be clamped instead. (+0x100)
	TClassMap<bool> ClassRebuildDenyList;

	struct FActorCellInfo
	{
		bool IsValid() const { return StartX != -1; }
		void Reset() { StartX = -1; }
		int32 StartX = -1;
		int32 StartY = 0;
		int32 StartZ = 0;
		int32 EndX = 0;
		int32 EndY = 0;
		int32 EndZ = 0;
	};

	struct FCachedDynamicActorInfo
	{
		FCachedDynamicActorInfo(const FNewReplicatedActorInfo& InInfo) : ActorInfo(InInfo) { }
		FNewReplicatedActorInfo ActorInfo;
		FActorCellInfo CellInfo;
	};

	TMap<FActorRepListType, FCachedDynamicActorInfo> DynamicSpatializedActors; // +0x190 (pair stride 0x40)

	struct FCachedStaticActorInfo
	{
		FCachedStaticActorInfo(const FNewReplicatedActorInfo& InInfo, bool bInDormDriven) : ActorInfo(InInfo), bDormancyDriven(bInDormDriven) { }
		FNewReplicatedActorInfo ActorInfo;
		bool bDormancyDriven = false;
	};

	TMap<FActorRepListType, FCachedStaticActorInfo> StaticSpatializedActors; // +0x1E0 (pair stride 0x30)

	struct FPendingStaticActors
	{
		FPendingStaticActors(const FActorRepListType& InActor, const bool InDormancyDriven) : Actor(InActor), DormancyDriven(InDormancyDriven) { }
		bool operator==(const FActorRepListType& InActor) const { return InActor == Actor; };
		FActorRepListType Actor;
		bool DormancyDriven;
	};
	TArray<FPendingStaticActors> PendingStaticSpatializedActors; // +0x230

	void OnNetDormancyChange(FActorRepListType Actor, FGlobalActorReplicationInfo& GlobalInfo, ENetDormancy NewValue, ENetDormancy OldValue); // 0x1451bb370

	void PutStaticActorIntoCell(const FNewReplicatedActorInfo& ActorInfo, FGlobalActorReplicationInfo& ActorRepInfo, bool bDormancyDriven); // 0x1451c2d30

	UReplicationGraphNode_GridCell3D* GetCellNode(UReplicationGraphNode_GridCell3D*& NodePtr)
	{
		if (NodePtr == nullptr)
		{
			if (CreateCellNodeOverride)
			{
				NodePtr = CreateCellNodeOverride(this);
			}
			else
			{
				NodePtr = CreateChildNode<UReplicationGraphNode_GridCell3D>();
			}
		}
		return NodePtr;
	}

	// Grid[X][Y][Z] (+0x240)
	TArray<TArray<TArray<UReplicationGraphNode_GridCell3D*>>> Grid;

	TArray<TArray<UReplicationGraphNode_GridCell3D*>>& GetGridX(int32 X) // 0x145214530
	{
		if (Grid.Num() <= X)
		{
			Grid.SetNum(X + 1);
		}
		return Grid[X];
	}

	TArray<UReplicationGraphNode_GridCell3D*>& GetGridY(TArray<TArray<UReplicationGraphNode_GridCell3D*>>& GridX, int32 Y) // 0x1452145f0
	{
		if (GridX.Num() <= Y)
		{
			GridX.SetNum(Y + 1);
		}
		return GridX[Y];
	}

	UReplicationGraphNode_GridCell3D*& GetCell(TArray<UReplicationGraphNode_GridCell3D*>& GridY, int32 Z) // 0x145212780
	{
		if (GridY.Num() <= Z)
		{
			GridY.SetNum(Z + 1);
		}
		return GridY[Z];
	}

	bool bNeedsRebuild = false; // +0x250

	void GetGridNodesForActor(FActorRepListType Actor, const FGlobalActorReplicationInfo& ActorRepInfo, TArray<UReplicationGraphNode_GridCell3D*>& OutNodes);
	void GetGridNodesForActor(FActorRepListType Actor, const FActorCellInfo& CellInfo, TArray<UReplicationGraphNode_GridCell3D*>& OutNodes); // 0x1451b3e30

	FActorCellInfo GetCellInfoForActor(FActorRepListType Actor, const FVector& Location3D, float CullDistance); // 0x1451b2b60

	// Reused array for gathering cell nodes (+0x258).
	TArray<UReplicationGraphNode_GridCell3D*> GatheredNodes;
};
