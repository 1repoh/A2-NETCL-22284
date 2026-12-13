// Viewer-only aid (owner: Maya). Not part of the 1:1 reconstruction: cluster F test for the A2 instanced vertex factories.
// Depends on A2InstancedRendering (public API only) and the UE_A2 engine header A2InstancedVertexFactories.h.
// A2ViewerAids.Build.cs needs "A2InstancedRendering" added to PrivateDependencyModuleNames.
//
//   a2.InstancedTestOrigin x y z | off   (fixed spawn origin for the two tests below; default = floor trace in front of the camera)
//   a2.InstancedVFTest <StaticMeshPath> [Count=16] [Spacing=0 (auto)] [Yaw=30] [LightingScale (default: leave component value)]
//      Spawns AActor + UA2InstancedStaticMeshComponent on the floor in front of the first perspective viewport camera
//      (a downward trace picks the floor), Count instances on a grid, every instance rotated by Yaw. A stock
//      UStaticMeshComponent of the same mesh with the same rotation stands one Spacing to the left (-Y) of instance 0 as
//      the reference. Then frames the camera from the side.
//   a2.InstancedSkinTest <SkeletalMeshPath> [Count=4] [Spacing=0 (auto)] [ref|identity] [Yaw=30]
//      Same for UA2InstancedSkinningMeshComponent, with a stock USkeletalMeshComponent (ref pose) as the reference.
//      Bone input (AnimationData, skeleton order, read by the bone worker 0x1451ea820):
//        ref      = component-space bind pose of the mapped mesh bone, Inverse(RefBasesInv[SkeletonToMesh[b]]).
//                   The shader multiplies by GRefBasesInvMatrix, so this should reproduce the ref pose.
//        identity = identity matrices (the instanced mesh should collapse; this checks that RefBasesInv is applied).
//   a2.ViewLevelBounds <PackageSubstring> [Pitch=-15] [Yaw=45] [DistScale=1.2]
//      Frames all registered primitives whose level package name contains the substring (skips >1 km boxes).
//   a2.InstancedVFShaderCheck <MaterialPath>
//      Logs whether the material's cooked shader map has mesh shaders for each A2 instanced VF type (per-VF shader mapping check).

#include "CoreMinimal.h"
#include "HAL/IConsoleManager.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/Engine.h"
#include "Engine/Level.h"
#include "Animation/Skeleton.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "MaterialShared.h"
#include "UObject/UObjectIterator.h"
#include "Editor.h"
#include "LevelEditorViewport.h"
#include "UA2InstancedStaticMeshComponent.h"
#include "UA2InstancedSkinningMeshComponent.h"
#include "A2InstancedVertexFactories.h"
#include "StaticMeshComponentLODInfo.h"
#include "LightMap.h"
#include "ShadowMap.h"
#include "Engine/MapBuildDataRegistry.h"
#include "Engine/Texture2D.h"
#include "PrimitiveSceneProxy.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2InstancedVFTest, Log, All);

static FLevelEditorViewportClient* A2FirstPerspectiveClient()
{
	for (FLevelEditorViewportClient* Client : GEditor->GetLevelViewportClients())
	{
		if (Client && Client->IsPerspective()) { return Client; }
	}
	return nullptr;
}

static void A2SetAllPerspectiveViews(const FVector& Location, const FRotator& Rotation)
{
	for (FLevelEditorViewportClient* Client : GEditor->GetLevelViewportClients())
	{
		if (!Client || !Client->IsPerspective()) { continue; }
		Client->SetViewLocation(Location);
		Client->SetViewRotation(Rotation);
		Client->Invalidate();
	}
	UE_LOG(LogA2InstancedVFTest, Display, TEXT("view at %s rot %s"), *Location.ToString(), *Rotation.ToString());
}

// a2.InstancedTestOrigin x y z: fixed spawn origin for the tests (no floor trace); "a2.InstancedTestOrigin off" restores the trace.
static TOptional<FVector> GA2TestOriginOverride;
static FAutoConsoleCommand GA2InstancedTestOriginCmd(TEXT("a2.InstancedTestOrigin"), TEXT("a2.InstancedTestOrigin x y z | off"),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& A)
	{
		if (A.Num() >= 3) { GA2TestOriginOverride = FVector(FCString::Atof(*A[0]), FCString::Atof(*A[1]), FCString::Atof(*A[2])); }
		else { GA2TestOriginOverride.Reset(); }
	}));

