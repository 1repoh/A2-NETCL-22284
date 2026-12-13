// @reconstructed
// NOTE: done (first pass): ctor, Initialize, OnWorldBeginPlay, BeginPlay (vtable slot 95, impl 0x14471a620) structure, BeginDestroy.
// NOTE: helpers identified after the IDA DB rebuild are named at their call sites:
// NOTE:   the 0x168-byte native sandbox runtime object (+0x298), SandboxMigrations.json parsing, prefab/collection loading
// NOTE:   (0x14472C6F0, 0x144726F80, 0x144725100), the "Recompile_Script" net event registration and the recompile timer lambda.
// NOTE: finding: original source file is A2/Source/SandboxEngine/Private/SandboxEngine.cpp (log records).
// NOTE: finding: BeginPlay is a virtual UFUNCTION (exec thunk dispatches through vtable slot 95).
// NOTE: finding: DoesSupportWorldType / ShouldCreateSubsystem / GetWorld slots in the dump are the stock UWorldSubsystem bodies (not overridden).
// NOTE: finding: the UNetVarsManager lookup (sub_14470DC80) has a global override instance (byte_149C08590 / qword_149C08598).
#include "USandboxEngine.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Level.h"
#include "U_Interface_NetVarSystem.h"
#include "NetVarSubscriptionRegistry.h"
#include "AModuleSlot.h"
#include "ULoadedGameMode.h"
#include "ULuauScriptComponent.h"
#include "NetworkedObjectPrefab.h"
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
#include "UNetVarSystem.h"
#include "UNetEventsManager.h"
#include "ULuauVM.h"
#include "UUnrealLuaBridge.h"
#include "ULuauBehavior.h"
#include "UObjectPrefabDefinition.h"
#include "UPrefabComponent.h"
#include "UPrefabFolder.h"
#include "UPrefabsRootDataAsset.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/AssetManager.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Engine/ObjectLibrary.h"
#include "Engine/SCS_Node.h"
#include "Engine/SimpleConstructionScript.h"
#include "JsonObjectConverter.h"
#include "UObject/UObjectIterator.h"
#include "UObject/Package.h"

// ctor 0x144717f80: default constructor (parent constructed without a forwarded FObjectInitializer); besides zero-inits it sets the values below.
USandboxEngine::USandboxEngine()
{
	// ctor 0x144717f80 (shipping; UWorldSubsystem() first)
	MigrationHistory.CurrentMigrationVersion = 1; // +0xA8 (MigrationHistory +0x58, +0x50)
	// NOTE: shipping also stores dword +0x301 = 0x01000000, i.e. byte +0x304 = 1 (between bUnknown303 and bLocalSpectatorMode); no member models it.
}

// slot 88, 0x144724e50
// Consumes the parameters of a call to an unbound native function and returns defaults.
static void SandboxUnboundNativeThunk(UObject* Context, FFrame& Stack, RESULT_DECL)
{
	if (const UFunction* Function = Stack.CurrentNativeFunction)
	{
		for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
		{
			if (It->HasAnyPropertyFlags(CPF_ReturnParm))
			{
				continue;
			}
			void* Temp = FMemory::Malloc(FMath::Max(It->GetSize(), 1), It->GetMinAlignment());
			It->InitializeValue(Temp);
			Stack.StepCompiledIn(Temp, It->GetClass());
			It->DestroyValue(Temp);
			FMemory::Free(Temp);
		}
	}
	P_FINISH;
}

