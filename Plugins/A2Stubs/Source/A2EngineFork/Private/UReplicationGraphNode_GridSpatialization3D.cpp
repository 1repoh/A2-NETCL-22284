#include "UReplicationGraphNode_GridSpatialization3D.h"


// engine pure virtual
void UReplicationGraphNode_GridSpatialization3D::NotifyAddNetworkActor(const FNewReplicatedActorInfo& Actor )
{
	// TODO: reconstruct from IDA
}

// engine pure virtual
bool UReplicationGraphNode_GridSpatialization3D::NotifyRemoveNetworkActor(const FNewReplicatedActorInfo& Actor, bool bWarnIfNotFound)
{
	// TODO: reconstruct from IDA
	return {};
}

// engine pure virtual
bool UReplicationGraphNode_GridSpatialization3D::NotifyActorRenamed(const FRenamedReplicatedActorInfo& Actor, bool bWarnIfNotFound)
{
	// TODO: reconstruct from IDA
	return {};
}

// engine pure virtual
void UReplicationGraphNode_GridSpatialization3D::GatherActorListsForConnection(const FConnectionGatherActorListParameters& Params)
{
	// TODO: reconstruct from IDA
}

#include "UObject/LinkerLoad.h"
void UReplicationGraphNode_GridSpatialization3D::Serialize(FArchive& Ar)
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