// Point 1000 units in front of the camera, dropped onto the floor below it (if any), or the a2.InstancedTestOrigin override.
static FVector A2FloorOriginInFrontOfCamera(UWorld* World)
{
	if (GA2TestOriginOverride.IsSet()) { return GA2TestOriginOverride.GetValue(); }
	FVector Origin = FVector::ZeroVector;
	if (FLevelEditorViewportClient* Client = A2FirstPerspectiveClient())
	{
		FRotator Flat = Client->GetViewRotation();
		Flat.Pitch = 0.f;
		Origin = Client->GetViewLocation() + Flat.Vector() * 1000.f;
	}
	FHitResult Hit;
	if (World->LineTraceSingleByChannel(Hit, Origin + FVector(0, 0, 200), Origin - FVector(0, 0, 5000), ECC_Visibility))
	{
		Origin = Hit.ImpactPoint;
		UE_LOG(LogA2InstancedVFTest, Display, TEXT("floor hit at %s (%s)"), *Origin.ToString(), Hit.GetActor() ? *Hit.GetActor()->GetName() : TEXT("?"));
	}
	else
	{
		UE_LOG(LogA2InstancedVFTest, Warning, TEXT("no floor below %s; spawning in the air"), *Origin.ToString());
	}
	return Origin;
}

// Side view (from -Y, slightly above) of the grid plus its stock reference.
static void A2FrameGridFromSide(const FVector& Origin, int32 Side, float Spacing, float Height)
{
	// Grid rows along +X, columns along +Y from Origin; the stock reference stands at Origin - Spacing*Y.
	const FVector Extent((Side - 1) * Spacing, Side * Spacing, 0.f);
	const FVector Center = Origin + FVector(Extent.X * 0.5f, ((Side - 1) * Spacing - Spacing) * 0.5f, Height * 0.5f);
	const float Dist = FMath::Max3((float)Extent.X, (float)Extent.Y, Height) * 0.9f + Height;
	const FVector Location = Center + FVector(-0.35f * Dist, -Dist, 0.3f * Dist);
	A2SetAllPerspectiveViews(Location, (Center - Location).Rotation());
}

static AActor* A2SpawnTestActor(UWorld* World, const FVector& Origin, const TCHAR* BaseName)
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = MakeUniqueObjectName(World->GetCurrentLevel(), AActor::StaticClass(), BaseName);
	SpawnParams.ObjectFlags = RF_Transient;
	return World->SpawnActor<AActor>(AActor::StaticClass(), FTransform(Origin), SpawnParams);
}

// Transposed 3x4 (rows = matrix columns), as the scene managers write it.
static void A2WriteInstanceTransform(float* T, const FRotator& Rotation, const FVector& Location)
{
	const FMatrix44f M = FMatrix44f(FRotationTranslationMatrix(Rotation, Location));
	for (int32 Row = 0; Row < 3; ++Row)
	{
		for (int32 Col = 0; Col < 4; ++Col) { T[Row * 4 + Col] = M.M[Col][Row]; }
	}
}

static FVector A2GridLocation(const FVector& Origin, int32 Index, int32 Side, float Spacing)
{
	return Origin + FVector((Index / Side) * Spacing, (Index % Side) * Spacing, 0.f);
}

