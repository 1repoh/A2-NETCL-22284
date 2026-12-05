// @reconstructed
// NOTE: NetVars JSON loader (bin0 helper #4). Done: NetVarReadJsonFile 0x144665c90, NetVarLoadJsonRootObject 0x14466a830, NetVarJsonObjectToNode 0x14466ade0 control flow.
// NOTE: (bin0 helper #5) Done: JSON->node converter NetVarJsonDecodeNode 0x14465b4f0, context FNetVarJsonContext (ctor 0x14464c210 / dtor 0x14464e670),
// NOTE:   object children 0x14465a060, number/bool/string decode 0x144659830/0x144659b90/0x144659ae0 (shipping file BaseEncodings.cpp), wired into 0x14466ade0.
// NOTE: Left (TODO(ida)): the decoder-map entries for the "type" branch. (Theo) Done: array nodes (factory 0x144643560, decode 0x144659c90): the
// NOTE:   null child they used to return crashed NetVarJsonDecodeObject on config.json "worldObjects": [] (editor41).
// NOTE: Findings: 0x14467a9c0 / 0x1446683a0 / 0x14467a830 are the inlined FAnsiStringView overloads of FJsonObject::TryGetStringField / HasField / TryGetField
// NOTE:   (shipping source passed ANSI literals); 0x14116ee80 = MakeShared<FJsonValueObject>; 0x1411731a0 = FJsonObject::GetField(FStringView, EJson),
// NOTE:   0x1411726c0 = FJsonValue::AsString, 0x141172430 = AsNumber, 0x141172370 = AsBool, 0x14117c680 = TryGetNumberField(float&), 0x14117b4e0 = TryGetBoolField.
#include "NetVarJsonEncoder.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "HAL/PlatformFileManager.h"
#include "GenericPlatform/GenericPlatformFile.h"
#include "Misc/FileHelper.h"

// 0x144665c90
TSharedPtr<FJsonObject> NetVarReadJsonFile(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage)
{
	if (!FPlatformFileManager::Get().GetPlatformFile().FileExists(*JsonFilePath)) // 0x141015720 / 0x14101a7e0, vtable +0x78
	{
		bOutSuccess = false;
		OutInfoMessage = TEXT("Read Json Failed, Was not able to find file");
		return nullptr;
	}

	FString JsonString = "";
	if (!FFileHelper::LoadFileToString(JsonString, *JsonFilePath)) // 0x1410e81f0 (default hash/read flags: r8 = r9 = 0)
	{
		bOutSuccess = false;
		OutInfoMessage = TEXT("Read Json Failed, Was not able to load the file");
		return nullptr;
	}

	TSharedPtr<FJsonObject> RetJsonObject;
	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(JsonString), RetJsonObject)) // 0x141189f70, 0x14116d670 (flags 0)
	{
		bOutSuccess = false;
		OutInfoMessage = TEXT("Read Json Failed, Was not able to parse the string");
		return nullptr;
	}

	bOutSuccess = true;
	OutInfoMessage = TEXT(""); // &Data (the shared empty TCHAR string)
	return RetJsonObject;
}

// 0x14466ade0
FNetVarNodePtr NetVarJsonObjectToNode(TSharedPtr<FJsonObject> JsonObject, bool& bOutSuccess, FString& OutInfoMessage, FString RootName)
{
	if (!bOutSuccess)
	{
		return FNetVarNodePtr();
	}
	if (!JsonObject.IsValid())
	{
		return FNetVarNodePtr();
	}

	// The three FAnsiStringView overloads below are deprecated in 5.4; shipping calls them (ANSI literals in the source).
PRAGMA_DISABLE_DEPRECATION_WARNINGS
	if (RootName.IsEmpty()) // shipping: Num <= 1
	{
		JsonObject->TryGetStringField("key", RootName); // 0x14467a9c0 
	}

	(void)OutInfoMessage;
	if (JsonObject->HasField("value")) // 0x1446683a0, string 0x1480232e4
	{
		FNetVarJsonContext Context(JsonObject->TryGetField("value"), RootName); // 0x14467a830, 0x14464c210 (RootName copied, 0x140fbd730)
		return NetVarJsonDecodeNode(Context, FName(RootName.Len(), RootName.GetCharArray().GetData())); // 0x141139f60 (FNAME_Add), 0x14465b4f0
	}
	else
	{
		TSharedPtr<FJsonValue> RootValue = MakeShared<FJsonValueObject>(JsonObject); // 0x14116ee80
		FNetVarJsonContext Context(RootValue, RootName);
		return NetVarJsonDecodeNode(Context, FName(RootName.Len(), RootName.GetCharArray().GetData()));
	}
PRAGMA_ENABLE_DEPRECATION_WARNINGS
}

// ---------------------------------------------------------------------------------------------------------------------
// JSON -> node conversion
// ---------------------------------------------------------------------------------------------------------------------

TMap<FName, FNetVarJsonDecoderFn> GNetVarJsonDecoders; // 0x14957D580

