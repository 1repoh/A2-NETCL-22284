// @reconstructed
// NOTE: Original source: A2\Source\A2\Private\GeneralComponents\A2GameObjectSceneManagerComponent.cpp (log record 0x14855d100, line 567).
// NOTE: Done: RegisterGameObjectNoManager (0x1453f3780), UnregisterGameObjectNoManager (0x145404900).
// NOTE: (mc #60) Done: ctor 0x1453d7880, BeginPlay 0x1446cc040 (Super only), EndPlay 0x1453e8320, TickComponent 0x1453fbad0
// NOTE:   (vtable 0x14847c7f0 slot 121; 0x14847c538 + 208*8 in the brief is the same entry counted from the renderer's vtable),
// NOTE:   RegisterGameObject 0x1453f33a0 (+ renderer predicate 0x1453d9c80), UnregisterGameObject 0x145404810,
// NOTE:   EnsureActorForRendering 0x1453ed770, CreateRenderer 0x1453e7470, UpdateRendererInstanceCounts 0x1453e15e0,
// NOTE:   the two console variables (static initializers 0x140f088d0 / 0x140f089d0).
// NOTE: Findings: 0x1453db840 = UA2BatchableStaticMeshComponent batch matrix (see UA2SceneGameObject.cpp); 0x1453eacd0 =
// NOTE:   UA2SceneGameObject::GetInstanceTransform; 0x1437f3540 = USceneComponent::SetWorldTransform; 0x143723c40 = RegisterComponent;
// NOTE:   0x1437279b0 = SetCanEverAffectNavigation; 0x14351b8b0 = AActor::SetActorTransform; 0x1437bfa20 = NewObject<USceneComponent>;
// NOTE:   0x143f1f3e0 = UStaticMesh::GetNumLODs; 0x143f1f440 / 0x143f1f4e0 = FStaticMeshLODResources::GetNumTriangles / GetNumVertices.
// NOTE: LightingScale (ISM +0x584) is written only when GameObjectScene is not empty and a2.rendering.GameObjectSceneFreezeRendering is 0.
// NOTE: The two inline USceneComponent::bWantsOnUpdateTransform clears (protected bitfield) go through FSceneComponentAccess below;
// NOTE:   the batchable matrix is A2GetBatchableStaticMeshMatrix 0x1453db840.
#include "UA2GameObjectSceneManagerComponent.h"
#include "AAxGameState.h"
#include "UA2BatchableStaticMeshComponent.h"
#include "UA2CharacterLightingSettings.h"
#include "UA2CosmeticInterface.h"
#include "UA2CosmeticLoadout.h"
#include "UA2GameInstance.h"
#include "UA2InstancedStaticMeshComponent.h"
#include "UA2SceneGameObject.h"
#include "UA2SceneGameObjectRenderer.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "HAL/IConsoleManager.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "StaticMeshResources.h"
#include "UObject/Package.h"

namespace
{
	// USceneComponent::bWantsOnUpdateTransform is protected in UE 5.4; shipping clears the bit inline. Access through a derived type
	// (never instantiated) is the only way to write a protected bitfield of another object.
	struct FSceneComponentAccess : public USceneComponent
	{
		static void ClearWantsOnUpdateTransform(USceneComponent* Component)
		{
			static_cast<FSceneComponentAccess*>(Component)->bWantsOnUpdateTransform = false;
		}
	};
}

static bool GGameObjectSceneEnableRendering = true; // shipping byte_1495DF4E8 (static init 0x140f088d0)
static FAutoConsoleVariableRef CVarGameObjectSceneEnableRendering(
	TEXT("a2.rendering.GameObjectSceneEnableRendering"),
	GGameObjectSceneEnableRendering,
	TEXT("Toggles gameobject scene rendering."),
	ECVF_Default);

static bool GGameObjectSceneFreezeRendering = false; // shipping byte_149C5C650 (static init 0x140f089d0)
static FAutoConsoleVariableRef CVarGameObjectSceneFreezeRendering(
	TEXT("a2.rendering.GameObjectSceneFreezeRendering"),
	GGameObjectSceneFreezeRendering,
	TEXT("Freezes game object scene rendering."),
	ECVF_Default);