static void A2InstancedVFTest(const TArray<FString>& Args)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World || Args.Num() < 1) { UE_LOG(LogA2InstancedVFTest, Warning, TEXT("usage: a2.InstancedVFTest <StaticMeshPath> [Count] [Spacing] [Yaw]")); return; }
	UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *Args[0]);
	if (!Mesh) { UE_LOG(LogA2InstancedVFTest, Warning, TEXT("mesh not found: %s"), *Args[0]); return; }
	const int32 Count = Args.Num() > 1 ? FMath::Clamp(FCString::Atoi(*Args[1]), 1, 4096) : 16;
	const float SpacingArg = Args.Num() > 2 ? FCString::Atof(*Args[2]) : 0.f;
	const float Spacing = SpacingArg > 0.f ? SpacingArg : FMath::Max(50.f, (float)Mesh->GetBounds().SphereRadius * 3.f); // 0 = auto (1.5 x diameter)
	const FRotator Rotation(0.f, Args.Num() > 3 ? FCString::Atof(*Args[3]) : 30.f, 0.f);

	const FVector Origin = A2FloorOriginInFrontOfCamera(World);
	AActor* Actor = A2SpawnTestActor(World, Origin, TEXT("A2InstancedVFTest"));
	if (!Actor) { return; }

	// Source component only provides mesh + lighting channels to InitFromStaticMeshComponent (0x1451f00d0).
	UStaticMeshComponent* Source = NewObject<UStaticMeshComponent>(Actor, TEXT("A2InstancedVFTestSource"), RF_Transient);
	Source->SetStaticMesh(Mesh);

	UA2InstancedStaticMeshComponent* Comp = NewObject<UA2InstancedStaticMeshComponent>(Actor, TEXT("A2InstancedVFTestComp"), RF_Transient);
	Actor->SetRootComponent(Comp);
	Comp->InitFromStaticMeshComponent(Source, /*bInUseDynamicData*/ false);
	if (Args.Num() > 4) { Comp->LightingScale = FCString::Atof(*Args[4]); } // +0x584 -> GLightingScale (game code normally sets it; default 0)
	Comp->RegisterComponent();

	// Stock reference: same mesh, same rotation, one Spacing to the left of instance 0.
	const FVector ReferenceLocation = Origin - FVector(0.f, Spacing, 0.f);
	UStaticMeshComponent* Reference = NewObject<UStaticMeshComponent>(Actor, TEXT("A2InstancedVFTestStockReference"), RF_Transient);
	Reference->SetStaticMesh(Mesh);
	Reference->SetupAttachment(Comp);
	Reference->SetWorldLocationAndRotation(ReferenceLocation, Rotation);
	Reference->RegisterComponent();
	Reference->SetWorldLocationAndRotation(ReferenceLocation, Rotation);

	TArray<int32> CountsPerLOD;
	CountsPerLOD.Add(Count);
	Comp->SetInstanceCounts(CountsPerLOD);

	const int32 Side = FMath::CeilToInt(FMath::Sqrt((float)Count));
	for (int32 Index = 0; Index < Count; ++Index)
	{
		FA2InstancedStaticMeshInstance* Instance = Comp->GetInstance(0, Index);
		if (!Instance || !Instance->Transform) { continue; }
		A2WriteInstanceTransform(Instance->Transform, Rotation, A2GridLocation(Origin, Index, Side, Spacing));
	}
	Comp->FlushInstanceData();

	const FBoxSphereBounds MeshBounds = Mesh->GetBounds();
	A2FrameGridFromSide(Origin, Side, Spacing, (float)MeshBounds.SphereRadius * 2.f);
	UE_LOG(LogA2InstancedVFTest, Display, TEXT("A2InstancedVFTest: %s x%d at %s yaw %.0f, stock reference at %s (actor %s)"),
		*Mesh->GetPathName(), Count, *Origin.ToString(), Rotation.Yaw, *ReferenceLocation.ToString(), *Actor->GetName());
}