void USandboxEngine::Initialize(FSubsystemCollectionBase& Collection)
{
	// Diagnostic (not shipping): a native UFUNCTION without a bound thunk crashes at a null call when a Blueprint invokes it. Name them and
	// make them no-ops.
	static bool bNativeCheckDone = false;
	if (!bNativeCheckDone)
	{
		bNativeCheckDone = true;
		for (TObjectIterator<UFunction> It; It; ++It)
		{
			if (It->GetNativeFunc() == nullptr)
			{
				UE_LOG(LogTemp, Error, TEXT("Native function without thunk: %s"), *It->GetFullName());
				if (It->HasAnyFunctionFlags(FUNC_Native))
				{
					It->SetNativeFunc(&SandboxUnboundNativeThunk);
				}
			}
		}
	}
	Collection.InitializeDependency<USandboxProjectManager>();

	static bool bStaticInitDone = false; // byte_149C09FDC
	if (!bStaticInitDone)
	{
		// 0x14470e940 ("ObjectPrefab") + 0x14470e4f0 ("ObjectMetaData"): the net var types of the prefab nodes
		RegisterNetworkedObjectPrefabTypes();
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
	// lambda functor 0x148050a18 (Execute 0x14471f8b0) on the manager's one-shot creation event (+0x38): once the system exists, a UFunction
	// delegate to this subsystem's BeginPlay is queued on the system's +0x60 event (AddUFunction 0x1446c4f10), which the authority path of
	// InitNetVarSystem broadcasts right after.
	NetVarsReadyHandle = NetVarsManager->OnNetVarSystemCreated.AddLambda([NetVarsManager, this]()
	{
		NetVarsManager->netVarSystem->Unknown60.AddUFunction(this, FName(TEXT("BeginPlay")));
	}); // handle -> +0x240
}

// 0x1446d4e40: the component template of ComponentClass on ActorClass: the CDO's components first, then the blueprint construction
// scripts up the class chain (null for a non-actor or pending-kill class). Name INFERRED.
static UActorComponent* FindPrefabDefaultComponent(UClass* ActorClass, UClass* ComponentClass)
{
	if (ActorClass == nullptr || !ActorClass->IsChildOf(AActor::StaticClass()) || !IsValid(ActorClass))
	{
		return nullptr;
	}
	if (const AActor* CDO = Cast<AActor>(ActorClass->GetDefaultObject()))
	{
		if (UActorComponent* Component = CDO->FindComponentByClass(ComponentClass))
		{
			return Component;
		}
	}
	for (UBlueprintGeneratedClass* BlueprintClass = Cast<UBlueprintGeneratedClass>(ActorClass); BlueprintClass != nullptr;
		BlueprintClass = Cast<UBlueprintGeneratedClass>(BlueprintClass->GetSuperClass()))
	{
		if (BlueprintClass->SimpleConstructionScript == nullptr)
		{
			continue;
		}
		for (USCS_Node* Node : BlueprintClass->SimpleConstructionScript->GetAllNodes())
		{
			if (Node != nullptr && Node->ComponentTemplate != nullptr && Node->ComponentTemplate->IsA(ComponentClass))
			{
				return Node->ComponentTemplate;
			}
		}
	}
	return nullptr;
}

// 0x14472c6f0
void USandboxEngine::UpdateMigrationState()
{
	// the save path is built in shipping but only the stripped editor branch uses it
	const FString SavePath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("SandboxEngine"), TEXT("SandboxMigrations.json"));
	(void)SavePath;
	TMap<FName, FLuaBlueprintMigrationState> NewStates;
	TMap<FName, uint16> ChangedVersions;
	for (TObjectIterator<UClass> It; It; ++It)
	{
		UClass* Class = *It;
		if (Class->HasAnyClassFlags(CLASS_Abstract) || !Class->IsChildOf(ULuauBehavior::StaticClass())) // class +0xD4 bit 0
		{
			continue;
		}
		ULuauBehavior* DefaultBehavior = Cast<ULuauBehavior>(Class->GetDefaultObject()); // +0x110
		const FName Key(*DefaultBehavior->ComponentName); // +0x360
		const FLuauBehaviorMigrations Migrations = DefaultBehavior->LuauSlot191_GetMigrations(); // vtable +0x5F8
		FLuaBlueprintMigrationState State;
		State.LatestVersion = (uint16)Migrations.Version;
		State.Migrations = Migrations.Migrations; // 0x1446fc140
		NewStates.Add(Key, State);
		const FLuaBlueprintMigrationState* Previous = MigrationHistory.LatestState.LuaBlueprintMigrationStates.Find(Key);
		if (Previous == nullptr || Previous->LatestVersion != State.LatestVersion)
		{
			ChangedVersions.Add(Key, State.LatestVersion);
		}
	}
	MigrationHistory.LatestState.LuaBlueprintMigrationStates = MoveTemp(NewStates); // 0x1446fc4a0 (+0x58)
}

