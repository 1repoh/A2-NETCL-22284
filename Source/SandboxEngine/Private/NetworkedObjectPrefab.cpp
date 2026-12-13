// @reconstructed
// NOTE: FNetworkedObjectPrefab / FNetworkedObjectPrefabMetadataNode and their net var type registration (0x14470e940 "ObjectPrefab",
// NOTE:   0x14470e4f0 "ObjectMetaData", run once by USandboxEngine::Initialize 0x144724e50). The prefab node is an object node whose typed
// NOTE:   children are cached (binders 0x14471c8d0 / 0x14471cc50) and decoded into Data (0x144721ca0). Its type-table entries reuse the object
// NOTE:   entries of NetVars and re-bind the children afterwards (shipping: serialize 0x14470b300 = name + object payload, deserialize
// NOTE:   0x144708fc0 = default prefab + object read + bind, clone 0x1447055f0 = data copy + rebuilt children, equality 0x144705cd0 = decoded
// NOTE:   data compare, assign 0x144708270 = data copy + children rewrite 0x14471ff70, property update 0x14470dd70 = decode + object update).
#include "NetworkedObjectPrefab.h"
#include "NetVarJsonEncoder.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"

uint8 GNetVarTypeId_ObjectPrefab = 0;   // 0x149C09DF0
uint8 GNetVarTypeId_ObjectMetaData = 0; // 0x149C09FDA

namespace
{
	FNetworkedVariable* FindChild(const FNetworkedObjectBase* Node, const TCHAR* Name)
	{
		return Node->FindChildByName(FName(Name)); // 0x14475e400
	}

	void AddChild(FNetworkedObjectBase* Node, FNetVarNodePtr Child)
	{
		FNetworkedVariable* Raw = Child.Get();
		const int32 Index = Node->Children.Add(MoveTemp(Child));
		Node->ChildIndices.Add(Raw->Name, Index);
	}

	// The binders' typed lookups (0x1446b94c0 string, 0x1446b9730 vector/rotation, 0x1446b94d0 bool, 0x1446b9460 number, 0x1446b9560 object):
	// the existing child when it has the expected type, else a new default child of that type (replacing a mistyped one).
	template<typename TNode>
	TNode* EnsureChild(FNetworkedObjectBase* Node, const TCHAR* Name, uint8 TypeId, TFunctionRef<FNetVarNodePtr(const FName&)> MakeDefault)
	{
		const FName Key(Name);
		if (const int32* Index = Node->ChildIndices.Find(Key))
		{
			FNetworkedVariable* Existing = Node->Children[*Index].Get();
			if (Existing != nullptr && Existing->Type == TypeId)
			{
				return static_cast<TNode*>(Existing);
			}
			Node->Children[*Index] = MakeDefault(Key);
			return static_cast<TNode*>(Node->Children[*Index].Get());
		}
		FNetVarNodePtr Child = MakeDefault(Key);
		TNode* Raw = static_cast<TNode*>(Child.Get());
		AddChild(Node, MoveTemp(Child));
		return Raw;
	}

	FNetVarNodePtr MakeObject(const FName& Name)
	{
		FNetworkedObject* Node = new FNetworkedObject(Name);
		NetVarTrackObjectAllocation(Node);
		return FNetVarNodePtr(Node);
	}

	FNetVarNodePtr MakeVector(const FName& Name, const FVector& Value)
	{
		FNetworkedVector3* Node = new FNetworkedVector3(Name, Value);
		NetVarTrackVector3Allocation(Node);
		return FNetVarNodePtr(Node);
	}

	FNetVarNodePtr MakeRotation(const FName& Name)
	{
		FNetworkedRotation* Node = new FNetworkedRotation(Name, FRotator::ZeroRotator);
		NetVarTrackRotationAllocation(Node);
		return FNetVarNodePtr(Node);
	}

	FNetVarNodePtr MakeMetadata(const FName& Name)
	{
		FNetworkedObjectPrefabMetadataNode* Node = new FNetworkedObjectPrefabMetadataNode(Name);
		Node->BindChildren();
		return FNetVarNodePtr(Node);
	}

