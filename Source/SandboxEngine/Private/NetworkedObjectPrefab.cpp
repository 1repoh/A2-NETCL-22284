// NOTE: (mc helper #44) FNetworkedObjectPrefab out-of-line members. See NetworkedObjectPrefab.h.
#include "NetworkedObjectPrefab.h"

// 0x1447236c0
FNetworkedObjectPrefabData* FNetworkedObjectPrefab::GetData()
{
	if (Flag19 == 0)
	{
		Flag19 = 1;
		DecodeData(); // 0x144721ca0
	}
	return &Data;
}

// 0x144721ca0 (~0x710 bytes). Reads the cached children directly (no null checks, as shipping).
void FNetworkedObjectPrefab::DecodeData()
{
	Data.Idx = IdxChild->Value; // FString::operator= 0x140fbeb50
	Data.PrefabType = FName(PrefabTypeChild->Value.Len(), PrefabTypeChild->Value.GetCharArray().GetData(), FNAME_Add); // 0x141139f60
	Data.Name = NameChild->Value;
	Data.Position = PositionChild->Value;
	Data.Scale = ScaleChild->Value;
	Data.Rotation = RotationChild->Value;
	Data.bServerOnly = ServerOnlyChild->Value;

	// "__metadata": decoded in place on the child (inlined), then copied as one struct (byte, FString::operator=, dword).
	FNetworkedObjectPrefabMetadataNode* MetadataNode = MetadataChild;
	MetadataNode->Data.bIsInteractable = MetadataNode->IsInteractableChild->Value;
	MetadataNode->Data.OrderPriority = (int32)MetadataNode->OrderPriorityChild->Value; // cvttss2si
	MetadataNode->Data.FolderName = MetadataNode->FolderNameChild->Value;
	Data.Metadata.bIsInteractable = MetadataNode->Data.bIsInteractable;
	Data.Metadata.FolderName = MetadataNode->Data.FolderName;
	Data.Metadata.OrderPriority = MetadataNode->Data.OrderPriority;

	// TODO(ida 0x144721800): Components (+0x250): if its +0x19 flag is clear, decode it with 0x144721800; then Data.Components = its data
	// at +0xA0 (array assign 0x144718ad0). Needs the components node type and element type.
	// TODO(ida 0x1446c94f0): OutgoingConnections: destroy the elements (five FStrings each, stride 0x50), ResizeTo 0x1446ae830(0, 0, Max);
	// then for every child A of OutgoingConnections (+0x260), every child B of A, C of B, D of C (Children +0x88/+0x90, NameString +0x20):
	// add {B name, D name, D value (string +0x38), C name, A name} with 0x1446c94f0(&Data, &Element).
	// TODO(ida 0x14470ad90): References: Reset 0x14471d180(&Data.References, 0); for every child R of References (+0x268):
	// Value = 0x1446bfd70(R); Emplace 0x14470ad90(&Data.References, {&R->Name, Value}); destroy Value (array of owned objects, virtual
	// deleting dtor, then its other allocation).

	Flag19 = 1;
}