// 0x144726f80
void USandboxEngine::LoadPrefabCollections()
{
	const FString PrefabsPath(TEXT("/Game/A2/Prefabs/"));

	// the CoreObjects collection is looked up first (asset registry, then FAssetData::GetAsset), then replaced by the PrefabsRoot
	// primary asset's collection at the end (both in prefabCollections[0])
	IAssetRegistry& AssetRegistry = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get();
	const FAssetData CoreObjectsData = AssetRegistry.GetAssetByObjectPath(FSoftObjectPath(TEXT("/Game/A2/Prefabs/CoreObjects.CoreObjects")));
	prefabCollections.SetNum(1);
	prefabCollections[0] = Cast<UObjectPrefabCollection>(CoreObjectsData.GetAsset());

	UObjectLibrary* DefinitionLibrary = UObjectLibrary::CreateLibrary(UObjectPrefabDefinition::StaticClass(), false, false); // 0x143c15eb0
	DefinitionLibrary->LoadAssetsFromPath(PrefabsPath); // vtable +0x2E8
	RawPrefabs.Reset();
	TArray<UObjectPrefabDefinition*> LoadedDefinitions;
	DefinitionLibrary->GetObjects<UObjectPrefabDefinition>(LoadedDefinitions); // 0x14470da20
	RawPrefabs.Append(LoadedDefinitions);

	RootFolder = NewObject<UPrefabFolder>(this, FName(TEXT("Root"))); // +0xE0

	// files a definition under the folder path of Object below PrefabsPath (the last path element, the asset itself, is dropped)
	auto FileIntoFolders = [this, &PrefabsPath](UObject* PathObject, UObjectPrefabDefinition* Definition)
	{
		const FString PathName = PathObject->GetPathName();
		FString PackagePath;
		FString ObjectName;
		if (!PathName.Split(TEXT("."), &PackagePath, &ObjectName))
		{
			return false;
		}
		TArray<FString> Folders;
		PackagePath.RightChop(PrefabsPath.Len() - 1).ParseIntoArray(Folders, TEXT("/"), true);
		if (Folders.Num() > 0)
		{
			Folders.RemoveAt(Folders.Num() - 1);
		}
		UPrefabFolder* Folder = RootFolder;
		for (const FString& FolderName : Folders)
		{
			Folder = Folder->FindOrMakeSubFolder(FolderName); // 0x1446d54b0
		}
		Folder->PrefabDefinitions.Add(Definition); // +0x88
		return true;
	};

	TSet<UClass*> DefinedBlueprints;
	for (UObjectPrefabDefinition* Definition : RawPrefabs)
	{
		DefinedBlueprints.Add(Definition->Blueprint.Get()); // +0x30
		UPrefabComponent* PrefabTemplate = Cast<UPrefabComponent>(FindPrefabDefaultComponent(Definition->Blueprint.Get(), UPrefabComponent::StaticClass()));
		Definition->Settings = PrefabTemplate->Settings; // +0x38 <- +0x258, unchecked
		FileIntoFolders(Definition, Definition);
	}

	// prefab blueprints without a definition asset get a transient one
	TArray<UBlueprintGeneratedClass*> Blueprints;
	UObjectLibrary* BlueprintLibrary = UObjectLibrary::CreateLibrary(AActor::StaticClass(), true, false);
	BlueprintLibrary->LoadBlueprintsFromPath(PrefabsPath); // vtable +0x2F8
	BlueprintLibrary->GetObjects<UBlueprintGeneratedClass>(Blueprints); // 0x14470d900
	for (UBlueprintGeneratedClass* BlueprintClass : Blueprints)
	{
		const FString ClassName = BlueprintClass->GetName();
		if (ClassName.Contains(TEXT("SKEL_")) || ClassName.Contains(TEXT("REINST_")) || DefinedBlueprints.Contains(BlueprintClass))
		{
			continue;
		}
		UObjectPrefabDefinition* Definition = NewObject<UObjectPrefabDefinition>(GetTransientPackage());
		UPrefabComponent* PrefabTemplate = Cast<UPrefabComponent>(FindPrefabDefaultComponent(BlueprintClass, UPrefabComponent::StaticClass()));
		if (PrefabTemplate == nullptr)
		{
			OnContentError.Broadcast(FString(TEXT("None")), /* GetPathName(nullptr) */ TEXT("There was an issue loading the level editor asset"),
				TEXT("Failed to load Level Editor Asset")); // 0x14470e370 on +0x338
			continue;
		}
		Definition->Blueprint = BlueprintClass;
		Definition->Settings = PrefabTemplate->Settings;
		if (FileIntoFolders(BlueprintClass, Definition))
		{
			RawPrefabs.Add(Definition); // +0xF8
		}
	}

	// 0x1446da420: UPrefabsRootDataAsset (primary asset type "PrefabsRoot") -> PrefabCollection (+0x30)
	UObjectPrefabCollection* RootCollection = nullptr;
	if (UAssetManager* AssetManager = UAssetManager::GetIfInitialized())
	{
		TArray<FAssetData> RootAssets;
		if (AssetManager->GetPrimaryAssetDataList(FPrimaryAssetType(TEXT("PrefabsRoot")), RootAssets) && RootAssets.Num() > 0)
		{
			if (const UPrefabsRootDataAsset* Root = Cast<UPrefabsRootDataAsset>(RootAssets[0].GetAsset()))
			{
				RootCollection = Root->PrefabCollection;
			}
		}
	}
	prefabCollections.SetNum(1);
	prefabCollections[0] = RootCollection;
}