namespace
{
	// 12-byte element of TickComponent's visible list.
	struct FGameObjectSceneVisibleEntry
	{
		int32 GameObjectIndex;  // +0x0 index into GameObjectScene
		int32 LOD;              // +0x4 always 0
		float Unknown08;        // +0x8 always 1.0f (never read)
	};
}

// 0x1453d7880
UA2GameObjectSceneManagerComponent::UA2GameObjectSceneManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;           // +0x42 |= 2
	bEnableGameObjectScene = true;                      // +0xE8 = 1
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork; // +0x40 = 5
	ActorForRendering = nullptr;
	SceneGameObjectRenderers.Reserve(8);                // 0x140fb5740 when Max < 8
}

// 0x1446cc040: tail jump to UActorComponent::BeginPlay (shared ICF thunk).
void UA2GameObjectSceneManagerComponent::BeginPlay()
{
	Super::BeginPlay();
}

// 0x1453e8320 (shared with UA2CharacterSceneManagerComponent::EndPlay: both clear the +0xB8 array)
void UA2GameObjectSceneManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x143715a90
	SceneGameObjectRenderers.Empty();
}

// 0x1453fbad0
void UA2GameObjectSceneManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14372c3c0

	if (GameObjectScene.Num() == 0 || GGameObjectSceneFreezeRendering == true)
	{
		return;
	}

	// The game instance holds the view origin (+0x410) and frustum (+0x210); shipping does not null-check it.
	UWorld* World = GetWorld();
	UA2GameInstance* GameInstance = World ? World->GetGameInstance<UA2GameInstance>() : nullptr;

	int32 MaxLODs = 0;
	for (UA2SceneGameObjectRenderer* Renderer : SceneGameObjectRenderers)
	{
		MaxLODs = FMath::Max(Renderer->LODStats.Num(), MaxLODs);
		for (FCharacterSceneLODStats& Stat : Renderer->LODStats) // inlined reset (same as 0x1453f4120): +0x8/+0xC stay
		{
			Stat.NumInstances = 0;
			Stat.Unknown04 = 0;
			Stat.BudgetedTriangles = 0;
			Stat.BudgetedVertices = 0;
			Stat.DesiredTriangles = 0;
			Stat.DesiredVertices = 0;
		}
	}

	TArray<FCharacterSceneLODStats> FrameTotals;
	FrameTotals.AddZeroed(MaxLODs);
	for (FCharacterSceneLODStats& Stat : FrameTotals)
	{
		Stat.NumInstances = 0;
		Stat.Unknown04 = 0;
		Stat.BudgetedTriangles = 0;
		Stat.BudgetedVertices = 0;
		Stat.DesiredTriangles = 0;
		Stat.DesiredVertices = 0;
	}

	TArray<FGameObjectSceneVisibleEntry> VisibleEntries;
	VisibleEntries.Reserve(GameObjectScene.Num()); // 0x1453f4960

	const FVector ViewOrigin = GameInstance->ViewOrigin;
	for (int32 Index = 0; Index < GameObjectScene.Num(); ++Index)
	{
		UA2SceneGameObject* GameObject = GameObjectScene[Index];
		GameObject->bVisibleThisFrame = false;
		AActor* Owner = GameObject->Owner.Get();
		if (Owner == nullptr || GameObject->Mesh.Get() == nullptr)
		{
			GameObjectScene.RemoveAtSwap(Index);
			--Index;
			continue;
		}

		FVector Location;
		if (UA2BatchableStaticMeshComponent* Batchable = Cast<UA2BatchableStaticMeshComponent>(GameObject->Mesh.Get()))
		{
			const FMatrix Matrix = A2GetBatchableStaticMeshMatrix(Batchable); // 0x1453db840
			Location = FVector(FVector3f(Matrix.GetOrigin()));              // cvtpd2ps / cvtps2pd round trip
		}
		else
		{
			Location = GameObject->Mesh.Get()->GetComponentLocation(); // ComponentToWorld +0x1F0
		}

		UA2SceneGameObjectRenderer* Renderer = GameObject->Renderer;
		Renderer->StaticMesh.Get(); // shipping calls FWeakObjectPtr::Get here and discards the result
		const float DistanceSquared = (ViewOrigin - Location).SizeSquared();
		UStaticMeshComponent* MeshA = GameObject->Mesh.Get();
		UStaticMeshComponent* MeshB = GameObject->Mesh.Get();
		const float MaxDrawDistanceSquared = MeshB->CachedMaxDrawDistance * MeshA->CachedMaxDrawDistance;
		if ((MaxDrawDistanceSquared > 0.0001f && DistanceSquared > MaxDrawDistanceSquared) || Owner->IsHidden())
		{
			continue;
		}

		UA2BatchableStaticMeshComponent* BatchableForScale = Cast<UA2BatchableStaticMeshComponent>(GameObject->Mesh.Get());
		const FVector Scale = BatchableForScale ? BatchableForScale->GetComponentScale() : GameObject->Mesh.Get()->GetComponentScale();
		const float Radius = (float)Scale.GetMax() * Renderer->BoundsRadius;
		if (!GameInstance->ViewFrustum.IntersectSphere(Location, Radius)) // 0x14382e010
		{
			continue;
		}

		GameObject->bVisibleThisFrame = true;
		// Shipping adds LOD 0's per-instance triangles/vertices to the frame totals twice (two add pairs on FrameTotals[0], 0x1453fbf5d..
		// 0x1453fbf7c) and counts the instance once in the totals and once in the renderer. The totals are never read afterwards.
		const int32 NumTriangles = Renderer->LODStats[0].NumTriangles;
		const int32 NumVertices = Renderer->LODStats[0].NumVertices;
		FrameTotals[0].BudgetedTriangles += NumTriangles;
		FrameTotals[0].BudgetedVertices += NumVertices;
		++FrameTotals[0].NumInstances;
		FrameTotals[0].BudgetedTriangles += NumTriangles;
		FrameTotals[0].BudgetedVertices += NumVertices;
		++Renderer->LODStats[0].NumInstances;

		FGameObjectSceneVisibleEntry& Visible = VisibleEntries.AddDefaulted_GetRef(); // grow 0x1414509d0
		Visible.GameObjectIndex = Index;
		Visible.LOD = 0;
		Visible.Unknown08 = 1.0f;
	}

	if (!GGameObjectSceneEnableRendering)
	{
		VisibleEntries.Empty();
	}

	UpdateRendererInstanceCounts(); // 0x1453e15e0

	for (int32 VisibleIndex = 0; VisibleIndex < VisibleEntries.Num(); ++VisibleIndex)
	{
		const FGameObjectSceneVisibleEntry& Visible = VisibleEntries[VisibleIndex];
		UA2SceneGameObject* GameObject = GameObjectScene[Visible.GameObjectIndex];
		UA2SceneGameObjectRenderer* Renderer = GameObject->Renderer;
		if (GameObject->bVisibleThisFrame != true || GameObject->Owner.Get() == nullptr)
		{
			continue;
		}

		const int32 LOD = Visible.LOD;
		FA2InstancedStaticMeshInstance* Instance = Renderer->ISMComponent->GetInstance(LOD, Renderer->InstanceCountPerLOD[LOD]); // 0x1451ef5a0
		if (Instance == nullptr)
		{
			continue;
		}

		// Transposed 3x4: each row is one matrix column, translation in the 4th float.
		const FMatrix44f Matrix = GameObject->GetInstanceTransform(); // 0x1453eacd0
		float* Transform = Instance->Transform;
		Transform[0] = Matrix.M[0][0];
		Transform[1] = Matrix.M[1][0];
		Transform[2] = Matrix.M[2][0];
		Transform[3] = Matrix.M[3][0];
		Transform[4] = Matrix.M[0][1];
		Transform[5] = Matrix.M[1][1];
		Transform[6] = Matrix.M[2][1];
		Transform[7] = Matrix.M[3][1];
		Transform[8] = Matrix.M[0][2];
		Transform[9] = Matrix.M[1][2];
		Transform[10] = Matrix.M[2][2];
		Transform[11] = Matrix.M[3][2];

		if (Renderer->bHasCosmetic)
		{
			if (UA2CosmeticLoadout* Loadout = GameObject->CosmeticLoadout.Get())
			{
				Instance->SetCustomData(0, Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::BaseColor)); // 0x1451f1480
				FVector4f MaskColor1 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor1);
				MaskColor1.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BlinkValue);
				Instance->SetCustomData(1, MaskColor1);
				FVector4f MaskColor2 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor2);
				MaskColor2.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::CommsValue);
				Instance->SetCustomData(2, MaskColor2);
				Instance->SetCustomData(3, Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor3));
				const FVector2D MaskAtlasUVOffsets = Loadout->GetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::MaskAtlasUVOffsets);
				const FVector2D NumberAtlasUVOffsets = Loadout->GetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::NumberAtlasUVOffsets);
				Instance->SetCustomData4(FVector4f((float)MaskAtlasUVOffsets.X, (float)MaskAtlasUVOffsets.Y,
					(float)NumberAtlasUVOffsets.X, (float)NumberAtlasUVOffsets.Y)); // 0x1451f1550
			}
		}
		++Renderer->InstanceCountPerLOD[LOD];
	}

	// The only shipping writer of UA2InstancedStaticMeshComponent::LightingScale (+0x584).
	const float CharacterLightingScale = GetDefault<UA2CharacterLightingSettings>()->CharacterLightingScale; // +0x38
	for (UA2SceneGameObjectRenderer* Renderer : SceneGameObjectRenderers)
	{
		Renderer->ISMComponent->LightingScale = Renderer->bIsBatchable ? CharacterLightingScale : 1.0f;
		Renderer->ISMComponent->FlushInstanceData(); // 0x1451ee1a0
	}
}