static void A2InstancedSkinTest(const TArray<FString>& Args)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World || Args.Num() < 1) { UE_LOG(LogA2InstancedVFTest, Warning, TEXT("usage: a2.InstancedSkinTest <SkeletalMeshPath> [Count] [Spacing] [ref|identity] [Yaw]")); return; }
	USkeletalMesh* Mesh = LoadObject<USkeletalMesh>(nullptr, *Args[0]);
	USkeleton* Skeleton = Mesh ? Mesh->GetSkeleton() : nullptr;
	if (!Mesh || !Skeleton) { UE_LOG(LogA2InstancedVFTest, Warning, TEXT("skeletal mesh/skeleton not found: %s"), *Args[0]); return; }
	const int32 Count = Args.Num() > 1 ? FMath::Clamp(FCString::Atoi(*Args[1]), 1, 1024) : 4;
	const float SpacingArg = Args.Num() > 2 ? FCString::Atof(*Args[2]) : 0.f;
	const float Spacing = SpacingArg > 0.f ? SpacingArg : FMath::Max(50.f, (float)Mesh->GetBounds().SphereRadius * 3.f); // 0 = auto (1.5 x diameter)
	const bool bIdentity = Args.Num() > 3 && Args[3] == TEXT("identity");
	const FRotator Rotation(0.f, Args.Num() > 4 ? FCString::Atof(*Args[4]) : 30.f, 0.f);

	// Bone input in skeleton order (the render data sizes everything by the skeleton's bone count).
	const int32 NumSkeletonBones = Skeleton->GetReferenceSkeleton().GetRefBoneInfo().Num();
	const TArray<int32> SkeletonToMesh = Skeleton->FindOrAddMeshLinkupData(Mesh).SkeletonToMeshTable;
	const TArray<FMatrix44f>& RefBasesInv = Mesh->GetRefBasesInvMatrix();
	int32 NumUnmapped = 0;
	for (int32 BoneIndex = 1; BoneIndex < NumSkeletonBones; ++BoneIndex)
	{
		if (!SkeletonToMesh.IsValidIndex(BoneIndex) || !RefBasesInv.IsValidIndex(SkeletonToMesh[BoneIndex])) { ++NumUnmapped; }
	}
	if (NumUnmapped > 0)
	{
		// The bone worker writes Dest[Remap[b]] with no range check (shipping); an unmapped bone would write out of bounds.
		UE_LOG(LogA2InstancedVFTest, Warning, TEXT("A2InstancedSkinTest: %d skeleton bones are not in %s; aborting (bone worker has no range check)"), NumUnmapped, *Mesh->GetPathName());
		return;
	}
	TArray<FMatrix44f> BoneInput;
	BoneInput.SetNumUninitialized(NumSkeletonBones);
	for (int32 BoneIndex = 0; BoneIndex < NumSkeletonBones; ++BoneIndex)
	{
		const int32 MeshBone = BoneIndex == 0 ? 0 : SkeletonToMesh[BoneIndex];
		BoneInput[BoneIndex] = bIdentity ? FMatrix44f::Identity : RefBasesInv[MeshBone].Inverse();
	}

	const FVector Origin = A2FloorOriginInFrontOfCamera(World);
	AActor* Actor = A2SpawnTestActor(World, Origin, TEXT("A2InstancedSkinTest"));
	if (!Actor) { return; }

	UA2InstancedSkinningMeshComponent* Comp = NewObject<UA2InstancedSkinningMeshComponent>(Actor, TEXT("A2InstancedSkinTestComp"), RF_Transient);
	Actor->SetRootComponent(Comp);
	Comp->SetMesh(Mesh);
	Comp->RegisterComponent();

	const FVector ReferenceLocation = Origin - FVector(0.f, Spacing, 0.f);
	USkeletalMeshComponent* Reference = NewObject<USkeletalMeshComponent>(Actor, TEXT("A2InstancedSkinTestStockReference"), RF_Transient);
	Reference->SetSkeletalMeshAsset(Mesh);
	Reference->SetupAttachment(Comp);
	Reference->RegisterComponent();
	Reference->SetWorldLocationAndRotation(ReferenceLocation, Rotation);

	TArray<int32> CountsPerLOD;
	CountsPerLOD.Add(Count);
	Comp->SetInstanceCounts(CountsPerLOD);

	const int32 Side = FMath::CeilToInt(FMath::Sqrt((float)Count));
	for (int32 Index = 0; Index < Count; ++Index)
	{
		FA2InstancedSkinningMeshInstance* Instance = Comp->GetInstance(0, Index);
		if (!Instance || !Instance->Transform) { continue; }
		A2WriteInstanceTransform(Instance->Transform, Rotation, A2GridLocation(Origin, Index, Side, Spacing));
		Instance->AnimationData = reinterpret_cast<uint64>(BoneInput.GetData()); // only read inside FlushInstanceData (bone worker)
	}
	Comp->FlushInstanceData();

	const FBoxSphereBounds MeshBounds = Mesh->GetBounds();
	A2FrameGridFromSide(Origin, Side, Spacing, (float)MeshBounds.SphereRadius * 2.f);
	UE_LOG(LogA2InstancedVFTest, Display, TEXT("A2InstancedSkinTest: %s x%d (%s bones, %d skeleton bones, %d mesh ref bones) at %s yaw %.0f, stock reference at %s (actor %s)"),
		*Mesh->GetPathName(), Count, bIdentity ? TEXT("identity") : TEXT("ref"), NumSkeletonBones, RefBasesInv.Num(), *Origin.ToString(), Rotation.Yaw,
		*ReferenceLocation.ToString(), *Actor->GetName());
}