// slot 95 (NEW game virtual), 0x14471a620
void USandboxEngine::BeginPlay()
{
	// (0x1413726E0 is the inlined NewObject outer/name check)
	LODSystem = NewObject<UPrefabLODSystem>(this);
	LODSystem->SandboxEngine = this;

	GamemodesManager = GetWorld()->GetSubsystem<UGamemodesManager>();          // sub_1446B2DA0 (confirmed)
	SandboxProjectManager = GetWorld()->GetSubsystem<USandboxProjectManager>(); // sub_1446B2FA0 (confirmed)

	// shipping also allocates a 0x168-byte runtime at +0x298 (prefab registry by id, the authority flag +0x159, the world +0xF0) and a
	// 1-byte helper at +0x170; here objectMap / isAuthority / world carry that state.

	UNetVarsManager* NetVarsManager = GetWorld()->GetGameInstance()->GetSubsystem<UNetVarsManager>();

	// shipping +0x178: pointer into the ULuauVM subsystem (+0x460, the VM's native state)
	ULuauVM* LuauVM = GetWorld()->GetSubsystem<ULuauVM>();
	(void)LuauVM;

	const FString MigrationsPath = FPaths::Combine(FPaths::ProjectContentDir() /* 0x1411131a0 */, TEXT("SandboxEngine"), TEXT("SandboxMigrations.json"));
	FString MigrationsJson(TEXT(""));
	if (!FFileHelper::LoadFileToString(MigrationsJson, *MigrationsPath)) // 0x1410e81f0 (FFileHelper::LoadFileToString)
	{
		UE_LOG(LogTemp, Fatal, TEXT("Migrations failed to load, MigrationsLocation = \"%s\""), *MigrationsPath); // SandboxEngine.cpp:423
		return;
	}

	// 0x14470dde0 = FJsonObjectConverter::JsonObjectStringToUStruct<FMigrationHistoryFullState> (0x14400b1b0) into +0x58
	if (!FJsonObjectConverter::JsonObjectStringToUStruct(MigrationsJson, &MigrationHistory, 0, 0))
	{
		UE_LOG(LogTemp, Fatal, TEXT("Migrations failed to parse, MigrationsLocation = \"%s\""), *MigrationsPath); // SandboxEngine.cpp:430
		return;
	}
	UpdateMigrationState(); // 0x14472c6f0
	LoadPrefabCollections(); // 0x144726f80

	if (prefabCollections.Num() != 0 && prefabCollections[0] != nullptr)
	{
		UUnrealLuaBridge* LuaBridge = GEngine->GetEngineSubsystem<UUnrealLuaBridge>(); // shipping +0x168
		(void)LuaBridge;
		UNetVarSystem* NetVarSystem = NetVarsManager->netVarSystem;
		UGamemodesManager* Gamemodes = GetWorld()->GetSubsystem<UGamemodesManager>();

		UWorld* MyWorld = GetWorld();
		isAuthority = MyWorld == nullptr || MyWorld->GetNetMode() != NM_Client;
		// (the native runtime's authority flag at +0x159 receives the same value)

		SetupPrefabTypes(); // 0x144725100
		Gamemodes->Init(this, NetVarSystem); // 0x1446e1af0
		world = GetWorld(); // (runtime +0xF0)
		bEngineStarted = true;
		// (++global sandbox engine counter dword_149C09ACC)

		UNetEventsManager* NetEvents = GetWorld()->GetSubsystem<UNetEventsManager>();
		if (NetEvents != nullptr)
		{
			NetEvents->AddServerListener(this, &USandboxEngine::HandleRecompileScript, FString(TEXT("Recompile_Script"))); // 0x144710ff0
		}

		// lambda 0x14471af90: the first player's view location drives the prefab LOD (60 Hz, rate 0x14939d7e4 = 1/60)
		FTimerDelegate LODDelegate = FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			APlayerController* Controller = GetWorld() != nullptr ? GetWorld()->GetFirstPlayerController() : nullptr;
			if (Controller != nullptr && Controller->PlayerCameraManager != nullptr && LODSystem != nullptr)
			{
				LODSystem->UpdateViewLocation(Controller->PlayerCameraManager->GetCameraLocation()); // 0x1446fe2f0
			}
		});
		GetWorld()->GetTimerManager().SetTimer(RecompileTimerHandle, LODDelegate, 1.0f / 60.0f, true, -1.0f); // 0x143fcc4a0
		return;
	}

	prefabCollections.Empty();
	bHasContentErrors = true; // +0x50: no prefab collection
}