// 0x1453e15e0
void UA2GameObjectSceneManagerComponent::UpdateRendererInstanceCounts()
{
	for (UA2SceneGameObjectRenderer* Renderer : SceneGameObjectRenderers)
	{
		const int32 NumLODs = Renderer->LODStats.Num();
		TArray<int32> InstanceCounts;
		InstanceCounts.AddZeroed(NumLODs);
		if (GGameObjectSceneEnableRendering == true)
		{
			for (int32 LODIndex = 0; LODIndex < NumLODs; ++LODIndex)
			{
				InstanceCounts[LODIndex] = Renderer->LODStats[LODIndex].NumInstances;
			}
		}
		Renderer->InstanceCountPerLOD.SetNumZeroed(0, EAllowShrinking::No);
		Renderer->InstanceCountPerLOD.AddZeroed(NumLODs);
		Renderer->ISMComponent->SetInstanceCounts(InstanceCounts); // 0x1451ec1d0
	}
}

// 0x1453ed770
void UA2GameObjectSceneManagerComponent::EnsureActorForRendering()
{
	if (ActorForRendering != nullptr)
	{
		return;
	}

	const FName Tag(TEXT("CharacterLightingLocation"));
	TArray<AActor*> TaggedActors;
	UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), AActor::StaticClass(), Tag, TaggedActors); // 0x14391cfd0
	if (TaggedActors.Num() != 0)
	{
		ActorForRendering = TaggedActors[0];
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("A2 WARNING: No actor with tag 'CharacterLightingLocation'. Defaulting to the character lighting location set in the A2 Game State blueprint."));
	FActorSpawnParameters SpawnParams; // 0x1440299f0
	SpawnParams.Owner = GetOwner();
	const FTransform SpawnTransform(FRotator::ZeroRotator, ActorForRenderingLocation);
	ActorForRendering = GetWorld()->SpawnActor(AActor::StaticClass(), &SpawnTransform, SpawnParams); // 0x143abb120

	USceneComponent* Root = NewObject<USceneComponent>(ActorForRendering, FName(TEXT("A2 Game Object Scene Component - Root"))); // 0x1437bfa20
	Root->RegisterComponent();                     // 0x143723c40
	Root->SetWorldTransform(FTransform::Identity); // 0x1437f3540
	FSceneComponentAccess::ClearWantsOnUpdateTransform(Root); // 0x1453ed942: +0x192 &= ~0x08 (inline)
	Root->bNavigationRelevant = false;             // +0x92 &= ~0x20
	Root->SetCanEverAffectNavigation(false);       // 0x1437279b0
	ActorForRendering->SetRootComponent(Root);     // 0x14351e670
	ActorForRendering->SetActorTransform(SpawnTransform); // 0x14351b8b0
}