	const FNetworkedObjectBase* AsObject(const FNetworkedVariable* Node)
	{
		return Node != nullptr && Node->Type >= 1 && GNetVarTypeHasChildren.IsValidIndex(Node->Type - 1) && GNetVarTypeHasChildren[Node->Type - 1]
			? static_cast<const FNetworkedObjectBase*>(Node) : nullptr;
	}

	FString StringValue(const FNetworkedVariable* Node)
	{
		return Node != nullptr && Node->Type == GNetVarTypeId_String ? static_cast<const FNetworkedString*>(Node)->Value : FString();
	}
}

// ---- metadata node ----

// 0x144716d10
FNetworkedObjectPrefabMetadataNode::FNetworkedObjectPrefabMetadataNode(const FName& InName)
	: FNetworkedObjectBase(InName, GNetVarTypeId_ObjectMetaData)
{
	Data.bIsInteractable = true; // data ctor defaults (0x1446beda0)
	Data.FolderName = TEXT("");
	Data.OrderPriority = 0;
	IsInteractableChild = nullptr;
	OrderPriorityChild = nullptr;
	FolderNameChild = nullptr;
}

// 0x14471c8c0
void FNetworkedObjectPrefabMetadataNode::BindChildren()
{
	IsInteractableChild = EnsureChild<FNetworkedBool>(this, TEXT("isInteractable"), GNetVarTypeId_Bool, [](const FName& Key)
	{
		FNetVarNodePtr Node = NetVarMakeBoolNode(Key);
		static_cast<FNetworkedBool*>(Node.Get())->Value = true;
		return Node;
	});
	OrderPriorityChild = EnsureChild<FNetworkedNumber>(this, TEXT("orderPriority"), GNetVarTypeId_Number, [](const FName& Key)
	{
		FNetVarNodePtr Node = NetVarMakeNumberNode(Key);
		static_cast<FNetworkedNumber*>(Node.Get())->Value = 0.f;
		return Node;
	});
	FolderNameChild = EnsureChild<FNetworkedString>(this, TEXT("folderName"), GNetVarTypeId_String, [](const FName& Key) { return NetVarMakeStringNode(Key); });
	Data.bIsInteractable = IsInteractableChild->Value;
	Data.OrderPriority = (int32)OrderPriorityChild->Value;
	Data.FolderName = FolderNameChild->Value;
	Flag19 = 1;
}

// ---- prefab node ----

// 0x144716fe0
FNetworkedObjectPrefab::FNetworkedObjectPrefab(const FName& InName)
	: FNetworkedObjectBase(InName, GNetVarTypeId_ObjectPrefab)
{
	Data.Scale = FVector::OneVector; // data ctor 0x1446beda0
	Data.Position = FVector::ZeroVector;
	Data.Rotation = FRotator::ZeroRotator;
	Data.bServerOnly = false;
	Data.Metadata.bIsInteractable = true;
	Data.Metadata.OrderPriority = 0;
	PositionChild = nullptr;
	RotationChild = nullptr;
	ScaleChild = nullptr;
	IdxChild = nullptr;
	ServerDataChild = nullptr;
	GameDataChild = nullptr;
	NameChild = nullptr;
	ServerOnlyChild = nullptr;
	PrefabTypeChild = nullptr;
	ComponentsChild = nullptr;
	Unknown258 = 0;
	OutgoingConnectionsChild = nullptr;
	ReferencesChild = nullptr;
	MetadataChild = nullptr;
}