// slot 22, 0x14471a540
void USandboxEngine::BeginDestroy()
{
	// 0x14472a460: the LOD timer is cleared, the engine counter released, the runtime destroyed
	if (UWorld* MyWorld = GetWorld())
	{
		MyWorld->GetTimerManager().ClearTimer(RecompileTimerHandle);
	}
	objectMap.Empty();
	Super::BeginDestroy();
}

TMap<FName, UClass*> USandboxEngine::LuauBehaviorClassesByName; // shipping 0x149581180

namespace
{
	// shipping 0x1446f6ab0: parent links down the collection tree; children without an AssetTexture inherit their parent's.
	void A2SetCollectionParent(UObjectPrefabCollection* Collection, UObjectPrefabCollection* Parent)
	{
		Collection->parentCollection = Parent; // +0x60
		for (UObjectPrefabCollection* Child : Collection->subCollections) // +0x50
		{
			if (Collection->AssetTexture != nullptr && Child->AssetTexture == nullptr) // +0x78
			{
				Child->AssetTexture = Collection->AssetTexture;
			}
			A2SetCollectionParent(Child, Collection);
		}
	}
}

// shipping 0x14472d020
void USandboxEngine::ValidateUniquePrefabIDs()
{
	TMap<FName, TArray<UObjectPrefabDefinition*>> ById;
	for (UObjectPrefabDefinition* Definition : RawPrefabs) // +0xF8
	{
		ById.FindOrAdd(Definition->Settings->UniqueID).Add(Definition); // settings +0xF0
	}
	for (const TPair<FName, TArray<UObjectPrefabDefinition*>>& Pair : ById)
	{
		if (Pair.Value.Num() <= 1)
		{
			continue;
		}
		UE_LOG(LogTemp, Warning, TEXT("Duplicate prefab UniqueID %s:"), *Pair.Key.ToString());
		for (int32 Index = 0; Index < Pair.Value.Num(); ++Index)
		{
			UE_LOG(LogTemp, Warning, TEXT("  %d: %s"), Index, *GetPathNameSafe(Pair.Value[Index]));
		}
		bHasContentErrors = true; // +0x50
	}
}

// shipping 0x144725100
void USandboxEngine::SetupPrefabTypes()
{
	if (bPrefabTypesSetUp) // +0x2F0
	{
		return;
	}
	bPrefabTypesSetUp = true;
	for (UObjectPrefabCollection* Collection : prefabCollections) // +0xE8
	{
		A2SetCollectionParent(Collection, nullptr); // 0x1446f6ab0
		// PLUGIN(imgui): shipping then registers every sub-collection's AssetTexture with the vendor ImGui module ("LE_Asset_" + folderName,
		// module vtable +0x70) into +0x1E0 for the level editor UI, and keeps the root's handle at +0x230; the vendor ImGui plugin source
		// is not staged in this project (Plugins/UnrealImGui/README_VENDOR_A2.txt).
	}
	ValidateUniquePrefabIDs(); // 0x14472d020

	for (UObjectPrefabDefinition* Definition : RawPrefabs)
	{
		if (Definition == nullptr)
		{
			continue;
		}
		// PLUGIN(imgui): AssetTexture thumbnails ("LE_Asset_" + UniqueID) into +0x190, as above.
		if (Definition->Blueprint != nullptr && Definition->Blueprint->IsChildOf(AActor::StaticClass()))
		{
			// Shipping builds (and discards) messages for prefab blueprints without a ULuauBlueprintComponent / UPrefabComponent (0x1446d4e40).
			prefabTypes.Add(Definition->Settings->UniqueID, Definition); // 0x1410a7360, key settings +0xF0
		}
	}

	// Component templates need their class defaults before any prefab spawns.
	for (const TPair<FName, TObjectPtr<UObjectPrefabDefinition>>& Pair : prefabTypes)
	{
		for (const TSubclassOf<ULuauBehavior>& ComponentClass : Pair.Value->Settings->prefabComponents)
		{
			if (ComponentClass != nullptr)
			{
				ComponentClass->GetDefaultObject(); // 0x14122a080
			}
		}
	}

	// Every ULuauBehavior subclass by its ComponentName (Luau component lookup).
	TArray<UClass*> BehaviorClasses;
	GetDerivedClasses(ULuauBehavior::StaticClass(), BehaviorClasses, true); // 0x1412c7040
	for (UClass* BehaviorClass : BehaviorClasses)
	{
		if (const ULuauBehavior* Default = Cast<ULuauBehavior>(BehaviorClass->GetDefaultObject()))
		{
			LuauBehaviorClassesByName.Add(FName(*Default->ComponentName), BehaviorClass); // CDO +0x360
		}
	}
}