// 0x1453e7470
UA2SceneGameObjectRenderer* UA2GameObjectSceneManagerComponent::CreateRenderer(UStaticMeshComponent* A2StaticMeshComponent, bool bHasCosmetic, bool bIsBatchable)
{
	UStaticMesh* StaticMesh = A2StaticMeshComponent->GetStaticMesh();
	if (StaticMesh == nullptr)
	{
		return nullptr;
	}
	const int32 NumLODs = StaticMesh->GetNumLODs(); // 0x143f1f3e0
	if (NumLODs == 0)
	{
		return nullptr;
	}

	EnsureActorForRendering(); // 0x1453ed770

	const FName ComponentName(*FString::Printf(TEXT("Instanced Static Mesh Component - %s"),
		*MakeUniqueObjectName(this, UA2InstancedStaticMeshComponent::StaticClass(), FName(NAME_Package)).ToString())); // 0x14137e1f0
	UA2InstancedStaticMeshComponent* ISMComponent = NewObject<UA2InstancedStaticMeshComponent>(ActorForRendering, ComponentName);
	ISMComponent->RegisterComponent();                     // 0x143723c40
	ISMComponent->SetWorldTransform(FTransform::Identity); // 0x1437f3540
	FSceneComponentAccess::ClearWantsOnUpdateTransform(ISMComponent); // 0x1453e7648: +0x192 &= ~0x08 (inline)
	ISMComponent->bNavigationRelevant = false;             // +0x92 &= ~0x20
	ISMComponent->SetCanEverAffectNavigation(false);       // 0x1437279b0
	ISMComponent->SetGenerateOverlapEvents(false);         // 0x1437a72b0
	ISMComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision); // vtable +0x730
	ISMComponent->AttachToComponent(ActorForRendering->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform); // vtable +0x4B8
	ISMComponent->InitFromStaticMeshComponent(A2StaticMeshComponent, bHasCosmetic); // 0x1451f00d0

	UMaterialInterface* Material = A2StaticMeshComponent->GetStaticMesh()->GetMaterial(0); // 0x143f1f0a0
	if (UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(Material))
	{
		Material = MID->Parent;
	}

	UA2SceneGameObjectRenderer* Renderer = NewObject<UA2SceneGameObjectRenderer>(GetTransientPackage());
	Renderer->ISMComponent = ISMComponent;
	Renderer->StaticMesh = StaticMesh;
	Renderer->Material = Material;
	Renderer->SourceComponent = A2StaticMeshComponent;
	Renderer->bHasCosmetic = bHasCosmetic;
	Renderer->bIsBatchable = bIsBatchable;
	Renderer->LODStats.AddZeroed(NumLODs); // 0x1453dbfd0
	FStaticMeshRenderData* RenderData = StaticMesh->GetRenderData(); // 0x143f1feb0
	for (int32 LODIndex = 0; LODIndex < NumLODs; ++LODIndex)
	{
		Renderer->LODStats[LODIndex].NumTriangles = RenderData->LODResources[LODIndex].GetNumTriangles(); // 0x143f1f440
		Renderer->LODStats[LODIndex].NumVertices = RenderData->LODResources[LODIndex].GetNumVertices();   // 0x143f1f4e0
	}
	const FBoxSphereBounds MeshBounds = StaticMesh->GetBounds(); // 0x143f1e110
	Renderer->Bounds = MeshBounds;
	Renderer->BoundsRadius = MeshBounds.SphereRadius;
	return Renderer;
}