// 0x14464c210
FNetVarJsonContext::FNetVarJsonContext(const TSharedPtr<FJsonValue>& InValue, FString InName)
{
	Value = InValue;
	Name = InName;
}

// 0x14464e670 (Name, Value, Object, Unknown00 released by their own destructors)
FNetVarJsonContext::~FNetVarJsonContext()
{
}

// The ANSI-literal field names below hit the FAnsiStringView overloads, deprecated in 5.4. Shipping calls them.
PRAGMA_DISABLE_DEPRECATION_WARNINGS

// 0x144659830 (BaseEncodings.cpp:26)
void NetVarJsonDecodeNumber(FNetVarJsonContext& Context, FNetworkedNumber* Node)
{
	if (Context.Object.IsSet())
	{
		if (!Context.Object.GetValue()->TryGetNumberField("value", Node->Value)) // StringCast 0x140fe4140 + 0x14117c680
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to find \"value\" property in config")); // logrec 0x148023210
		}
	}
	else
	{
		Node->Value = (float)Context.Value.GetValue()->AsNumber(); // 0x141172430, cvtsd2ss
	}
}

// 0x144659b90 (BaseEncodings.cpp:52)
void NetVarJsonDecodeBool(FNetVarJsonContext& Context, FNetworkedBool* Node)
{
	if (Context.Object.IsSet())
	{
		if (!Context.Object.GetValue()->TryGetBoolField("value", Node->Value)) // StringCast 0x140fe4140 + 0x14117b4e0
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to find \"value\" property in config")); // logrec 0x1480232f0
		}
	}
	else
	{
		Node->Value = Context.Value.GetValue()->AsBool(); // 0x141172370
	}
}

// 0x144659ae0 (BaseEncodings.cpp:77)
void NetVarJsonDecodeString(FNetVarJsonContext& Context, FNetworkedString* Node)
{
	if (Context.Object.IsSet())
	{
		if (!Context.Object.GetValue()->TryGetStringField("value", Node->Value)) // 0x14467a9c0
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to find \"value\" property in config")); // logrec 0x148023310
		}
	}
	else
	{
		Node->Value = Context.Value.GetValue()->AsString(); // 0x1411726c0
	}
}

// 0x14465a060
void NetVarJsonDecodeObject(FNetVarJsonContext& Context, FNetworkedObject* Node)
{
	TSharedPtr<FJsonObject> JsonObject = Context.Value.GetValue()->AsObject(); // FJsonValue vtable slot 0, copied
	for (const TPair<FString, TSharedPtr<FJsonValue>>& Field : JsonObject->Values)
	{
		FNetVarJsonContext ChildContext(Field.Value, Field.Key);
		FNetVarNodePtr Child = NetVarJsonDecodeNode(ChildContext, FName(Field.Key.Len(), Field.Key.GetCharArray().GetData())); // 0x141139f60, 0x14465b4f0
		// Shipping keeps the raw child pointer for the key, then moves the owner into Children (+0x88) and adds Name -> index (TSet emplace 0x141031ca0).
		// It also calls GetTypeHash(Child->Name) (0x141145bf0) first and discards the result.
		FNetworkedVariable* ChildNode = Child.Get();
		const int32 ChildIndex = Node->Children.Add(MoveTemp(Child));
		Node->ChildIndices.Add(ChildNode->Name, ChildIndex);
	}
}

// 0x144659c90: one child per array element, named by its index (FString::FromInt -> FName(Len, Data, FNAME_Add) 0x141139f60).
void NetVarJsonDecodeArray(FNetVarJsonContext& Context, FNetworkedArray* Node)
{
	const TArray<TSharedPtr<FJsonValue>> Elements = Context.Value.GetValue()->AsArray(); // 0x141172240, copied (Value read unchecked, as for objects)
	int32 Index = 0;
	for (const TSharedPtr<FJsonValue>& Element : Elements)
	{
		FNetVarJsonContext ChildContext(Element, FString::FromInt(Index));
		const FString IndexString = FString::FromInt(Index);
		FNetVarNodePtr Child = NetVarJsonDecodeNode(ChildContext, FName(IndexString.Len(), IndexString.GetCharArray().GetData())); // 0x14465b4f0
		// Same insert as the object decoder: GetTypeHash(Child->Name) discarded, Children (+0x88) add, then Name -> index (0x141031ca0).
		FNetworkedVariable* ChildNode = Child.Get();
		const int32 ChildIndex = Node->Children.Add(MoveTemp(Child));
		Node->ChildIndices.Add(ChildNode->Name, ChildIndex);
		++Index;
	}
}