// 0x14472a980
AActor* USandboxEngine::SpawnPrefab(const FNetworkedObjectPrefabData& Data, const FNetVarRef& Ref, ULoadedGameMode* Gamemode)
{
	if (Data.bServerOnly && isAuthority) // +0x78 / +0x300
	{
		return nullptr;
	}
	const TObjectPtr<UObjectPrefabDefinition>* Definition = prefabTypes.Find(Data.PrefabType); // +0x108
	if (Definition == nullptr || *Definition == nullptr || Gamemode == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnPrefab: no prefab type '%s' for %s"), *Data.PrefabType.ToString(), *Data.Name);
		return nullptr;
	}
	UClass* ActorClass = (*Definition)->Blueprint.Get(); // +0x30
	UWorld* MyWorld = GetWorld();
	if (ActorClass == nullptr || MyWorld == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnPrefab: prefab type '%s' has no blueprint"), *Data.PrefabType.ToString());
		return nullptr;
	}

	FActorSpawnParameters Params;
	Params.Name = MakeUniqueObjectName(MyWorld->PersistentLevel, ActorClass, FName(*Data.Name)); // name from the data (+0x20)
	Params.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	Params.Owner = Gamemode->AttachedSlot; // +0x320
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn; // 3
	AActor* Actor = MyWorld->SpawnActor<AActor>(ActorClass, Data.Position, Data.Rotation, Params); // 0x143b1c570
	if (Actor == nullptr)
	{
		return nullptr;
	}
	if (Gamemode->parentActor != nullptr)
	{
		Actor->AttachToActor(Gamemode->parentActor, FAttachmentTransformRules::KeepRelativeTransform);
	}
	if (MyWorld->bIsTearingDown)
	{
		return nullptr;
	}
	if (Gamemode->AttachedSlot != nullptr && Gamemode->AttachedSlot->bAllObjectsVisibleAtAllTimes) // slot +0x2FC
	{
		Actor->SetActorHiddenInGame(false);
	}

	UE_LOG(LogTemp, Verbose, TEXT("SpawnPrefab %s (%s) spawned"), *Data.Name, *Data.PrefabType.ToString());
	UPrefabComponent* Prefab = Actor->FindComponentByClass<UPrefabComponent>(); // 0x14476d790
	if (Prefab == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Prefab %s (%s) has no UPrefabComponent"), *Data.Name, *Data.PrefabType.ToString());
		Actor->Destroy();
		return nullptr;
	}
	ULuauScriptComponent* Script = Actor->FindComponentByClass<ULuauScriptComponent>();

	TArray<UStaticMeshComponent*> Meshes;
	Actor->GetComponents(Meshes);
	for (UStaticMeshComponent* Mesh : Meshes)
	{
		Prefab->StaticMeshes.Add(Mesh); // +0x260
	}
	if (Script != nullptr && !Gamemode->ProjectFolder.IsEmpty())
	{
		Script->FolderLocation = FPaths::Combine(Gamemode->ProjectFolder, TEXT("Scripts")); // runner +0xE0
	}

	TArray<ULuauBehavior*> Behaviors;
	Actor->GetComponents(Behaviors);
	for (ULuauBehavior* Behavior : Behaviors)
	{
		Behavior->LuauSlot190_InitComponentName(); // slot 190
		if (Behavior->ComponentName.IsEmpty())
		{
			// Components whose constructor sets no name (their ctors are not all reconstructed) use the name every one of them follows: the
			// class name without U and Component, lowerCamel (UScoreComponent "score", UBallSpawnerComponent "ballSpawner").
			FString Name = Behavior->GetClass()->GetName();
			Name.RemoveFromEnd(TEXT("_C"));
			Name.RemoveFromEnd(TEXT("Component"));
			if (Name.Len() > 0)
			{
				Name[0] = FChar::ToLower(Name[0]);
			}
			Behavior->ComponentName = Name;
		}
		Prefab->CComponentsIDTable.Add(Behavior->ComponentName, Behavior);              // +0x2F0
		Prefab->CComponentsNameTable.Add(Behavior->ComponentName.ToLower(), Behavior);  // +0x340 (0x14471bb90)
	}

	Prefab->actor = Actor;                  // +0x3E8
	Prefab->prefabDefinition = *Definition; // +0x278
	Prefab->RootRef = FNetVarRef(Ref);      // +0x3A0
	Prefab->Gamemode = Gamemode;            // +0x440
	Prefab->scriptComponent = Script;       // +0x280
	Prefab->SetupBehaviors(this);           // 0x1446e05d0
	for (ULuauBehavior* Behavior : Behaviors)
	{
		Behavior->LuauComp = Script;
		Behavior->ObjectPrefabComponent = Prefab;
		Behavior->LoadedGameMode = Gamemode;                // +0x440
		Behavior->ModuleSlot = Gamemode->AttachedSlot;      // +0x448
		Behavior->LuauSlot193_BindPrefab();                 // slot 193
	}
	Prefab->ApplyData(Data);           // 0x1446e3340
	Prefab->NetworkGUId = Data.Idx;    // +0x248

	objectMap.Add(Data.Idx, Prefab);   // +0x2A0
	if (LODSystem != nullptr)
	{
		LODSystem->RegisterPrefab(Prefab); // 0x1446f3690
	}
	if (Script != nullptr)
	{
		Script->LoadPrefabScripts(Prefab);
	}

	// node subscriptions: the prefab data (0x1446eb6d0) and its serverData (0x1446eee50), both run once now
	if (Ref.Holder != nullptr && Ref.Holder->SubscriptionManager != nullptr)
	{
		Ref.Holder->SubscriptionManager->Subscribe(Ref, Prefab, &UPrefabComponent::OnPrefabDataChanged);
	}
	Prefab->OnPrefabDataChanged();

	Prefab->bSpawned = true;             // +0x390
	Gamemode->loadedPrefabs.Add(Prefab); // +0x2C0
	return Actor;
}

