// @reconstructed
// NOTE: mc helper #25 / #29 / #39: complete. BeginPlay's three open items are done: (c) UNetVarSystem::LoadJsonFileIntoRef 0x14466a540 (mc #29),
// NOTE:   (a) Store->Data.Name = GetName() (store +0x5A8 = data +0x5A0) and (b) Store->Data.Unknown5C0 = 1 (store +0x5C8) (mc #39, pedis 0x144656313..71).
// NOTE:   Real: default ctor 0x144641ad0 (PrimaryActorTick.bCanEverTick only; configPath = default FString; +0x298 not written).
// NOTE:   EndPlay 0x144662e30 (delete Store through the store deleting dtor 0x1446507c0, Store left dangling, then Super).
// NOTE:   Tick 0x14303e6e0 (shared one-jmp body = Super::Tick, AActor slot 158 0x14351f760). Dtor 0x144650410 is compiler-generated (frees configPath).
// NOTE: Findings: 0x14466a540 = UNetVarSystem "load JSON file into ref" (NetVarReadJsonFile 0x144665c90, LogTemp Error off_148023AC8 when it
// NOTE:   fails, NetVarLoadJsonRootObject 0x14466a830 with "root", then per root child the store's AddPendingNode 0x144672d60 + 0x14467cca0
// NOTE:   (Ref.Id.Local.Index, pending index), then 0x1446716c0 on the system). The store dtor 0x1446507c0 frees data +0x5A0 and +0x5B0 separately.
// NOTE:   UNetVarsManager::LoadJSONIntoRootObject's exec thunk 0x14467ebf0 calls no impl at all (it only copies jsonFilePath by value
// NOTE:   and frees the params), so shipping's body is empty.
#include "ALocalNetworkedVaraibleConfig.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "Misc/Paths.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ALocalNetworkedVaraibleConfig, configPath) == 0x2A0, "ALocalNetworkedVaraibleConfig::configPath +0x2A0");
static_assert(sizeof(ALocalNetworkedVaraibleConfig) == 0x2B0, "ALocalNetworkedVaraibleConfig shipping size 0x2B0");
#endif

// 0x144641ad0 (ictor; the ctor is inlined into it)
ALocalNetworkedVaraibleConfig::ALocalNetworkedVaraibleConfig()
{
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(ALocalNetworkedVaraibleConfig, Store) == 0x298, "ALocalNetworkedVaraibleConfig::Store +0x298 (0x1446562b0, 0x144662e30)");
#endif
	PrimaryActorTick.bCanEverTick = true; // or byte [+0x3A], 2
}

// slot 114, 0x1446562b0
void ALocalNetworkedVaraibleConfig::BeginPlay()
{
	Super::BeginPlay(); // 0x1434f65a0

	Store = new FNetVarStore(); // Malloc 0x670 + 0x14464aa00 (no null check on the result before the next write)
	Store->Data.bUnknown5C2 = 1; // store +0x5CA
	Store->Data.Name = GetName(); // 0x144656313 FName::ToString(NamePrivate) 0x14114d690, move-assigned to store +0x5A8 (0x144656323)
	Store->Data.Unknown5C0 = 1;   // store +0x5C8 (0x144656371)

	const FString ConfigFilePath = FPaths::Combine(FPaths::ProjectContentDir(), configPath); // 0x1411131a0, CombineInternal 0x141101310 (2 parts)

	bool bSuccess = false;
	FString InfoMessage;
	UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x144664960, no null checks

	{
		// The store's root node {1, 0} with the system as holder. Built in place like UNetVarSystem's RootRef temp (0x14464c430):
		// word 0x0100 at +0x40 (Unknown41 = 1), bSkipCache = 1, registered through System->RefTracker (0x144651880), released at scope end (0x144675870).
		const FNetVarId RootId(Store, FNetVarLocalId(1, 0));
		FNetVarRef Root(RootId.GetParentId(false), RootId, System, true); // 0x1446666e0
		Root.Unknown41 = 1;

		System->LoadJsonFileIntoRef(ConfigFilePath, bSuccess, InfoMessage, Root); // 0x1446564c3 -> 0x14466a540 (path copied by value, 0x1446564a5)

		System->InstanceStores.Add(Store); // inlined Add on +0x140 (TArray8_ResizeGrow)
	}
}

// slot 115, 0x144662e30
void ALocalNetworkedVaraibleConfig::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	delete Store; // null-checked call of the store deleting dtor 0x1446507c0(Store, 1); Store is not reset
	Super::EndPlay(EndPlayReason); // tail jmp 0x1434fe890
}

// slot 158, 0x14303e6e0 (one jmp to AActor::Tick 0x14351f760; ICF-shared with AGolfCup::Tick)
void ALocalNetworkedVaraibleConfig::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