// 0x14471c8d0 / 0x14471cc50
void FNetworkedObjectPrefab::BindChildren()
{
	auto MakeString = [](const FName& Key) { return NetVarMakeStringNode(Key); };
	NameChild = EnsureChild<FNetworkedString>(this, TEXT("name"), GNetVarTypeId_String, MakeString);
	PrefabTypeChild = EnsureChild<FNetworkedString>(this, TEXT("prefabType"), GNetVarTypeId_String, MakeString);
	PositionChild = EnsureChild<FNetworkedVector3>(this, TEXT("position"), GNetVarTypeId_Vector3, [](const FName& Key) { return MakeVector(Key, FVector::ZeroVector); });
	RotationChild = EnsureChild<FNetworkedRotation>(this, TEXT("rotation"), GNetVarTypeId_Rotation, &MakeRotation);
	ScaleChild = EnsureChild<FNetworkedVector3>(this, TEXT("scale"), GNetVarTypeId_Vector3, [](const FName& Key) { return MakeVector(Key, FVector::OneVector); });
	IdxChild = EnsureChild<FNetworkedString>(this, TEXT("idx"), GNetVarTypeId_String, MakeString);
	ServerDataChild = EnsureChild<FNetworkedObject>(this, TEXT("serverData"), GNetVarTypeId_Object, &MakeObject);
	GameDataChild = EnsureChild<FNetworkedObject>(this, TEXT("gameData"), GNetVarTypeId_Object, &MakeObject);
	ServerOnlyChild = EnsureChild<FNetworkedBool>(this, TEXT("serverOnly"), GNetVarTypeId_Bool, [](const FName& Key) { return NetVarMakeBoolNode(Key); });
	ComponentsChild = EnsureChild<FNetworkedObject>(this, TEXT("components"), GNetVarTypeId_Object, &MakeObject);
	OutgoingConnectionsChild = EnsureChild<FNetworkedObject>(this, TEXT("outgoingConnections"), GNetVarTypeId_Object, &MakeObject);
	ReferencesChild = EnsureChild<FNetworkedObject>(this, TEXT("references"), GNetVarTypeId_Object, &MakeObject);
	MetadataChild = EnsureChild<FNetworkedObjectPrefabMetadataNode>(this, TEXT("__metadata"), GNetVarTypeId_ObjectMetaData, &MakeMetadata);
	MetadataChild->BindChildren();
	DecodeData(); // 0x144721ca0 (tail call)
}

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

	// Components (0x144721800): one entry per component child {script, serverOnly, props {<name>: {key, _value}}}.
	Data.Components.Reset();
	for (const FNetVarNodePtr& ComponentNode : ComponentsChild->Children)
	{
		const FNetworkedObjectBase* Component = AsObject(ComponentNode.Get());
		if (Component == nullptr)
		{
			continue;
		}
		FNetworkedObjectPrefabComponent& Entry = Data.Components.AddDefaulted_GetRef();
		Entry.Key = Component->Name;
		Entry.Script = StringValue(FindChild(Component, TEXT("script")));
		const FNetworkedVariable* ServerOnly = FindChild(Component, TEXT("serverOnly"));
		Entry.bServerOnly = ServerOnly != nullptr && ServerOnly->Type == GNetVarTypeId_Bool && static_cast<const FNetworkedBool*>(ServerOnly)->Value;
		if (const FNetworkedObjectBase* Props = AsObject(FindChild(Component, TEXT("props"))))
		{
			for (const FNetVarNodePtr& PropNode : Props->Children)
			{
				const FNetworkedObjectBase* Prop = AsObject(PropNode.Get());
				if (Prop == nullptr)
				{
					continue;
				}
				FNetworkedObjectPrefabComponentProp& PropEntry = Entry.Props.AddDefaulted_GetRef();
				PropEntry.Key = StringValue(FindChild(Prop, TEXT("key")));
				if (PropEntry.Key.IsEmpty())
				{
					PropEntry.Key = Prop->NameString;
				}
				PropEntry.Value = FindChild(Prop, TEXT("_value"));
			}
		}
	}

	// OutgoingConnections: A (source component) -> B (target idx) -> C (target component) -> D (function) = event (0x1446c94f0 per route).
	Data.OutgoingConnections.Reset();
	for (const FNetVarNodePtr& A : OutgoingConnectionsChild->Children)
	{
		const FNetworkedObjectBase* AObject = AsObject(A.Get());
		for (int32 BIndex = 0; AObject != nullptr && BIndex < AObject->Children.Num(); ++BIndex)
		{
			const FNetworkedObjectBase* BObject = AsObject(AObject->Children[BIndex].Get());
			for (int32 CIndex = 0; BObject != nullptr && CIndex < BObject->Children.Num(); ++CIndex)
			{
				const FNetworkedObjectBase* CObject = AsObject(BObject->Children[CIndex].Get());
				for (int32 DIndex = 0; CObject != nullptr && DIndex < CObject->Children.Num(); ++DIndex)
				{
					const FNetworkedVariable* D = CObject->Children[DIndex].Get();
					FNetworkedObjectPrefabConnection& Route = Data.OutgoingConnections.AddDefaulted_GetRef();
					Route.TargetIdx = BObject->NameString;
					Route.TargetFunction = D->NameString;
					Route.SourceEvent = StringValue(D);
					Route.TargetComponent = CObject->NameString;
					Route.SourceComponent = AObject->NameString;
				}
			}
		}
	}

	// References: Reset 0x14471d180, then per child {name, raw bytes} (0x1446bfd70) emplaced by name (0x14470ad90).
	Data.References.Reset();
	for (const FNetVarNodePtr& R : ReferencesChild->Children)
	{
		FNetworkedObjectPrefabReference Reference;
		Reference.Name = R->Name;
		if (R->Type == GNetVarTypeId_Type6)
		{
			Reference.Bytes = static_cast<const FNetworkedBytes*>(R.Get())->Value;
			Data.References.Add(R->Name, MoveTemp(Reference));
		}
		else if (R->Type == GNetVarTypeId_Object)
		{
			// Older levels store one object per definition ({name, idx, _type, target}) keyed "<idx><_type><target>". They are folded
			// into the external-definitions blob of their target script, so both formats bind the same way.
			const FNetworkedObject* Legacy = static_cast<const FNetworkedObject*>(R.Get());
			auto LegacyString = [Legacy](const TCHAR* Key) -> FString
			{
				const int32* Index = Legacy->ChildIndices.Find(FName(Key));
				const FNetworkedVariable* Child = Index != nullptr && Legacy->Children.IsValidIndex(*Index) ? Legacy->Children[*Index].Get() : nullptr;
				return Child != nullptr && Child->Type == GNetVarTypeId_String ? static_cast<const FNetworkedString*>(Child)->Value : FString();
			};
			const FString Target = LegacyString(TEXT("target"));
			FGuid Id;
			if (Target.IsEmpty() || !FGuid::Parse(LegacyString(TEXT("idx")), Id))
			{
				continue;
			}
			FNetworkedObjectPrefabReference& Blob = Data.References.FindOrAdd(FName(*Target));
			Blob.Name = FName(*Target);
			if (Blob.Bytes.Num() < 9)
			{
				Blob.Bytes = { 2, 1, 0, 0, 0, 0, 0, 0, 0 }; // version 2, int32 1, int32 count
			}
			auto AppendInt = [&Blob](uint32 Value) { Blob.Bytes.Append(reinterpret_cast<const uint8*>(&Value), 4); };
			auto AppendString = [&Blob, &AppendInt](const FString& Value)
			{
				const FTCHARToUTF8 Utf8(*Value);
				AppendInt(Utf8.Length() + 1);
				Blob.Bytes.Append(reinterpret_cast<const uint8*>(Utf8.Get()), Utf8.Length());
				Blob.Bytes.Add(0);
			};
			Blob.Bytes.Add(0x2D);
			Blob.Bytes.Add(0);
			AppendString(LegacyString(TEXT("name")));
			Blob.Bytes.Add(2);
			AppendInt(Id.B);
			AppendInt(Id.C);
			AppendInt(Id.D);
			AppendString(LegacyString(TEXT("_type")));
			int32 Count = 0;
			FMemory::Memcpy(&Count, Blob.Bytes.GetData() + 5, 4);
			++Count;
			FMemory::Memcpy(Blob.Bytes.GetData() + 5, &Count, 4);
		}
		else
		{
			Data.References.Add(R->Name, MoveTemp(Reference));
		}
	}

	Flag19 = 1;
}