// 0x1446efa50 (body)
void USandboxEngine::DespawnPrefab(const FString& Idx, ULoadedGameMode* Gamemode)
{
	const TObjectPtr<UPrefabComponent>* Found = objectMap.Find(Idx);
	if (Found == nullptr || *Found == nullptr)
	{
		return;
	}
	UPrefabComponent* Prefab = *Found;
	if (LODSystem != nullptr && Prefab->LODIndex >= 0 && Prefab->LODIndex < LODSystem->RegisteredPrefabs.Num())
	{
		LODSystem->RegisteredPrefabs[Prefab->LODIndex] = nullptr; // the entry stays (indices are stable), its prefab is cleared
		Prefab->LODIndex = INDEX_NONE;
	}
	if (Gamemode != nullptr)
	{
		Gamemode->loadedPrefabs.Remove(Prefab);
	}
	objectMap.Remove(Idx);
	Prefab->DespawnPrefab();
}

// "Recompile_Script" (0x144710ff0)
void USandboxEngine::HandleRecompileScript()
{
	for (const TPair<FString, TObjectPtr<UPrefabComponent>>& Pair : objectMap)
	{
		UPrefabComponent* Prefab = Pair.Value;
		if (Prefab == nullptr || Prefab->scriptComponent == nullptr)
		{
			continue;
		}
		Prefab->scriptComponent->UnloadScripts();
		Prefab->scriptComponent->LoadPrefabScripts(Prefab);
		if (Prefab->PrefabState == 3)
		{
			Prefab->scriptComponent->BindExternalReferences(Prefab);
			Prefab->scriptComponent->CallScriptFunction("BeginPlay");
		}
	}
}