static void A2ViewLevelBounds(const TArray<FString>& Args)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World || Args.Num() < 1) { UE_LOG(LogA2InstancedVFTest, Warning, TEXT("usage: a2.ViewLevelBounds <PackageSubstring> [Pitch] [Yaw] [DistScale]")); return; }
	const float Pitch = Args.Num() > 1 ? FCString::Atof(*Args[1]) : -15.f;
	const float Yaw = Args.Num() > 2 ? FCString::Atof(*Args[2]) : 45.f;
	const float DistScale = Args.Num() > 3 ? FCString::Atof(*Args[3]) : 1.2f;
	FBox Box(ForceInit);
	int32 NumPrimitives = 0;
	TSet<FString> Packages;
	for (TObjectIterator<UPrimitiveComponent> It; It; ++It)
	{
		UPrimitiveComponent* Primitive = *It;
		if (Primitive->GetWorld() != World || !Primitive->IsRegistered()) { continue; }
		const ULevel* Level = Primitive->GetComponentLevel();
		const FString Package = Level ? Level->GetOutermost()->GetName() : FString();
		if (!Package.Contains(Args[0])) { continue; }
		const FBox PrimitiveBox = Primitive->Bounds.GetBox();
		if (PrimitiveBox.GetSize().GetMax() > 100000.f) { continue; }
		Box += PrimitiveBox;
		++NumPrimitives;
		Packages.Add(Package);
	}
	if (!NumPrimitives)
	{
		TMap<FString, int32> AllPackages;
		for (TObjectIterator<UPrimitiveComponent> It; It; ++It)
		{
			if (It->GetWorld() != World || !It->IsRegistered()) { continue; }
			const ULevel* Level = It->GetComponentLevel();
			AllPackages.FindOrAdd(Level ? Level->GetOutermost()->GetName() : FString(TEXT("<none>")))++;
		}
		UE_LOG(LogA2InstancedVFTest, Warning, TEXT("a2.ViewLevelBounds: no registered primitives in a level package containing %s; %d level packages:"), *Args[0], AllPackages.Num());
		for (const TPair<FString, int32>& KV : AllPackages) { UE_LOG(LogA2InstancedVFTest, Display, TEXT("  level package %s (%d primitives)"), *KV.Key, KV.Value); }
		return;
	}
	const FRotator Rotation(Pitch, Yaw, 0.f);
	const float Radius = Box.GetExtent().Size();
	A2SetAllPerspectiveViews(Box.GetCenter() - Rotation.Vector() * Radius * DistScale, Rotation);
	UE_LOG(LogA2InstancedVFTest, Display, TEXT("a2.ViewLevelBounds %s: %d primitives in %s, box %s"), *Args[0], NumPrimitives,
		*FString::Join(Packages.Array(), TEXT(",")), *Box.ToString());
}