// ---- type table entries ----
namespace
{
	FNetworkedObjectPrefab* AsPrefab(FNetworkedVariable* Node)
	{
		return static_cast<FNetworkedObjectPrefab*>(Node);
	}

	// 0x14470a170 / 0x14470a080
	void DestroyNode(FNetworkedVariable* Node)
	{
		delete Node;
	}

	// 0x1447055f0: a new prefab with the source's name and cloned children, re-bound.
	FNetVarNodePtr ClonePrefab(const FNetworkedVariable* Node)
	{
		FNetworkedObjectPrefab* Clone = new FNetworkedObjectPrefab(Node->Name);
		for (const FNetVarNodePtr& Child : static_cast<const FNetworkedObjectBase*>(Node)->Children)
		{
			AddChild(Clone, NetVarCloneNode(Child.Get()));
		}
		Clone->BindChildren();
		return FNetVarNodePtr(Clone);
	}

	FNetVarNodePtr CloneMetadata(const FNetworkedVariable* Node)
	{
		FNetworkedObjectPrefabMetadataNode* Clone = new FNetworkedObjectPrefabMetadataNode(Node->Name);
		for (const FNetVarNodePtr& Child : static_cast<const FNetworkedObjectBase*>(Node)->Children)
		{
			AddChild(Clone, NetVarCloneNode(Child.Get()));
		}
		Clone->BindChildren();
		return FNetVarNodePtr(Clone);
	}

