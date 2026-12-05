// A2ForkCompat: let stock UE 5.4 load cooked *unversioned* packages written by the A2 engine fork.
//
// Unversioned property data addresses properties by their index in the class's property schema
// (UStruct::PropertyLink order, editor-only properties skipped). The fork added UPROPERTYs to a few
// engine classes (found by C:/RE/scripts/diff_reflection.py: shipping reflection vs A2ReflectionDump),
// so every schema index after them is off by one in stock and loading misreads the data
// (e.g. Linker.h:135 asserts when loading /Game/A2/MaterialLibrary/Utility/MM_RenderTop).
//
// For each fork-added property we insert a "sink" FProperty at the same schema position. It is
// transient (tagged save/load and the editor UI ignore it), reads and discards the serialized bytes, and
// never writes its value. Only if the cooked data marks it zero (zero mask) does the loader zero
// ElementSize bytes at its offset. For those properties the offset points at a harmless editor-only field
// (e.g. UMaterial::EditorX). Without one, the property is left non-zeroable.
#include "Modules/ModuleManager.h"
#include "UObject/UnrealType.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Misc/CoreDelegates.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2ForkCompat, Log, All);

class FA2ForkSinkProperty : public FProperty
{
	DECLARE_FIELD(FA2ForkSinkProperty, FProperty, CASTCLASS_None)
public:
	int32 WireBytes = 1;
	void SetSinkOffset(int32 InOffset) { SetOffset_Internal(InOffset); }

	FA2ForkSinkProperty(FFieldVariant InOwner, const FName& InName, EObjectFlags InFlags)
		: FProperty(InOwner, InName, InFlags)
	{
	}

	virtual FString GetCPPType(FString* ExtendedTypeText = nullptr, uint32 CPPExportFlags = 0) const override { return TEXT("uint8"); }
	virtual FString GetCPPTypeForwardDeclaration() const override { return FString(); }
	virtual bool Identical(const void* A, const void* B, uint32 PortFlags = 0) const override { return true; }
	virtual void SerializeItem(FStructuredArchive::FSlot Slot, void* Value, void const* Defaults = nullptr) const override
	{
		// Same wire format the fork's numeric/bool property used: raw little-endian integer of WireBytes.
		switch (WireBytes)
		{
		case 1: { uint8 V = 0; Slot << V; break; }
		case 2: { uint16 V = 0; Slot << V; break; }
		case 4: { uint32 V = 0; Slot << V; break; }
		default: { uint64 V = 0; Slot << V; break; }
		}
	}
	virtual void ExportText_Internal(FString& ValueStr, const void* PropertyValueOrContainer, EPropertyPointerType PointerType, const void* DefaultValue, UObject* Parent, int32 PortFlags, UObject* ExportRootScope = nullptr) const override {}
	virtual const TCHAR* ImportText_Internal(const TCHAR* Buffer, void* ContainerOrPropertyPtr, EPropertyPointerType PointerType, UObject* OwnerObject, int32 PortFlags, FOutputDevice* ErrorText) const override { return Buffer; }
	virtual void CopyValuesInternal(void* Dest, void const* Src, int32 Count) const override {}
	virtual void ClearValueInternal(void* Data) const override {}
	virtual void DestroyValueInternal(void* Dest) const override {}
	virtual void InitializeValueInternal(void* Dest) const override {}
	virtual uint32 GetValueTypeHashInternal(const void* Src) const override { return 0; }
	virtual int32 GetMinAlignment() const override { return 1; }
	virtual bool ContainsObjectReference(TArray<const FStructProperty*>& EncounteredStructProps, EPropertyObjectReferenceType InReferenceType = EPropertyObjectReferenceType::Strong) const override { return false; }
};
IMPLEMENT_FIELD(FA2ForkSinkProperty)