static void A2InstancedVFShaderCheck(const TArray<FString>& Args)
{
	if (Args.Num() < 1) { return; }
	UMaterialInterface* Material = LoadObject<UMaterialInterface>(nullptr, *Args[0]);
	if (!Material) { UE_LOG(LogA2InstancedVFTest, Warning, TEXT("material not found: %s"), *Args[0]); return; }
	const FMaterialResource* Resource = Material->GetMaterialResource(GMaxRHIFeatureLevel);
	const FMaterialShaderMap* ShaderMap = Resource ? Resource->GetGameThreadShaderMap() : nullptr;
	const FVertexFactoryType* Types[] = {
		&FA2BaseInstancedStaticMeshVertexFactory::StaticType,
		&TA2InstancedSkinningVertexFactoryZero::StaticType,
		&TA2InstancedSkinningVertexFactoryDefault::StaticType };
	for (const FVertexFactoryType* Type : Types)
	{
		const FMeshMaterialShaderMap* MeshMap = ShaderMap ? ShaderMap->GetMeshShaderMap(Type->GetHashedName()) : nullptr;
		UE_LOG(LogA2InstancedVFTest, Display, TEXT("A2InstancedVFShaderCheck %s: %s -> %d shaders"), *Material->GetPathName(), Type->GetName(),
			MeshMap ? MeshMap->GetNumShaders() : -1);
	}
}

static FAutoConsoleCommand GA2InstancedVFTestCmd(TEXT("a2.InstancedVFTest"), TEXT("a2.InstancedVFTest <StaticMeshPath> [Count] [Spacing] [Yaw] [LightingScale]"),
	FConsoleCommandWithArgsDelegate::CreateStatic(&A2InstancedVFTest));
static FAutoConsoleCommand GA2InstancedSkinTestCmd(TEXT("a2.InstancedSkinTest"), TEXT("a2.InstancedSkinTest <SkeletalMeshPath> [Count] [Spacing] [ref|identity] [Yaw]"),
	FConsoleCommandWithArgsDelegate::CreateStatic(&A2InstancedSkinTest));
static FAutoConsoleCommand GA2ViewLevelBoundsCmd(TEXT("a2.ViewLevelBounds"), TEXT("a2.ViewLevelBounds <PackageSubstring> [Pitch] [Yaw] [DistScale]"),
	FConsoleCommandWithArgsDelegate::CreateStatic(&A2ViewLevelBounds));
static FAutoConsoleCommand GA2InstancedVFShaderCheckCmd(TEXT("a2.InstancedVFShaderCheck"), TEXT("a2.InstancedVFShaderCheck <MaterialPath>"),
	FConsoleCommandWithArgsDelegate::CreateStatic(&A2InstancedVFShaderCheck));