	// 0x14470b300 / 0x14470b2b0 (serialize with name) and 0x14470b8d0 / 0x14470b800 (value) / 0x1447096e0 / 0x144709610 (read): the object entries.
	void SerializeAsObject(FNetVarReadContext* Context, FNetworkedVariable* Node)
	{
		GNetVarSerializeFns[GNetVarTypeId_Object](Context, Node);
	}

	void ValueAsObject(FNetVarReadContext* Context, FNetworkedVariable* Node)
	{
		GNetVarValueFns[GNetVarTypeId_Object](Context, Node);
	}

	void ReadPrefab(FNetVarReadContext* Context, FNetworkedVariable* Node)
	{
		GNetVarReadFns[GNetVarTypeId_Object](Context, Node);
		if (Node->Type == GNetVarTypeId_ObjectPrefab)
		{
			AsPrefab(Node)->BindChildren();
		}
		else
		{
			static_cast<FNetworkedObjectPrefabMetadataNode*>(Node)->BindChildren();
		}
	}

	// 0x144708fc0 / 0x144708ec0: the name, a default node, the object payload, then the binder.
	FNetVarNodePtr DeserializePrefab(FNetVarReadContext* Context)
	{
		FString NameString;
		NetVarReadName(Context, NameString); // 0x14471cf60
		FNetworkedObjectPrefab* Node = new FNetworkedObjectPrefab(FName(NameString.Len(), NameString.GetCharArray().GetData(), FNAME_Add));
		GNetVarReadFns[GNetVarTypeId_Object](Context, Node);
		Node->BindChildren();
		return FNetVarNodePtr(Node);
	}

	FNetVarNodePtr DeserializeMetadata(FNetVarReadContext* Context)
	{
		FString NameString;
		NetVarReadName(Context, NameString);
		FNetworkedObjectPrefabMetadataNode* Node = new FNetworkedObjectPrefabMetadataNode(FName(NameString.Len(), NameString.GetCharArray().GetData(), FNAME_Add));
		GNetVarReadFns[GNetVarTypeId_Object](Context, Node);
		Node->BindChildren();
		return FNetVarNodePtr(Node);
	}

	// 0x14470dd70: decode the data, then the object update (plain subscriptions).
	void PrefabPropertyUpdate(FNetVarSubscriberList* List, FNetworkedVariable* Node, bool bFlag)
	{
		if (Node->Type == GNetVarTypeId_ObjectPrefab)
		{
			AsPrefab(Node)->DecodeData(); // 0x144721ca0
		}
		else
		{
			static_cast<FNetworkedObjectPrefabMetadataNode*>(Node)->BindChildren();
		}
		NetVarInternalPropertyUpdate_Object(List, Node, bFlag);
	}

	// 0x144705cd0 / 0x144705c50: the object equality (children in order, same types, names and values).
	bool EqualAsObject(const FNetworkedVariable* A, const FNetworkedVariable* B)
	{
		return GNetVarEqualFns[GNetVarTypeId_Object](A, B);
	}

