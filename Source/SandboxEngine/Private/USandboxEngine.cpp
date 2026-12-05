// @reconstructed
// NOTE: done (first pass): ctor, Initialize, OnWorldBeginPlay, BeginPlay (vtable slot 95, impl 0x14471a620) structure, BeginDestroy.
// NOTE: left: several native helpers could not be identified because the IDA DB was being rebuilt (see TODO(ida ...)):
// NOTE:   the 0x168-byte native sandbox runtime object (+0x298), SandboxMigrations.json parsing, prefab/collection loading
// NOTE:   (0x14472C6F0, 0x144726F80, 0x144725100), the "Recompile_Script" net event registration and the recompile timer lambda.
// NOTE: finding: original source file is A2/Source/SandboxEngine/Private/SandboxEngine.cpp (log records).
// NOTE: finding: BeginPlay is a virtual UFUNCTION (exec thunk dispatches through vtable slot 95).
// NOTE: finding: DoesSupportWorldType / ShouldCreateSubsystem / GetWorld slots in the dump are the stock UWorldSubsystem bodies (not overridden).
// NOTE: finding: the UNetVarsManager lookup (sub_14470DC80) has a global override instance (byte_149C08590 / qword_149C08598).
#include "USandboxEngine.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "Subsystems/SubsystemCollection.h"
#include "UGamemodesManager.h"
#include "USandboxProjectManager.h"
#include "UPrefabLODSystem.h"
#include "UObjectPrefabCollection.h"
#include "UNetVarsManager.h"
#include "UNetEventsManager.h"
#include "ULuauVM.h"
#include "UUnrealLuaBridge.h"

// ctor 0x144717f80: default constructor (parent constructed without a forwarded FObjectInitializer); only zero-inits members.
USandboxEngine::USandboxEngine()
{
}

// slot 88, 0x144724e50
void USandboxEngine::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<USandboxProjectManager>();

	static bool bStaticInitDone = false; // byte_149C09FDC
	if (!bStaticInitDone)
	{
		// TODO(ida 0x14470E940): one-time static registration (unknown, no args)
		// TODO(ida 0x14470E4F0): one-time static registration (unknown, no args)
		bStaticInitDone = true;
	}
}

// slot 91, 0x144729180
void USandboxEngine::OnWorldBeginPlay(UWorld& InWorld)
{
	UGameInstance* GameInstance = GetWorld()->GetGameInstance();
	if (!GameInstance)
	{
		return;
	}
	// sub_14470DC80(GameInstance) = GetSubsystem<UNetVarsManager>() (with global override, see NOTE)
	UNetVarsManager* NetVarsManager = GameInstance->GetSubsystem<UNetVarsManager>();
	// TODO(ida 0x148050A18): binds a lambda capturing `this` to a native multicast delegate at UNetVarsManager+0x38
	// (AddLambda/AddUObject) and stores the returned handle in NetVarsReadyHandle. The delegate member and the lambda body
	// are not reconstructed yet.
	(void)NetVarsManager;
	NetVarsReadyHandle = FDelegateHandle();
}

// slot 95 (NEW game virtual), 0x14471a620
void USandboxEngine::BeginPlay()
{
	// (0x1413726E0 is the inlined NewObject outer/name check)
	LODSystem = NewObject<UPrefabLODSystem>(this);
	LODSystem->SandboxEngine = this;

	GamemodesManager = GetWorld()->GetSubsystem<UGamemodesManager>();          // sub_1446B2DA0 (confirmed)
	SandboxProjectManager = GetWorld()->GetSubsystem<USandboxProjectManager>(); // sub_1446B2FA0 (confirmed)

	// TODO(ida 0x14471a620): allocate the native 0x168-byte sandbox runtime (several TMaps/TSets, back pointer to this at +0x160),
	// store it at shipping +0x298; plus a 1-byte native helper object at +0x170.

	UNetVarsManager* NetVarsManager = GetWorld()->GetGameInstance()->GetSubsystem<UNetVarsManager>();

	// shipping +0x178: pointer into the ULuauVM subsystem (+0x460, the VM's native state)
	ULuauVM* LuauVM = GetWorld()->GetSubsystem<ULuauVM>();
	(void)LuauVM;

	const FString MigrationsPath = FPaths::Combine(FPaths::ProjectContentDir() /* TODO(ida 0x1411131A0): base dir getter */, TEXT("SandboxEngine"), TEXT("SandboxMigrations.json"));
	FString MigrationsJson(TEXT(""));
	if (!FFileHelper::LoadFileToString(MigrationsJson, *MigrationsPath)) // TODO(ida 0x1410E81F0): assumed LoadFileToString
	{
		UE_LOG(LogTemp, Fatal, TEXT("Migrations failed to load, MigrationsLocation = \"%s\""), *MigrationsPath); // SandboxEngine.cpp:423
		return;
	}

	// TODO(ida 0x14470DDE0): parse MigrationsJson into the native migrations struct (shipping +0x58..+0xBF, plus an
	// array of 0x58-byte entries at +0xB0 and an int at +0xA8). On parse failure:
	//   UE_LOG(LogTemp, Fatal, TEXT("Migrations failed to parse, MigrationsLocation = \"%s\""), *MigrationsPath); // SandboxEngine.cpp:430
	// TODO(ida 0x14472C6F0): post-migration step on this
	// TODO(ida 0x144726F80): loads prefab collections (fills prefabCollections)

	if (prefabCollections.Num() != 0 && prefabCollections[0] != nullptr)
	{
		UUnrealLuaBridge* LuaBridge = GEngine->GetEngineSubsystem<UUnrealLuaBridge>(); // shipping +0x168
		(void)LuaBridge;
		UNetVarSystem* NetVarSystem = NetVarsManager->netVarSystem;
		UGamemodesManager* Gamemodes = GetWorld()->GetSubsystem<UGamemodesManager>();

		UWorld* MyWorld = GetWorld();
		isAuthority = MyWorld == nullptr || MyWorld->GetNetMode() != NM_Client;
		// (the native runtime's authority flag at +0x159 receives the same value)

		// TODO(ida 0x144725100): unknown setup step on this
		// TODO(ida 0x1446E1AF0): Gamemodes->Init(this, NetVarSystem) (UGamemodesManager native init)
		(void)Gamemodes;
		(void)NetVarSystem;
		// (native runtime +0xF0 = GetWorld())
		bEngineStarted = true;
		// (++global sandbox engine counter dword_149C09ACC)

		UNetEventsManager* NetEvents = GetWorld()->GetSubsystem<UNetEventsManager>();
		// TODO(ida 0x144710FF0): NetEvents registers a handler for event "Recompile_Script" bound to this
		(void)NetEvents;

		// TODO(ida 0x14471AF90): lambda body; TODO: timer rate is passed in xmm (not visible in decomp)
		FTimerDelegate RecompileDelegate = FTimerDelegate::CreateWeakLambda(this, [this]() {});
		GetWorld()->GetTimerManager().SetTimer(RecompileTimerHandle, RecompileDelegate, 1.0f /* TODO rate */, true, -1.0f);
		return;
	}

	prefabCollections.Empty();
	// TODO: shipping +0x50 byte set to 1 here (native flag, unknown meaning)
}

// slot 22, 0x14471a540
void USandboxEngine::BeginDestroy()
{
	// TODO(ida 0x14472A460): native teardown on this before Super
	Super::BeginDestroy();
}