namespace
{
struct FForkProp
{
	const TCHAR* Struct;     // owning class/struct path
	const TCHAR* After;      // shipping predecessor (in TFieldIterator / ChildProperties order)
	const TCHAR* Name;       // fork-added property
	int32 WireBytes;         // bytes the fork serializes for it (bitfield bool = 1, native bool = 1, float = 4, enum byte = 1)
	bool bZeroable;          // could the fork's saver put it in the zero mask? (numerics/native bools: yes, bitfield bools: no)
	const TCHAR* ZeroSink;   // stock editor-only field that may be zeroed in its place (nullptr = none)
};

// From diff_reflection.py (shipping reflection.json vs stock A2ReflectionDump). Keep in shipping order.
const FForkProp GForkProps[] = {
	{ TEXT("/Script/Engine.Material"), TEXT("bIsSky"), TEXT("bXRSoftOcclusions"), 1, false, nullptr },
	{ TEXT("/Script/Engine.Material"), TEXT("bXRSoftOcclusions"), TEXT("XRSoftOcclusionsDepthBias"), 4, true, TEXT("EditorX") },
	{ TEXT("/Script/Engine.WorldSettings"), TEXT("bForceNoPrecomputedLighting"), TEXT("bDontUseLightingScenario"), 1, false, nullptr },
	{ TEXT("/Script/Engine.StereoLayerComponent"), TEXT("bNoAlphaChannel"), TEXT("bBicubicFiltering"), 1, false, nullptr },
	{ TEXT("/Script/Engine.StereoLayerComponent"), TEXT("bBicubicFiltering"), TEXT("bAutoFiltering"), 1, true, nullptr },
	{ TEXT("/Script/Engine.StereoLayerComponent"), TEXT("bAutoFiltering"), TEXT("SuperSamplingType"), 1, true, nullptr },
	{ TEXT("/Script/Engine.StereoLayerComponent"), TEXT("SuperSamplingType"), TEXT("SharpenType"), 1, true, nullptr },
};

FProperty* FindOwnProperty(UStruct* S, FName Name)
{
	for (FField* F = S->ChildProperties; F; F = F->Next)
	{
		if (F->GetFName() == Name) { return CastField<FProperty>(F); }
	}
	return nullptr;
}

void InjectForkProperties(bool bFinal)
{
	int32 Added = 0;
	for (const FForkProp& P : GForkProps)
	{
		UStruct* S = FindObject<UStruct>(nullptr, P.Struct);
		if (S && FindOwnProperty(S, P.Name)) { continue; }
		FProperty* Prev = S ? FindOwnProperty(S, P.After) : nullptr;
		if (!Prev)
		{
			if (bFinal) { UE_LOG(LogA2ForkCompat, Error, TEXT("%s: struct or predecessor %s not found; %s not added"), P.Struct, P.After, P.Name); }
			continue;
		}
		if (S->UnversionedGameSchema)
		{
			UE_LOG(LogA2ForkCompat, Error, TEXT("%s: unversioned schema already cached before %s was added; data already loaded with it may be wrong"), P.Struct, P.Name);
		}

		int32 Offset = 0;
		EPropertyFlags Flags = CPF_Transient | CPF_SkipSerialization;
		int32 ElementSize = P.WireBytes;
		if (P.bZeroable)
		{
			FProperty* Sink = P.ZeroSink ? FindOwnProperty(S, P.ZeroSink) : nullptr;
			if (Sink && Sink->GetSize() >= P.WireBytes)
			{
				Offset = Sink->GetOffset_ForInternal();
				Flags |= CPF_ZeroConstructor | CPF_NoDestructor | CPF_IsPlainOldData;
			}
			else
			{
				// No scratch memory: a zero-masked value would hit a checkf in LoadZero. Classes in this state
				// are not referenced by A2 content (checked with legacypkg imports).
				UE_LOG(LogA2ForkCompat, Log, TEXT("%s.%s: no zero sink, non-zeroable"), P.Struct, P.Name);
			}
		}

		FA2ForkSinkProperty* NewProp = new FA2ForkSinkProperty(S, FName(P.Name), RF_Public | RF_MarkAsNative);
		NewProp->PropertyFlags = Flags;
		NewProp->SetSinkOffset(Offset);
		NewProp->WireBytes = P.WireBytes;
		NewProp->ArrayDim = 1;
		NewProp->ElementSize = ElementSize;
		// Splice into ChildProperties (so any later relink of S or of a subclass keeps it) and into the
		// already-linked PropertyLink chain (shared PropertyLinkNext pointers -> fixes S and all subclasses).
		NewProp->Next = Prev->Next;
		Prev->Next = NewProp;
		NewProp->PropertyLinkNext = Prev->PropertyLinkNext;
		Prev->PropertyLinkNext = NewProp;
		++Added;
	}
	if (Added || bFinal) { UE_LOG(LogA2ForkCompat, Display, TEXT("A2ForkCompat: added %d fork property sink(s)%s"), Added, bFinal ? TEXT(" (final pass)") : TEXT("")); }
}
}

class FA2ForkCompatModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		// PreDefault: Engine's classes are constructed and linked, no cooked game content has loaded yet.
		// Retry once all startup modules are in (structs from modules that load later).
		InjectForkProperties(false);
		FCoreDelegates::OnAllModuleLoadingPhasesComplete.AddStatic(&InjectForkProperties, true);
	}
};
IMPLEMENT_MODULE(FA2ForkCompatModule, A2ForkCompat)