// a2.LightmapCensus [PackageSubstring]: per level, how many UStaticMeshComponents have baked lighting data from BuiltData.
//   cands   = component wants static lighting (Mobility Static, HasValidSettingsForStaticLighting)
//   lodbd   = LOD0 has FMeshMapBuildData (GetMeshMapBuildData resolves the MapBuildDataId)
//   lm2d    = that build data carries an FLightMap2D; tex = its HQ/LQ texture(s) resolved; smap = shadow map present
//   proxyst = render proxy reports HasStaticLighting()
static void A2LightmapCensus(const TArray<FString>& Args)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	const FString Filter = Args.Num() > 0 ? Args[0] : FString();
	struct FRow { int32 Total = 0, Cands = 0, LodBD = 0, LM2D = 0, Tex = 0, LQTex = 0, SMap = 0, ProxySt = 0; };
	TMap<FString, FRow> Rows;
	TSet<const UTexture2D*> Textures;
	for (ULevel* Level : World->GetLevels())
	{
		if (!Level) { continue; }
		const FString Pkg = Level->GetOutermost()->GetName();
		UE_LOG(LogA2InstancedVFTest, Display, TEXT("lmcensus level %s MapBuildData=%s scenario=%d visible=%d"), *Pkg,
			Level->MapBuildData ? *Level->MapBuildData->GetPathName() : TEXT("null"), (int32)Level->bIsLightingScenario, (int32)Level->bIsVisible);
	}
	for (TObjectIterator<UStaticMeshComponent> It; It; ++It)
	{
		UStaticMeshComponent* C = *It;
		if (!C->IsRegistered() || C->GetWorld() != World || C->HasAnyFlags(RF_ClassDefaultObject)) { continue; }
		ULevel* Level = C->GetComponentLevel();
		const FString Pkg = Level ? Level->GetOutermost()->GetName() : TEXT("?");
		if (!Filter.IsEmpty() && !Pkg.Contains(Filter)) { continue; }
		FRow& R = Rows.FindOrAdd(Pkg);
		R.Total++;
		if (!C->HasValidSettingsForStaticLighting(false)) { continue; }
		R.Cands++;
		if (C->SceneProxy && C->SceneProxy->HasStaticLighting()) { R.ProxySt++; }
		if (C->LODData.Num() == 0) { continue; }
		const FMeshMapBuildData* BD = C->GetMeshMapBuildData(C->LODData[0]);
		if (!BD) { continue; }
		R.LodBD++;
		if (BD->ShadowMap.IsValid()) { R.SMap++; }
		const FLightMap2D* LM = BD->LightMap.IsValid() ? BD->LightMap->GetLightMap2D() : nullptr;
		if (!LM) { continue; }
		R.LM2D++;
		if (LM->IsValid(0)) { R.Tex++; Textures.Add(LM->GetTexture(0)); }
		if (LM->IsValid(1)) { R.LQTex++; Textures.Add(LM->GetTexture(1)); }
	}
	FRow Sum;
	for (const TPair<FString, FRow>& P : Rows)
	{
		const FRow& R = P.Value;
		Sum.Total += R.Total; Sum.Cands += R.Cands; Sum.LodBD += R.LodBD; Sum.LM2D += R.LM2D; Sum.Tex += R.Tex; Sum.LQTex += R.LQTex; Sum.SMap += R.SMap; Sum.ProxySt += R.ProxySt;
		UE_LOG(LogA2InstancedVFTest, Display, TEXT("lmcensus %5d smc %5d cands %5d lodbd %5d lm2d %5d hqtex %5d lqtex %5d smap %5d proxyst  %s"),
			R.Total, R.Cands, R.LodBD, R.LM2D, R.Tex, R.LQTex, R.SMap, R.ProxySt, *P.Key);
	}
	UE_LOG(LogA2InstancedVFTest, Display, TEXT("lmcensus TOTAL %d smc %d cands %d lodbd %d lm2d %d hqtex %d lqtex %d smap %d proxyst, %d distinct lightmap textures"),
		Sum.Total, Sum.Cands, Sum.LodBD, Sum.LM2D, Sum.Tex, Sum.LQTex, Sum.SMap, Sum.ProxySt, Textures.Num());
	int32 Shown = 0;
	for (const UTexture2D* T : Textures)
	{
		if (T && Shown++ < 5) { UE_LOG(LogA2InstancedVFTest, Display, TEXT("lmcensus tex %s %dx%d resident mips %d"), *T->GetPathName(), T->GetSizeX(), T->GetSizeY(), T->GetNumResidentMips()); }
	}
}

// a2.ShowFlag <Name> <0|1>: sets an engine show flag on every perspective level viewport (e.g. GlobalIllumination for a lightmap A/B).
static void A2ShowFlag(const TArray<FString>& Args)
{
	if (Args.Num() < 2) { return; }
	const int32 Index = FEngineShowFlags::FindIndexByName(*Args[0]);
	if (Index == INDEX_NONE) { UE_LOG(LogA2InstancedVFTest, Warning, TEXT("a2.ShowFlag: unknown flag %s"), *Args[0]); return; }
	const bool bOn = FCString::Atoi(*Args[1]) != 0;
	for (FLevelEditorViewportClient* Client : GEditor->GetLevelViewportClients())
	{
		if (!Client || !Client->IsPerspective()) { continue; }
		Client->EngineShowFlags.SetSingleFlag(Index, bOn);
		Client->Invalidate();
	}
	UE_LOG(LogA2InstancedVFTest, Display, TEXT("a2.ShowFlag %s = %d"), *Args[0], (int32)bOn);
}

static FAutoConsoleCommand GA2LightmapCensusCmd(TEXT("a2.LightmapCensus"), TEXT("a2.LightmapCensus [PackageSubstring]"),
	FConsoleCommandWithArgsDelegate::CreateStatic(&A2LightmapCensus));
static FAutoConsoleCommand GA2ShowFlagCmd(TEXT("a2.ShowFlag"), TEXT("a2.ShowFlag <Name> <0|1>"),
	FConsoleCommandWithArgsDelegate::CreateStatic(&A2ShowFlag));