// 0x14465b4f0
FNetVarNodePtr NetVarJsonDecodeNode(FNetVarJsonContext& Context, FName Name)
{
	TSharedPtr<FJsonObject> JsonObject;
	if (Context.Object.IsSet())
	{
		JsonObject = Context.Object.GetValue();
	}
	else
	{
		// Shipping reads the value's type without checking Value.IsSet().
		switch (Context.Value.GetValue()->Type)
		{
		case EJson::String:
		{
			FNetVarNodePtr Node = NetVarMakeStringNode(Name); // 0x144643350
			NetVarJsonDecodeString(Context, static_cast<FNetworkedString*>(Node.Get())); // inlined here in shipping
			return Node;
		}
		case EJson::Number:
		{
			FNetVarNodePtr Node = NetVarMakeNumberNode(Name); // inlined here in shipping (Malloc 0x48 ... 0x144647db0)
			NetVarJsonDecodeNumber(Context, static_cast<FNetworkedNumber*>(Node.Get())); // 0x144659830
			return Node;
		}
		case EJson::Boolean:
		{
			FNetVarNodePtr Node = NetVarMakeBoolNode(Name); // inlined here in shipping (Malloc 0x40 ... 0x144647ed0)
			NetVarJsonDecodeBool(Context, static_cast<FNetworkedBool*>(Node.Get())); // 0x144659b90
			return Node;
		}
		case EJson::Array:
		{
			FNetVarNodePtr Node = NetVarMakeArrayNode(Name); // 0x144643560
			NetVarJsonDecodeArray(Context, static_cast<FNetworkedArray*>(Node.Get())); // 0x144659c90
			return Node;
		}
		case EJson::Object:
		{
			FJsonValue* JsonValue = Context.Value.IsSet() ? Context.Value.GetValue().Get() : nullptr; // cmove on the set flag (+0x40)
			JsonObject = JsonValue->AsObject();
			break;
		}
		default:
			return FNetVarNodePtr();
		}
	}

	if (JsonObject->HasField("type")) // 0x1446683a0, string 0x14737bddc
	{
		// Typed value: dispatch to the decoder registered for the type name.
		Context.Object = JsonObject;
		Context.Value = JsonObject->TryGetField("value"); // 0x14467a830, TOptional assign 0x14464ee30
		const TSharedPtr<FJsonValue> TypeField = JsonObject->GetField<EJson::String>("type"); // StringCast 0x140fe4140 + 0x1411731a0(.., EJson::String)
		const FString TypeString = TypeField->AsString(); // 0x1411726c0
		const FName TypeName(TypeString.Len(), TypeString.GetCharArray().GetData()); // 0x141139f60
		return GNetVarJsonDecoders.FindChecked(TypeName)(Context, Name); // inlined lookup on 0x14957D580; shipping has no not-found handling
	}

	if (JsonObject->TryGetField("value")) // 0x14467a830 (temporary, released right away)
	{
		TSharedPtr<FJsonValue> InnerValue = JsonObject->TryGetField("value");
		Context.Object = JsonObject;
		Context.Value = JsonObject->TryGetField("value"); // 0x14464ee30
		switch (InnerValue->Type)
		{
		case EJson::String:
		{
			FNetVarNodePtr Node = NetVarMakeStringNode(Name); // 0x144643350
			NetVarJsonDecodeString(Context, static_cast<FNetworkedString*>(Node.Get())); // 0x144659ae0
			return Node;
		}
		case EJson::Number:
		{
			FNetVarNodePtr Node = NetVarMakeNumberNode(Name); // 0x1446432d0
			NetVarJsonDecodeNumber(Context, static_cast<FNetworkedNumber*>(Node.Get())); // 0x144659830
			return Node;
		}
		case EJson::Boolean:
		{
			FNetVarNodePtr Node = NetVarMakeBoolNode(Name); // 0x1446434e0
			NetVarJsonDecodeBool(Context, static_cast<FNetworkedBool*>(Node.Get())); // 0x144659b90
			return Node;
		}
		case EJson::Array:
		{
			FNetVarNodePtr Node = NetVarMakeArrayNode(Name); // 0x144643560
			NetVarJsonDecodeArray(Context, static_cast<FNetworkedArray*>(Node.Get())); // 0x144659c90
			return Node;
		}
		default:
			break; // object/null "value": falls through to the object node
		}
	}

	// Object node (FNetworkedObject ctor 0x14464b970 inlined: Malloc 0xA0, type 1, vtable 0x148020918).
	FNetworkedObject* ObjectNode = new FNetworkedObject(Name);
	NetVarTrackObjectAllocation(ObjectNode); // 0x144648020
	NetVarJsonDecodeObject(Context, ObjectNode); // 0x14465a060
	return FNetVarNodePtr(ObjectNode);
}

PRAGMA_ENABLE_DEPRECATION_WARNINGS

// 0x14466a830
FNetVarNodePtr NetVarLoadJsonRootObject(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage, FString RootName)
{
	TSharedPtr<FJsonObject> JsonObject = NetVarReadJsonFile(JsonFilePath, bOutSuccess, OutInfoMessage);
	if (!bOutSuccess)
	{
		UE_LOG(LogTemp, Error, TEXT("There was an error loading the json at the path, %s, %s"), *JsonFilePath, *OutInfoMessage); // NetVarJsonEncoder.cpp:245
		return FNetVarNodePtr();
	}
	return NetVarJsonObjectToNode(JsonObject, bOutSuccess, OutInfoMessage, RootName);
}