	// 0x144708270 / 0x144708260: every child of Src assigned into Dest's child of the same name and type (new children cloned), then re-bound.
	void AssignPrefab(FNetworkedVariable* Dest, const FNetworkedVariable* Src)
	{
		FNetworkedObjectBase* DestObject = static_cast<FNetworkedObjectBase*>(Dest);
		for (const FNetVarNodePtr& SrcChild : static_cast<const FNetworkedObjectBase*>(Src)->Children)
		{
			if (const int32* Index = DestObject->ChildIndices.Find(SrcChild->Name))
			{
				FNetVarNodePtr& DestChild = DestObject->Children[*Index];
				if (DestChild->Type == SrcChild->Type && GNetVarAssignFns.IsValidIndex(SrcChild->Type) && GNetVarAssignFns[SrcChild->Type] != nullptr
					&& !(SrcChild->Type >= 1 && GNetVarTypeHasChildren.IsValidIndex(SrcChild->Type - 1) && GNetVarTypeHasChildren[SrcChild->Type - 1]))
				{
					GNetVarAssignFns[SrcChild->Type](DestChild.Get(), SrcChild.Get());
				}
				else
				{
					DestChild = NetVarCloneNode(SrcChild.Get());
				}
			}
			else
			{
				AddChild(DestObject, NetVarCloneNode(SrcChild.Get()));
			}
		}
		if (Dest->Type == GNetVarTypeId_ObjectPrefab)
		{
			AsPrefab(Dest)->BindChildren();
		}
		else
		{
			static_cast<FNetworkedObjectPrefabMetadataNode*>(Dest)->BindChildren();
		}
	}

	// JSON decoders (0x144709620 / 0x144709560): a default node, the known fields decoded with their types (0x14471cc50: each field read
	// from the {"value": {...}} object through the typed getters 0x144714490 / 0x144714250 / 0x144714010 / 0x144713ba0 / 0x144713960 /
	// 0x144714660 / 0x144713d70), then the binder fills in defaults for missing fields.
	FNetVarNodePtr DecodeField(const TSharedPtr<FJsonObject>& Object, const TCHAR* Field, FNetVarJsonDecoderFn Decoder)
	{
		const TSharedPtr<FJsonValue> Value = Object->TryGetField(Field);
		if (!Value.IsValid())
		{
			return FNetVarNodePtr();
		}
		FNetVarJsonContext Context(Value, Field);
		return Decoder(Context, FName(Field));
	}

	FNetVarNodePtr DecodeGeneric(FNetVarJsonContext& Context, FName Name)
	{
		return NetVarJsonDecodeNode(Context, Name);
	}

	FNetVarNodePtr DecodeMetadataJson(FNetVarJsonContext& Context, FName Name);

	FNetVarNodePtr DecodePrefabJson(FNetVarJsonContext& Context, FName Name)
	{
		FNetworkedObjectPrefab* Node = new FNetworkedObjectPrefab(Name);
		const TSharedPtr<FJsonValue> Value = Context.Value.IsSet() ? Context.Value.GetValue() : TSharedPtr<FJsonValue>();
		const TSharedPtr<FJsonObject> Object = Value.IsValid() && Value->Type == EJson::Object ? Value->AsObject() : TSharedPtr<FJsonObject>();
		if (Object.IsValid())
		{
			const FNetVarJsonDecoderFn* VectorDecoder = GNetVarJsonDecoders.Find(FName(TEXT("NetworkedVector3")));
			const FNetVarJsonDecoderFn* RotationDecoder = GNetVarJsonDecoders.Find(FName(TEXT("NetworkedRotation")));
			const FNetVarJsonDecoderFn* StringDecoder = GNetVarJsonDecoders.Find(FName(TEXT("NetworkedString")));
			const FNetVarJsonDecoderFn* BoolDecoder = GNetVarJsonDecoders.Find(FName(TEXT("NetworkedBool")));
			struct FField { const TCHAR* Name; FNetVarJsonDecoderFn Decoder; };
			const FField Fields[] = {
				{ TEXT("name"), StringDecoder ? *StringDecoder : nullptr },
				{ TEXT("position"), VectorDecoder ? *VectorDecoder : nullptr },
				{ TEXT("rotation"), RotationDecoder ? *RotationDecoder : nullptr },
				{ TEXT("scale"), VectorDecoder ? *VectorDecoder : nullptr },
				{ TEXT("idx"), StringDecoder ? *StringDecoder : nullptr },
				{ TEXT("serverData"), &DecodeGeneric },
				{ TEXT("gameData"), &DecodeGeneric },
				{ TEXT("serverOnly"), BoolDecoder ? *BoolDecoder : nullptr },
				{ TEXT("prefabType"), StringDecoder ? *StringDecoder : nullptr },
				{ TEXT("components"), &DecodeGeneric },
				{ TEXT("outgoingConnections"), &DecodeGeneric },
				{ TEXT("references"), &DecodeGeneric },
				{ TEXT("__metadata"), &DecodeMetadataJson },
			};
			for (const FField& Field : Fields)
			{
				if (Field.Decoder == nullptr)
				{
					continue;
				}
				if (FNetVarNodePtr Child = DecodeField(Object, Field.Name, Field.Decoder))
				{
					AddChild(Node, MoveTemp(Child));
				}
			}
		}
		Node->BindChildren();
		return FNetVarNodePtr(Node);
	}