// native thunk 0x1452e43a0
// impl 0x1453f33a0
void UA2GameObjectSceneManagerComponent::RegisterGameObject(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics)
{
	if (!bEnableGameObjectScene || A2StaticMeshComponent == nullptr)
	{
		return;
	}
	if (A2StaticMeshComponent->GetStaticMesh() == nullptr)
	{
		return;
	}

	AActor* Owner = A2StaticMeshComponent->GetOwner();
	for (int32 Index = 0; Index < GameObjectScene.Num(); ++Index)
	{
		UA2SceneGameObject* Existing = GameObjectScene[Index];
		if (Existing->Owner == Owner && Existing->Mesh == A2StaticMeshComponent) // 0x141e26ae0
		{
			return;
		}
	}

	UA2CosmeticLoadout* Loadout = nullptr;
	bool bHasCosmetic = false;
	if (bNeedsCosmetics == true)
	{
		// The batchable component carries its own loadout; anything else asks its owner (GetInterfaceAddress 0x1413797c0).
		UObject* CosmeticSource = Cast<UA2BatchableStaticMeshComponent>(A2StaticMeshComponent) ? (UObject*)A2StaticMeshComponent : (UObject*)Owner;
		if (IA2CosmeticInterface* Cosmetic = Cast<IA2CosmeticInterface>(CosmeticSource))
		{
			Loadout = Cosmetic->GetCosmeticLoadout(); // interface vtable +0x10
			bHasCosmetic = Loadout != nullptr;
		}
	}

	UMaterialInterface* Material = A2StaticMeshComponent->GetStaticMesh()->GetMaterial(0); // 0x143f1f0a0
	if (UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(Material))
	{
		Material = MID->Parent;
	}
	const bool bIsBatchable = Cast<UA2BatchableStaticMeshComponent>(A2StaticMeshComponent) != nullptr;

	// 0x1453d9c80: the predicate captures {component, material, bHasCosmetic, bIsBatchable} by value.
	TObjectPtr<UA2SceneGameObjectRenderer>* Found = SceneGameObjectRenderers.FindByPredicate(
		[A2StaticMeshComponent, Material, bHasCosmetic, bIsBatchable](const UA2SceneGameObjectRenderer* Candidate)
		{
			UStaticMesh* ComponentMesh = A2StaticMeshComponent->GetStaticMesh();
			const bool bSameMesh = Candidate->StaticMesh.Get()->GetName() == ComponentMesh->GetName(); // FString ==, case-insensitive
			const bool bSameMaterial = Candidate->Material == Material;
			return bSameMesh && bSameMaterial && bHasCosmetic == Candidate->bHasCosmetic && bIsBatchable == Candidate->bIsBatchable;
		});

	UA2SceneGameObjectRenderer* Renderer;
	if (Found != nullptr)
	{
		Renderer = *Found;
		if (Renderer == nullptr)
		{
			return;
		}
	}
	else
	{
		Renderer = CreateRenderer(A2StaticMeshComponent, bHasCosmetic, bIsBatchable); // 0x1453e7470
		if (Renderer == nullptr)
		{
			return;
		}
		SceneGameObjectRenderers.Add(Renderer);
	}

	UA2SceneGameObject* GameObject = NewObject<UA2SceneGameObject>(GetTransientPackage());
	GameObject->Owner = Owner;
	GameObject->Mesh = A2StaticMeshComponent;
	GameObject->CosmeticLoadout = Loadout;
	GameObject->Renderer = Renderer;
	GameObject->NumLODs = Renderer->StaticMesh.Get()->GetNumLODs(); // 0x143f1f3e0
	GameObject->Unknown4C = 0;
	GameObject->bVisibleThisFrame = true;
	GameObjectScene.Add(GameObject);
	A2StaticMeshComponent->SetHiddenInGame(true); // 0x1437ee370, EVisibilityPropagation::DirtyOnly
}

