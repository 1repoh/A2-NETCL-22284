// @reconstructed
// NetVars JSON loading (shipping source: NetVars\Private\Encoding\JsonEncoding\NetVarJsonEncoder.cpp, from logrec 0x1480236F8).
// Function names are INFERRED (no symbols); signatures follow the binary (by-value FStrings are freed by the callee in shipping).
#pragma once

#include "CoreMinimal.h"
#include "NetworkedVariable.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"

// JSON -> node decoding context (INFERRED name). Shipping sizeof 0x58: ctor 0x14464c210, dtor 0x14464e670 (member dtors, reverse order).
struct NETVARS_API FNetVarJsonContext
{
	// 0x14464c210: all three optionals unset, Value = InValue, Name = InName (the by-value FString is freed by the callee).
	FNetVarJsonContext(const TSharedPtr<FJsonValue>& InValue, FString InName);
	// 0x14464e670
	~FNetVarJsonContext();
	FNetVarJsonContext(const FNetVarJsonContext&) = delete;
	FNetVarJsonContext& operator=(const FNetVarJsonContext&) = delete;

	TOptional<TSharedPtr<void>> Unknown00;          // +0x00 (set flag +0x10). TODO(ida 0x14464c210): role and pointee type unknown; only reset/destroyed here
	TOptional<TSharedPtr<FJsonObject>> Object;      // +0x18 (set flag +0x28) the enclosing {"value": ...} object, when the value came from one
	TOptional<TSharedPtr<FJsonValue>> Value;        // +0x30 (set flag +0x40) the JSON value to decode
	FString Name;                                   // +0x48
};
static_assert(sizeof(FNetVarJsonContext) == 0x58, "shipping sizeof 0x58");

// Per-type JSON decoders keyed by type name (the "type" field). TMap 0x14957D580, filled by the type registrars.
// TODO(ida 0x1447102d0 etc.): the registrar Add()s (keys: FName globals 0x149C08510.., values 0x1447094f0..) are not reconstructed, so the map is empty.
using FNetVarJsonDecoderFn = FNetVarNodePtr (*)(FNetVarJsonContext& Context, FName Name);
extern NETVARS_API TMap<FName, FNetVarJsonDecoderFn> GNetVarJsonDecoders;

// 0x14465b4f0: decodes Context into a node named Name (Name by value in r8). Shipping file of the per-type helpers: BaseEncodings.cpp.
NETVARS_API FNetVarNodePtr NetVarJsonDecodeNode(FNetVarJsonContext& Context, FName Name);

// Per-type "fill from context" helpers (BaseEncodings.cpp in shipping; INFERRED names).
NETVARS_API void NetVarJsonDecodeNumber(FNetVarJsonContext& Context, FNetworkedNumber* Node); // 0x144659830 (BaseEncodings.cpp:26)
NETVARS_API void NetVarJsonDecodeBool(FNetVarJsonContext& Context, FNetworkedBool* Node);     // 0x144659b90 (BaseEncodings.cpp:52)
NETVARS_API void NetVarJsonDecodeString(FNetVarJsonContext& Context, FNetworkedString* Node); // 0x144659ae0 (BaseEncodings.cpp:77)
NETVARS_API void NetVarJsonDecodeObject(FNetVarJsonContext& Context, FNetworkedObject* Node); // 0x14465a060
NETVARS_API void NetVarJsonDecodeArray(FNetVarJsonContext& Context, FNetworkedArray* Node);   // 0x144659c90

// 0x144665c90: reads and parses a JSON file. bOutSuccess / OutInfoMessage carry the shipping messages.
NETVARS_API TSharedPtr<FJsonObject> NetVarReadJsonFile(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage);

// 0x14466ade0: converts a parsed JSON object into a node tree named RootName (or the object's "key" field when RootName is empty).
NETVARS_API FNetVarNodePtr NetVarJsonObjectToNode(TSharedPtr<FJsonObject> JsonObject, bool& bOutSuccess, FString& OutInfoMessage, FString RootName);

// 0x14466a830: NetVarReadJsonFile + NetVarJsonObjectToNode, with an Error log on failure.
// Used by UA2Config::InitParameterTables 0x1454301d0 with FPaths::Combine(ProjectContentDir, "NetVars", "config.json") and RootName "root".
// Shipping's `if (Root) 0x14465c730(Root)` at the caller is the inlined FNetVarNodePtr deleter.
NETVARS_API FNetVarNodePtr NetVarLoadJsonRootObject(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage, FString RootName);