	FNetVarNodePtr DecodeMetadataJson(FNetVarJsonContext& Context, FName Name)
	{
		FNetworkedObjectPrefabMetadataNode* Node = new FNetworkedObjectPrefabMetadataNode(Name);
		const TSharedPtr<FJsonValue> Value = Context.Value.IsSet() ? Context.Value.GetValue() : TSharedPtr<FJsonValue>();
		if (Value.IsValid() && Value->Type == EJson::Object)
		{
			const TSharedPtr<FJsonObject> Object = Value->AsObject();
			bool bInteractable = true;
			double OrderPriority = 0.0;
			FString FolderName;
			Object->TryGetBoolField(TEXT("isInteractable"), bInteractable);
			Object->TryGetNumberField(TEXT("orderPriority"), OrderPriority);
			Object->TryGetStringField(TEXT("folderName"), FolderName);
			FNetVarNodePtr Interactable = NetVarMakeBoolNode(FName(TEXT("isInteractable")));
			static_cast<FNetworkedBool*>(Interactable.Get())->Value = bInteractable;
			AddChild(Node, MoveTemp(Interactable));
			FNetVarNodePtr Priority = NetVarMakeNumberNode(FName(TEXT("orderPriority")));
			static_cast<FNetworkedNumber*>(Priority.Get())->Value = (float)OrderPriority;
			AddChild(Node, MoveTemp(Priority));
			FNetVarNodePtr Folder = NetVarMakeStringNode(FName(TEXT("folderName")));
			static_cast<FNetworkedString*>(Folder.Get())->Value = FolderName;
			AddChild(Node, MoveTemp(Folder));
		}
		Node->BindChildren();
		return FNetVarNodePtr(Node);
	}

	// Field helpers of the prefab / metadata encoders (0x144715040 string, 0x144715bd0 vector, 0x144715980 rotation, 0x144715290 bool,
	// 0x144714df0 number, 0x1447154e0 object, 0x144715730 metadata): the child of that name (if any) in its plain form, keyed by its name.
	void EncodeField(const TSharedPtr<FJsonObject>& Object, const FNetworkedVariable* Node, const TCHAR* Field, FNetVarJsonVisitFn Visit)
	{
		const FNetworkedVariable* Child = static_cast<const FNetworkedObjectBase*>(Node)->FindChildByName(FName(Field)); // ChildIndices lookup
		if (Child == nullptr)
		{
			return;
		}
		FNetVarJsonContext Encoded{ TSharedPtr<FJsonValue>(), FString() };
		Encoded.Value.Reset();
		if (Visit != nullptr)
		{
			NetVarJsonEncodePlain(Encoded, Child, FString(), Visit);
		}
		else if (Child->Type < GNetVarJsonEncoders.Num() && GNetVarJsonEncoders[Child->Type] != nullptr)
		{
			GNetVarJsonEncoders[Child->Type](Encoded, Child, FString());
		}
		const TSharedPtr<FJsonValue> Value = NetVarJsonEncodedValue(Encoded); // 0x144667c70
		Object->SetField(Encoded.Name, Value.IsValid() ? Value : MakeShared<FJsonValueNull>()); // 0x1411da390
	}

