// @reconstructed
// NOTE: done (mc helper #19): Serialize(FArchive&) 0x14461fe60, Serialize(FRecord) 0x14461ffe0, GetPrimaryAssetId 0x144610280,
//       ctor (UHT-generated form: ictor 0x1445d7da0 forwards its FObjectInitializer to UPrimaryDataAsset 0x143859230; it only
//       default-constructs Data and clears the TOptional bIsSet at +0x180). Layout asserted below (sizeof 0x188).
// NOTE: done (mc helper #24): the non-reflected TOptional<FLuauBridgeTypeData> at +0x40 (type registry reconstructed in
//       Public\UnrealLuaBridge\LuauBridgeTypeData.h) and both TOptional<T>::Serialize (0x14461f930) calls; the implicit dtor
//       now resets it (0x14461c210).
// NOTE: vftable 0x148014540 vs UPrimaryDataAsset 0x147d11a18 differs only in slots 0 (implicit dtor 0x1445f77f0), 25, 26, 58.
//       Slot 20 (PostLoad 0x141260810) is the parent's, so overrides.json's PostLoad entry is a false positive.
// NOTE: finding: when cooking, Data is rebuilt from a file-static TOptional<T> (0x149c07dc0, atexit dtor 0x1472b0b30) that no
//       shipping code fills; when loading, Data is decoded into the +0x40 member.
// NOTE: the registry's LuaType virtual interface (vtable slots 1..10/11) is still TODO in LuauBridgeTypeData.h; this class
//       only stores and serializes the registry, so it does not depend on it.
#include "UUnrealLuaBridgeDataAsset.h"
#include "Serialization/ArchiveUObjectFromStructuredArchive.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UUnrealLuaBridgeDataAsset, Data) == 0x30, "UUnrealLuaBridgeDataAsset::Data +0x30");
static_assert(STRUCT_OFFSET(UUnrealLuaBridgeDataAsset, BridgeTypeData) == 0x40, "UUnrealLuaBridgeDataAsset TOptional<T> +0x40");
static_assert(sizeof(TOptional<FLuauBridgeTypeData>) == 0x148, "TOptional<FLuauBridgeTypeData> 0x148 (bIsSet +0x140 -> asset +0x180)");
static_assert(sizeof(UUnrealLuaBridgeDataAsset) == 0x188, "UUnrealLuaBridgeDataAsset shipping size 0x188");
#endif

// 0x149c07dc0 (atexit dtor 0x1472b0b30): written into Data when cooking. No shipping code fills it.
static TOptional<FLuauBridgeTypeData> GUnrealLuaBridgeCookTypeData;

// slot 26, 0x14461fe60
void UUnrealLuaBridgeDataAsset::Serialize(FArchive& Ar)
{
	if (Ar.IsCooking()) // CookData (+0x68) != nullptr, 0x14461fe94
	{
		FMemoryWriter Writer(Data); // vftable 0x147357ea8, SetIsSaving(true) 0x141125660, SetIsPersistent(false)
		Writer << GUnrealLuaBridgeCookTypeData; // 0x14461ff1d -> TOptional<T>::Serialize 0x14461f930
	}

	Super::Serialize(Ar); // 0x1412da1d0

	if (Ar.IsLoading()) // ArIsLoading (+0x28 bit 0), 0x14461ff36
	{
		FMemoryReader Reader(Data); // vftable 0x147357c38, SetIsLoading(true) 0x141125630, SetIsPersistent(false)
		Reader << BridgeTypeData; // 0x14461ffb4 -> TOptional<T>::Serialize 0x14461f930
	}
}

// slot 25, 0x14461ffe0: Record.GetUnderlyingArchive() (0x14112d3b0), then the FArchive body above inlined (qualified call).
IMPLEMENT_FSTRUCTUREDARCHIVE_SERIALIZER(UUnrealLuaBridgeDataAsset)

// slot 58, 0x144610280
FPrimaryAssetId UUnrealLuaBridgeDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(FName(TEXT("UnrealLuaBridge")), GetFName());
}