// native thunk 0x1452e4470
// impl 0x1453f3780
void UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics)
{
	UWorld* World = A2StaticMeshComponent->GetWorld();
	if (!World)
	{
		return;
	}
	AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
	if (GameState && GameState->GameObjectSceneManagerComponent)
	{
		GameState->GameObjectSceneManagerComponent->RegisterGameObject(A2StaticMeshComponent, bNeedsCosmetics);
	}
}

// native thunk 0x1452e4530
// impl 0x145404810
void UA2GameObjectSceneManagerComponent::UnregisterGameObject(UStaticMeshComponent* A2StaticMeshComponent)
{
	if (A2StaticMeshComponent == nullptr)
	{
		return;
	}
	AActor* Owner = A2StaticMeshComponent->GetOwner();
	for (int32 Index = 0; Index < GameObjectScene.Num(); ++Index)
	{
		UA2SceneGameObject* GameObject = GameObjectScene[Index];
		if (GameObject->Owner == Owner && GameObject->Mesh == A2StaticMeshComponent) // 0x141e26ae0
		{
			GameObjectScene.RemoveAtSwap(Index); // shrink 0x140fb56b0
			return;
		}
	}
}

// native thunk 0x1452e45c0
// impl 0x145404900
void UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent)
{
	if (!IsValid(A2StaticMeshComponent) || !A2StaticMeshComponent->GetWorld())
	{
		return;
	}
	AAxGameState* GameState = Cast<AAxGameState>(A2StaticMeshComponent->GetWorld()->GetGameState());
	if (GameState && GameState->GameObjectSceneManagerComponent)
	{
		// Shipping inlines UnregisterGameObject here (minus its null check); same owner/mesh search and RemoveAtSwap.
		GameState->GameObjectSceneManagerComponent->UnregisterGameObject(A2StaticMeshComponent);
	}
}