	// 0x14471d660: {"isInteractable", "orderPriority", "folderName"}
	void VisitMetadata(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
	{
		TSharedPtr<FJsonObject> Object = MakeShared<FJsonObject>();
		Out.Value = MakeShared<FJsonValueObject>(Object);
		EncodeField(Object, Node, TEXT("isInteractable"), &NetVarJsonVisitBool); // 0x144715290
		EncodeField(Object, Node, TEXT("orderPriority"), &NetVarJsonVisitNumber); // 0x144714df0
		EncodeField(Object, Node, TEXT("folderName"), &NetVarJsonVisitString);    // 0x144715040
	}

	// 0x14471d910: the prefab fields in shipping order ("name" is written twice in shipping; the second write is the same key)
	void VisitPrefab(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
	{
		TSharedPtr<FJsonObject> Object = MakeShared<FJsonObject>();
		Out.Value = MakeShared<FJsonValueObject>(Object);
		EncodeField(Object, Node, TEXT("name"), &NetVarJsonVisitString);
		EncodeField(Object, Node, TEXT("position"), &NetVarJsonVisitVector3);
		EncodeField(Object, Node, TEXT("rotation"), &NetVarJsonVisitRotation);
		EncodeField(Object, Node, TEXT("scale"), &NetVarJsonVisitVector3);
		EncodeField(Object, Node, TEXT("idx"), &NetVarJsonVisitString);
		EncodeField(Object, Node, TEXT("serverData"), nullptr); // 0x1447154e0
		EncodeField(Object, Node, TEXT("gameData"), nullptr);
		EncodeField(Object, Node, TEXT("name"), &NetVarJsonVisitString);
		EncodeField(Object, Node, TEXT("serverOnly"), &NetVarJsonVisitBool);
		EncodeField(Object, Node, TEXT("prefabType"), &NetVarJsonVisitString);
		EncodeField(Object, Node, TEXT("components"), nullptr);
		EncodeField(Object, Node, TEXT("outgoingConnections"), nullptr);
		EncodeField(Object, Node, TEXT("references"), nullptr);
		EncodeField(Object, Node, TEXT("__metadata"), &VisitMetadata); // 0x144715730
	}

	// D5D0 entries pushed by the registrars: 0x14470b850 (ObjectPrefab -> 0x14470ce90) / 0x14470b780 (ObjectMetaData -> 0x14470cb90), typed
	void EncodePrefabJson(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
	{
		NetVarJsonEncodeTyped(Out, Node, MoveTemp(Name), FName(TEXT("ObjectPrefab")), &VisitPrefab);
	}
	void EncodeMetadataJson(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name)
	{
		NetVarJsonEncodeTyped(Out, Node, MoveTemp(Name), FName(TEXT("ObjectMetaData")), &VisitMetadata);
	}

	void RegisterType(void (*Destroy)(FNetworkedVariable*), FNetVarJsonEncoderFn JsonEncoder, FNetVarJsonDecoderFn JsonDecoder, const TCHAR* TypeName, FNetVarDeserializeFn Deserialize,
		FNetVarCloneFn Clone, uint8& OutTypeId)
	{
		// shipping push order (table matrix in NetworkedVariable.cpp): D570, D5D0, D580, D5F0, D5E0, D610, D600, CD50, CD20, CD30, CD40, CD10, CD00,
		// D620, D630, has-children 1; then the id from GNetVarNextTypeId
		GNetVarDestroyFns.Add(Destroy);
		GNetVarJsonEncoders.Add(JsonEncoder); // D5D0
		GNetVarJsonDecoders.Add(FName(TypeName), JsonDecoder);
		GNetVarSerializeFns.Add(&SerializeAsObject);
		GNetVarDeserializeFns.Add(Deserialize);
		GNetVarValueFns.Add(&ValueAsObject);
		GNetVarReadFns.Add(&ReadPrefab);
		GNetVarPropertyUpdateFns.Add(&PrefabPropertyUpdate);
		GNetVarEqualFns.Add(&EqualAsObject);
		GNetVarAssignFns.Add(&AssignPrefab);
		GNetVarCloneFns.Add(Clone);
		GNetVarTypeHasChildren.Add(true);
		OutTypeId = GNetVarNextTypeId++;
	}
}

void RegisterNetworkedObjectPrefabTypes()
{
	if (GNetVarTypeId_ObjectPrefab != 0)
	{
		return;
	}
	RegisterType(&DestroyNode, &EncodePrefabJson, &DecodePrefabJson, TEXT("ObjectPrefab"), &DeserializePrefab, &ClonePrefab, GNetVarTypeId_ObjectPrefab);        // 0x14470e940
	RegisterType(&DestroyNode, &EncodeMetadataJson, &DecodeMetadataJson, TEXT("ObjectMetaData"), &DeserializeMetadata, &CloneMetadata, GNetVarTypeId_ObjectMetaData); // 0x14470e4f0
}
