// NOTE: mc helper #13 (12-05): original file A2\Source\A2\Private\VR\A2VisualEffectsSubsystem.cpp (log records 0x1485727a8..0x148574170).
// NOTE: Done: ctor 0x145307d00, ShouldCreateSubsystem 0x1454c9f10, Deinitialize 0x1454a6b80, OnWorldBeginPlay 0x1454ba930,
// NOTE:   Tick 0x1454cda70, IsTickable 0x145309910, GetStatId 0x140fb5b60, AddMeshEffect 0x14549d2b0, AddTrailingComponent 0x14549de60,
// NOTE:   GetComponentIsTrailing 0x1454aca50, RemoveTrailingComponent 0x1454c05c0, AddSpeedLiningComponent 0x14549da10,
// NOTE:   RemoveSpeedLiningComponent 0x1454c0110, GetPawnIsSpeedLining 0x1454b07e0, CreateInstancedStaticMeshComponentIfNotExisting
// NOTE:   0x1454af420, DestroyUnusedInstancedStaticMeshComponents 0x1454a6e50, TickMeshEffects 0x1454ce3e0, TickSpeedLines 0x1454cf1e0,
// NOTE:   FA2VisualEffectsMeshKey GetMaterials 0x145309820 / operator== 0x14549a690 / GetTypeHash (A2Types.h), layout asserts.
// NOTE: TickTrails 0x1454cffc0 and the TickSlideBraking spawn block (hand contact normals +0x580 / +0x598) are reconstructed.
// NOTE: Dtor slot 0 (0x145308df0 -> 0x1453082a0) is compiler-generated member destruction (TMaps + FCriticalSection); no user dtor.
// NOTE: Initialize (slot 88) is NOT overridden: slot 88 = 0x1414129a0 = UTickableWorldSubsystem::Initialize (parent's pointer).
#include "UA2VisualEffectsSubsystem.h"
#include "AVRPawn.h"
#include "APlayerRenderer.h"
#include "UA2GravityComponent.h"
#include "Algo/Sort.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "Math/RotationMatrix.h"
#include "Misc/ScopeLock.h"
#include "Scalability.h"

// Category global byte_149C5D078 (initializer near 0x140f0b0a6). ADiscEntity.cpp defines the same name file-locally.
DEFINE_LOG_CATEGORY_STATIC(LogA2VisualEffects, Log, All);

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, Base) == 0x40, "UA2VisualEffectsSubsystem::Base");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, CriticalSection) == 0x48, "UA2VisualEffectsSubsystem::CriticalSection");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, bDestroyUnusedInstancedStaticMeshComponents) == 0x70, "bDestroyUnusedInstancedStaticMeshComponents");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, InstancedStaticMeshComponents) == 0x78, "InstancedStaticMeshComponents");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, bLogIsm) == 0xC8, "bLogIsm");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, LocalVRPawn) == 0xD0, "LocalVRPawn");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, bShouldCreateSubsystem) == 0xD8, "bShouldCreateSubsystem");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, EffectsQualityLevelRequiredForMeshEffects) == 0xDC, "EffectsQualityLevelRequiredForMeshEffects");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, MaximumNumberOfMeshEffectsPerType) == 0xE0, "MaximumNumberOfMeshEffectsPerType");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, MaximumRenderDistanceSquaredForMeshEffects) == 0xE4, "MaximumRenderDistanceSquaredForMeshEffects");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, MeshEffects) == 0xE8, "MeshEffects");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, bLogMeshEffects) == 0x138, "bLogMeshEffects");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, EffectsQualityLevelRequiredForSlideBraking) == 0x13C, "EffectsQualityLevelRequiredForSlideBraking");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, bLogSlideBraking) == 0x140, "bLogSlideBraking");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, SlideBrakingHands) == 0x148, "SlideBrakingHands");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, EffectsQualityLevelRequiredForSpeedLines) == 0x198, "EffectsQualityLevelRequiredForSpeedLines");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, bLogSpeedLines) == 0x19C, "bLogSpeedLines");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, SpeedLines) == 0x1A0, "SpeedLines");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, EffectsQualityLevelRequiredForTrails) == 0x1F0, "EffectsQualityLevelRequiredForTrails");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, bLogTrails) == 0x1F4, "bLogTrails");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, MaximumNumberOfTrails) == 0x1F8, "MaximumNumberOfTrails");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, MaximumRenderDistanceSquaredForTrails) == 0x1FC, "MaximumRenderDistanceSquaredForTrails");
static_assert(STRUCT_OFFSET(UA2VisualEffectsSubsystem, Trails) == 0x200, "Trails");
static_assert(sizeof(UA2VisualEffectsSubsystem) == 0x250, "UA2VisualEffectsSubsystem size 0x250");

static_assert(sizeof(FA2VisualEffectsMeshKey) == 0x20, "FA2VisualEffectsMeshKey size");
static_assert(sizeof(FA2VisualEffectsMeshPropertiesArray) == 0x10, "FA2VisualEffectsMeshPropertiesArray size");
static_assert(sizeof(FA2VisualEffectsTimedInstance) == 0x08, "FA2VisualEffectsTimedInstance size");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailSample, InstanceId) == 0x18, "FA2VisualEffectsTrailSample::InstanceId");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailSample, Location) == 0x20, "FA2VisualEffectsTrailSample::Location");
static_assert(sizeof(FA2VisualEffectsTrailSample) == 0x38, "FA2VisualEffectsTrailSample size");

static_assert(STRUCT_OFFSET(FA2VisualEffectsSlideBrakeProperties, Cooldown) == 0x04, "SlideBrake::Cooldown");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSlideBrakeProperties, bUseSecondRendererVector) == 0x0C, "SlideBrake +0x0C");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSlideBrakeProperties, InstancedStaticMeshComponent) == 0x10, "SlideBrake::ISM");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSlideBrakeProperties, Instances) == 0x18, "SlideBrake::Instances");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSlideBrakeProperties, LifeSpan) == 0x28, "SlideBrake::LifeSpan");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSlideBrakeProperties, NextSpawnTime) == 0x2C, "SlideBrake::NextSpawnTime");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSlideBrakeProperties, VRPawn) == 0x30, "SlideBrake::VRPawn");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSlideBrakeProperties, StaticMeshKey) == 0x38, "SlideBrake::StaticMeshKey");
static_assert(sizeof(FA2VisualEffectsSlideBrakeProperties) == 0x58, "FA2VisualEffectsSlideBrakeProperties size");

static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, AccumulatedVelocityLossInterpolationSpeed) == 0x04, "SpeedLines +0x04");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, FastLinesSpawnPeriod) == 0x10, "SpeedLines +0x10");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, Lines) == 0x18, "SpeedLines::Lines");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, InstancedStaticMeshComponent) == 0x28, "SpeedLines::ISM");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, LastVelocity) == 0x30, "SpeedLines::LastVelocity");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, LifeSpanRange) == 0x48, "SpeedLines::LifeSpanRange");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, LinesSpawnPeriod) == 0x58, "SpeedLines::LinesSpawnPeriod");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, ScaleRange) == 0x60, "SpeedLines::ScaleRange");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, Scale) == 0x70, "SpeedLines::Scale");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, StaticMeshKey) == 0x80, "SpeedLines::StaticMeshKey");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, TargetDistance) == 0xA0, "SpeedLines::TargetDistance");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, SpawnTimer) == 0xA4, "SpeedLines::SpawnTimer");
static_assert(STRUCT_OFFSET(FA2VisualEffectsSpeedLinesProperties, VelocityForLines) == 0xA8, "SpeedLines::VelocityForLines");
static_assert(sizeof(FA2VisualEffectsSpeedLinesProperties) == 0xB0, "FA2VisualEffectsSpeedLinesProperties size");

static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, InstancedStaticMeshComponent) == 0x10, "Trail::ISM");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, LastLocation) == 0x18, "Trail::LastLocation");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, LocationSamplePeriod) == 0x30, "Trail::LocationSamplePeriod");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, NumberOfInstancesRange) == 0x38, "Trail::NumberOfInstancesRange");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, Radius) == 0x48, "Trail::Radius");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, InitialComponentScale) == 0x4C, "Trail::InitialComponentScale");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, StaticMeshKey) == 0x50, "Trail::StaticMeshKey");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, SampleTimer) == 0x70, "Trail::SampleTimer");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, bUseGetComponentVelocity) == 0x74, "Trail::bUseGetComponentVelocity");
static_assert(STRUCT_OFFSET(FA2VisualEffectsTrailProperties, VelocityRange) == 0x78, "Trail::VelocityRange");
static_assert(sizeof(FA2VisualEffectsTrailProperties) == 0x88, "FA2VisualEffectsTrailProperties size");
#endif

// ----------------------------------------------------------------------------------------------------------------
// FA2VisualEffectsMeshKey helpers (declared in A2Types.h)

// 0x145309820
TArray<UMaterialInterface*> FA2VisualEffectsMeshKey::GetMaterials() const
{
	TArray<UMaterialInterface*> Materials;
	Materials.Init(nullptr, StaticMesh->GetStaticMaterials().Num());
	for (int32 Index = 0; Index < Materials.Num(); ++Index)
	{
		if (Index < MaterialOverrides.Num() && MaterialOverrides[Index] != nullptr)
		{
			Materials[Index] = MaterialOverrides[Index];
		}
		else
		{
			Materials[Index] = StaticMesh->GetStaticMaterials()[Index].MaterialInterface;
		}
	}
	return Materials;
}

// 0x14549a690
bool FA2VisualEffectsMeshKey::operator==(const FA2VisualEffectsMeshKey& Other) const
{
	if (!IsValid(StaticMesh) || !IsValid(Other.StaticMesh))
	{
		return false;
	}
	if (StaticMesh != Other.StaticMesh
		|| NumberCustomDataFloats != Other.NumberCustomDataFloats
		|| StaticMesh->GetStaticMaterials().Num() != Other.StaticMesh->GetStaticMaterials().Num())
	{
		return false;
	}
	const TArray<UMaterialInterface*> Materials = GetMaterials();
	const TArray<UMaterialInterface*> OtherMaterials = Other.GetMaterials();
	for (int32 Index = 0; Index < Materials.Num(); ++Index)
	{
		if (Materials[Index] != OtherMaterials[Index])
		{
			return false;
		}
	}
	return true;
}

// Inlined at 0x1454af420 / 0x1454a6e50: pointer hash of the mesh, then HashCombineFast (0x9E3779B9) with the custom-float count
// and each resolved material, only when the mesh is valid.
uint32 GetTypeHash(const FA2VisualEffectsMeshKey& Key)
{
	uint32 Hash = GetTypeHash(Key.StaticMesh);
	if (IsValid(Key.StaticMesh))
	{
		Hash = HashCombineFast(Hash, GetTypeHash(Key.NumberCustomDataFloats));
		for (UMaterialInterface* Material : Key.GetMaterials())
		{
			Hash = HashCombineFast(Hash, GetTypeHash(Material));
		}
	}
	return Hash;
}

// 0x1454d0ef0
static FString MeshKeyToString(const FA2VisualEffectsMeshKey& Key)
{
	return FString::Printf(TEXT("StaticMesh %s, NumCustomFloats %d, MaterialOverrides %d"), *GetNameSafe(Key.StaticMesh), Key.NumberCustomDataFloats, Key.MaterialOverrides.Num());
}

// 0x1454d0f90
static FString MeshPropertiesToString(const FA2VisualEffectsMeshProperties& Properties)
{
	return FString::Printf(TEXT("%s: initial scale %f, lifespan %f"), *MeshKeyToString(Properties.StaticMeshKey), Properties.InitialScale, Properties.LifeSpan);
}

// Inlined in 0x14549da10.
static FString SpeedLinesPropertiesToString(const FA2VisualEffectsSpeedLinesProperties& Properties)
{
	return FString::Printf(TEXT("%s"), *MeshKeyToString(Properties.StaticMeshKey));
}

// ----------------------------------------------------------------------------------------------------------------

// 0x145307d00 (inlined into InternalConstructor; parent default ctor 0x143f6ee90). Member stores are the defaults below.
UA2VisualEffectsSubsystem::UA2VisualEffectsSubsystem()
{
	bShouldCreateSubsystem = true;
	EffectsQualityLevelRequiredForMeshEffects = 1;
	MaximumNumberOfMeshEffectsPerType = 10;
	MaximumRenderDistanceSquaredForMeshEffects = 1000000.f; // 0x49742400
	EffectsQualityLevelRequiredForSlideBraking = 1;
	EffectsQualityLevelRequiredForSpeedLines = 1;
	EffectsQualityLevelRequiredForTrails = 1;
	MaximumNumberOfTrails = 10;
	MaximumRenderDistanceSquaredForTrails = 1000000.f;
}

// 0x1454c9f10 (slot 87)
bool UA2VisualEffectsSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	if (!bShouldCreateSubsystem)
	{
		return false;
	}
	if (Outer != nullptr && Outer->GetWorld() != nullptr)
	{
		Outer->GetWorld(); // shipping calls GetWorld (slot 49) a second time and discards the result
		return true;
	}
	return Super::ShouldCreateSubsystem(Outer); // 0x143f89350
}

// 0x1454a6b80 (slot 89)
void UA2VisualEffectsSubsystem::Deinitialize()
{
	if (IsValid(Base))
	{
		Base->Destroy(); // 0x1434fb6e0 (false, true)
	}
	Super::Deinitialize(); // 0x143f7bc00
}

// 0x1454ba930 (slot 91). The log text says "Initialize" (source lines 146/151).
void UA2VisualEffectsSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	if (GetWorld() == nullptr || IsValid(Base))
	{
		return;
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.ObjectFlags |= RF_Transient;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParameters.Name = FName(TEXT("VisualEffectsSubsystemBase"));
	SpawnParameters.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	Base = GetWorld()->SpawnActor(AActor::StaticClass(), &FTransform::Identity, SpawnParameters); // 0x143abb120
	if (IsValid(Base))
	{
		Base->SetActorTickEnabled(false); // slot 144
		USceneComponent* Root = NewObject<USceneComponent>(Base, USceneComponent::StaticClass(), FName(TEXT("VisualEffectsBase")), RF_Transient);
		if (Root != nullptr)
		{
			Root->RegisterComponent(); // 0x143723c40
			Base->SetRootComponent(Root); // 0x14351e670
		}
		else
		{
			UE_LOG(LogA2VisualEffects, Error, TEXT("UA2VisualEffectsSubsystem::Initialize: Failed to create root component for base actor."));
		}
		return;
	}
	UE_LOG(LogA2VisualEffects, Error, TEXT("UA2VisualEffectsSubsystem::Initialize: Failed to spawn base actor."));
}

// 0x1454cda70 (FTickableGameObject slot 0, `this` adjusted by -0x30). TickSlideBraking gets no DeltaTime (xmm1 not reloaded).
void UA2VisualEffectsSubsystem::Tick(float DeltaTime)
{
	if (MeshEffects.Num() > 0)
	{
		TickMeshEffects(DeltaTime);
	}
	if (SlideBrakingHands.Num() > 0)
	{
		TickSlideBraking();
	}
	if (SpeedLines.Num() > 0)
	{
		TickSpeedLines(DeltaTime);
	}
	if (Trails.Num() > 0)
	{
		TickTrails(DeltaTime);
	}
}

// 0x145309910 (FTickableGameObject slot 2)
bool UA2VisualEffectsSubsystem::IsTickable() const
{
	return Trails.Num() > 0 || SlideBrakingHands.Num() > 0 || SpeedLines.Num() > 0 || MeshEffects.Num() > 0;
}

// 0x140fb5b60 (FTickableGameObject slot 4): the shared `return TStatId()` body (stats are compiled out in shipping).
TStatId UA2VisualEffectsSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UA2VisualEffectsSubsystem, STATGROUP_Tickables);
}

// thunk 0x145309d60, impl 0x14549d2b0 (source lines 224-295)
void UA2VisualEffectsSubsystem::AddMeshEffect(const FA2VisualEffectsMeshProperties& VisualEffectsMeshProperties)
{
	if (Scalability::GetQualityLevels().EffectsQuality < EffectsQualityLevelRequiredForMeshEffects) // 0x143df4ed0
	{
		return;
	}
	if (!IsValid(Base))
	{
		UE_LOG(LogA2VisualEffects, Error, TEXT("UA2VisualEffectsSubsystem::SpawnMeshEffect: Unable to add mesh effect %s, no base actor."), *MeshPropertiesToString(VisualEffectsMeshProperties));
		return;
	}
	if (!IsValid(VisualEffectsMeshProperties.StaticMeshKey.StaticMesh))
	{
		UE_LOG(LogA2VisualEffects, Error, TEXT("UA2VisualEffectsSubsystem::SpawnMesh: Unable to add mesh effect %s, invalid static mesh or scene component."), *MeshPropertiesToString(VisualEffectsMeshProperties));
		return;
	}

	FScopeLock Lock(&CriticalSection);
	UInstancedStaticMeshComponent* InstancedStaticMeshComponent = CreateInstancedStaticMeshComponentIfNotExisting(VisualEffectsMeshProperties.StaticMeshKey);
	if (InstancedStaticMeshComponent == nullptr)
	{
		return;
	}

	FA2VisualEffectsMeshPropertiesArray* MeshPropertiesArray = MeshEffects.Find(InstancedStaticMeshComponent);
	int32 Index;
	if (MeshPropertiesArray == nullptr)
	{
		FA2VisualEffectsMeshPropertiesArray NewMeshPropertiesArray;
		NewMeshPropertiesArray.MeshProperties.Add(VisualEffectsMeshProperties);
		MeshEffects.Add(InstancedStaticMeshComponent, NewMeshPropertiesArray); // 0x145491fe0
		MeshPropertiesArray = MeshEffects.Find(InstancedStaticMeshComponent);
		UE_CLOG(bLogMeshEffects, LogA2VisualEffects, Display, TEXT("Spawning a mesh effect %s with a new array."), *MeshPropertiesToString(VisualEffectsMeshProperties));
		Index = 0;
	}
	else
	{
		Index = MeshPropertiesArray->MeshProperties.Add(VisualEffectsMeshProperties);
		UE_CLOG(bLogMeshEffects, LogA2VisualEffects, Display, TEXT("Spawning a mesh effect %s with an existing array at index %d"), *MeshPropertiesToString(VisualEffectsMeshProperties), Index);
	}

	// FA2VisualEffectsMeshProperties::Unknown08 (+0x08) holds the FPrimitiveInstanceId (Construct default -1 = invalid).
	MeshPropertiesArray->MeshProperties[Index].Unknown08 = InstancedStaticMeshComponent->AddInstanceById(VisualEffectsMeshProperties.Transform, true).Id; // 0x1439b1d50
	UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Added mesh effect instance to %s; there are %d instances now."), *InstancedStaticMeshComponent->GetName(), InstancedStaticMeshComponent->GetNumInstances());

	TArray<float> CustomData = { (float)GetWorld()->TimeSeconds, VisualEffectsMeshProperties.LifeSpan };
	InstancedStaticMeshComponent->SetCustomDataById(FPrimitiveInstanceId{ MeshPropertiesArray->MeshProperties[Index].Unknown08 }, CustomData); // 0x1439d10a0

	if (MeshPropertiesArray->MeshProperties.Num() > MaximumNumberOfMeshEffectsPerType && IsValid(LocalVRPawn))
	{
		// Algo::IntroSort 0x145493c60: nearest first (squared distance of Transform translation +0x50 to the local pawn).
		const FVector Location = LocalVRPawn->GetActorLocation();
		MeshPropertiesArray->MeshProperties.Sort([Location](const FA2VisualEffectsMeshProperties& A, const FA2VisualEffectsMeshProperties& B)
		{
			return FVector::DistSquared(Location, A.Transform.GetLocation()) < FVector::DistSquared(Location, B.Transform.GetLocation());
		});

		const FA2VisualEffectsMeshProperties& Farthest = MeshPropertiesArray->MeshProperties.Last();
		if (FPrimitiveInstanceId{ Farthest.Unknown08 }.IsValid())
		{
			InstancedStaticMeshComponent->RemoveInstanceById(FPrimitiveInstanceId{ Farthest.Unknown08 }); // 0x1454c00e0
			UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed mesh effect instance from %s due to maximum; there are %d instances now."), *InstancedStaticMeshComponent->GetName(), InstancedStaticMeshComponent->GetNumInstances());
		}
		UE_CLOG(bLogMeshEffects, LogA2VisualEffects, Display, TEXT("Removing mesh effect %s due to maximum."), *MeshPropertiesToString(Farthest));
		MeshPropertiesArray->MeshProperties.RemoveAt(MeshPropertiesArray->MeshProperties.Num() - 1); // 0x1454bfb40
	}
}

// thunk 0x145309ea0, impl 0x14549de60 (source lines 762-788)
void UA2VisualEffectsSubsystem::AddTrailingComponent(USceneComponent* Component, const FA2VisualEffectsTrailProperties& VisualEffectsTrailProperties)
{
	if (Scalability::GetQualityLevels().EffectsQuality < EffectsQualityLevelRequiredForTrails)
	{
		return;
	}
	if (!IsValid(Base))
	{
		UE_LOG(LogA2VisualEffects, Error, TEXT("UA2VisualEffectsSubsystem::AddTrailingComponent: Unable to add trailing component %s, no base actor."), *GetNameSafe(Component));
		return;
	}
	if (!IsValid(Component) || !IsValid(VisualEffectsTrailProperties.StaticMeshKey.StaticMesh))
	{
		UE_LOG(LogA2VisualEffects, Error, TEXT("UA2VisualEffectsSubsystem::AddTrailingComponent: Unable to add trailing component %s, invalid static mesh or scene component."), *GetNameSafe(Component));
		return;
	}

	FScopeLock Lock(&CriticalSection);
	if (!GetComponentIsTrailing(Component))
	{
		UInstancedStaticMeshComponent* InstancedStaticMeshComponent = CreateInstancedStaticMeshComponentIfNotExisting(VisualEffectsTrailProperties.StaticMeshKey);
		if (InstancedStaticMeshComponent != nullptr)
		{
			Trails.Add(Component, VisualEffectsTrailProperties); // 0x1454922c0
			Trails[Component].InitialComponentScale = (float)Component->GetComponentScale().X; // ComponentToWorld scale X (+0x210)
			Trails[Component].InstancedStaticMeshComponent = InstancedStaticMeshComponent;
			UE_CLOG(bLogTrails, LogA2VisualEffects, Display, TEXT("Added a new trailing component %s, owner %s."), *GetNameSafe(Component), *GetNameSafe(Component->GetOwner()));
		}
	}
}

// thunk 0x14530a0a0, impl 0x1454aca50
bool UA2VisualEffectsSubsystem::GetComponentIsTrailing(USceneComponent* Component)
{
	FScopeLock Lock(&CriticalSection);
	return Trails.Contains(Component);
}

// thunk 0x14530a8b0, impl 0x1454c05c0 (source lines 820-825)
void UA2VisualEffectsSubsystem::RemoveTrailingComponent(USceneComponent* Component)
{
	FScopeLock Lock(&CriticalSection);
	if (GetComponentIsTrailing(Component))
	{
		for (const FA2VisualEffectsTrailSample& Sample : Trails[Component].Samples)
		{
			if (Sample.InstanceId.IsValid())
			{
				Trails[Component].InstancedStaticMeshComponent->RemoveInstanceById(Sample.InstanceId);
			}
		}
		UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removing instances for %s from %s."), *GetNameSafe(Component), *GetNameSafe(Trails[Component].InstancedStaticMeshComponent));
		Trails.Remove(Component); // 0x1454bf9c0
		UE_CLOG(bLogTrails, LogA2VisualEffects, Display, TEXT("Removing trailing component %s, owner %s."), *Component->GetName(), *GetNameSafe(Component->GetOwner()));
		if (bDestroyUnusedInstancedStaticMeshComponents)
		{
			DestroyUnusedInstancedStaticMeshComponents();
		}
	}
}

// 0x14549da10 (source lines 546-569). Caller AVRPawn::BeginPlay 0x1454dee17.
void UA2VisualEffectsSubsystem::AddSpeedLiningComponent(AVRPawn* Pawn, const FA2VisualEffectsSpeedLinesProperties& SpeedLinesProperties)
{
	if (Scalability::GetQualityLevels().EffectsQuality < EffectsQualityLevelRequiredForSpeedLines)
	{
		return;
	}
	if (!IsValid(Base))
	{
		UE_LOG(LogA2VisualEffects, Error, TEXT("UA2VisualEffectsSubsystem::AddSpeedLiningComponent: Unable to add speed lining pawn %s, no base actor."), *GetNameSafe(Pawn));
		return;
	}
	if (!IsValid(Pawn) || !IsValid(SpeedLinesProperties.StaticMeshKey.StaticMesh))
	{
		UE_LOG(LogA2VisualEffects, Error, TEXT("UA2VisualEffectsSubsystem::AddSpeedLiningComponent: Unable to add speed lining pawn %s, invalid static mesh or pawn."), *GetNameSafe(Pawn));
		return;
	}

	FScopeLock Lock(&CriticalSection);
	if (!GetPawnIsSpeedLining(Pawn))
	{
		UInstancedStaticMeshComponent* InstancedStaticMeshComponent = CreateInstancedStaticMeshComponentIfNotExisting(SpeedLinesProperties.StaticMeshKey);
		if (InstancedStaticMeshComponent != nullptr)
		{
			SpeedLines.Add(Pawn, SpeedLinesProperties); // 0x145491d40
			UE_CLOG(bLogSpeedLines, LogA2VisualEffects, Display, TEXT("Added speed lining pawn %s with %s."), *GetNameSafe(Pawn), *SpeedLinesPropertiesToString(SpeedLinesProperties));
			SpeedLines[Pawn].InstancedStaticMeshComponent = InstancedStaticMeshComponent;
		}
	}
}

// 0x1454c0110 (source lines 602-606). Caller AVRPawn::EndPlay 0x1454e8006.
void UA2VisualEffectsSubsystem::RemoveSpeedLiningComponent(AVRPawn* Pawn)
{
	FScopeLock Lock(&CriticalSection);
	if (GetPawnIsSpeedLining(Pawn))
	{
		for (const FA2VisualEffectsTimedInstance& Line : SpeedLines[Pawn].Lines)
		{
			if (Line.InstanceId.IsValid())
			{
				SpeedLines[Pawn].InstancedStaticMeshComponent->RemoveInstanceById(Line.InstanceId);
			}
		}
		UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed speed line instances from %s."), *GetNameSafe(SpeedLines[Pawn].InstancedStaticMeshComponent));
		SpeedLines.Remove(Pawn); // 0x1454bf900
		UE_CLOG(bLogSpeedLines, LogA2VisualEffects, Display, TEXT("Removed speed lining pawn %s."), *GetNameSafe(Pawn));
		if (bDestroyUnusedInstancedStaticMeshComponents)
		{
			DestroyUnusedInstancedStaticMeshComponents();
		}
	}
}

// 0x1454b07e0
bool UA2VisualEffectsSubsystem::GetPawnIsSpeedLining(AVRPawn* Pawn)
{
	FScopeLock Lock(&CriticalSection);
	return SpeedLines.Contains(Pawn);
}

// 0x1454af420 (source lines 82-113)
UInstancedStaticMeshComponent* UA2VisualEffectsSubsystem::CreateInstancedStaticMeshComponentIfNotExisting(const FA2VisualEffectsMeshKey& StaticMeshKey)
{
	TObjectPtr<UInstancedStaticMeshComponent>* Existing = InstancedStaticMeshComponents.Find(StaticMeshKey); // 0x1454932a0
	if (Existing != nullptr && IsValid(*Existing))
	{
		UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Got existing ISM component %s: %s."), *GetNameSafe(*Existing), *MeshKeyToString(StaticMeshKey));
		return *Existing;
	}

	UInstancedStaticMeshComponent* InstancedStaticMeshComponent = NewObject<UInstancedStaticMeshComponent>(Base, UInstancedStaticMeshComponent::StaticClass(), NAME_None, RF_Transient);
	if (InstancedStaticMeshComponent == nullptr)
	{
		UE_LOG(LogA2VisualEffects, Error, TEXT("UA2VisualEffectsSubsystem::CreateInstancedStaticMeshComponentIfNotExisting: Could not create new instanced static mesh component."));
		return nullptr;
	}

	InstancedStaticMeshComponent->NumCustomDataFloats = StaticMeshKey.NumberCustomDataFloats; // direct store +0x6A0
	InstancedStaticMeshComponent->RegisterComponent();
	InstancedStaticMeshComponent->AttachToComponent(Base->GetRootComponent(), FAttachmentTransformRules::SnapToTargetNotIncludingScale); // slot 151
	InstancedStaticMeshComponent->SetStaticMesh(StaticMeshKey.StaticMesh); // slot 333
	const TArray<UMaterialInterface*> Materials = StaticMeshKey.GetMaterials();
	for (int32 Index = 0; Index < Materials.Num(); ++Index)
	{
		InstancedStaticMeshComponent->SetMaterial(Index, Materials[Index]); // slot 205
	}
	InstancedStaticMeshComponent->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true); // slot 231
	InstancedStaticMeshComponent->SetCastShadow(false); // 0x1437a65b0
	InstancedStaticMeshComponents.Add(StaticMeshKey, InstancedStaticMeshComponent); // 0x145492760
	UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Added ISM component %s: %s. There are %d total ISM components now."), *GetNameSafe(InstancedStaticMeshComponent), *MeshKeyToString(StaticMeshKey), InstancedStaticMeshComponents.Num());
	return InstancedStaticMeshComponent;
}

// 0x1454a6e50 (source line 63). SlideBrakingHands keys are NOT collected (verified: only +0xE8, +0x1A0 and +0x200 are walked).
void UA2VisualEffectsSubsystem::DestroyUnusedInstancedStaticMeshComponents()
{
	TSet<FA2VisualEffectsMeshKey> UsedStaticMeshKeys;
	for (const TPair<TObjectPtr<UInstancedStaticMeshComponent>, FA2VisualEffectsMeshPropertiesArray>& Pair : MeshEffects)
	{
		if (Pair.Value.MeshProperties.Num() > 0)
		{
			UsedStaticMeshKeys.Add(Pair.Value.MeshProperties[0].StaticMeshKey); // 0x145491900
		}
	}
	for (const TPair<TObjectPtr<AVRPawn>, FA2VisualEffectsSpeedLinesProperties>& Pair : SpeedLines)
	{
		UsedStaticMeshKeys.Add(Pair.Value.StaticMeshKey);
	}
	for (const TPair<TObjectPtr<USceneComponent>, FA2VisualEffectsTrailProperties>& Pair : Trails)
	{
		UsedStaticMeshKeys.Add(Pair.Value.StaticMeshKey);
	}

	for (auto It = InstancedStaticMeshComponents.CreateIterator(); It; ++It)
	{
		if (!UsedStaticMeshKeys.Contains(It.Key()))
		{
			UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Destroying ISM %s."), *GetNameSafe(It.Value()));
			It.Value()->DestroyComponent(); // slot 139
			It.RemoveCurrent(); // 0x1454c0050
		}
	}
}

// 0x1454ce3e0 (source lines 348-358)
void UA2VisualEffectsSubsystem::TickMeshEffects(float DeltaTime)
{
	FScopeLock Lock(&CriticalSection);
	FVector Location = FVector::ZeroVector;
	if (IsValid(LocalVRPawn))
	{
		Location = LocalVRPawn->GetActorLocation();
	}

	bool bRemovedMeshEffectArray = false;
	for (auto It = MeshEffects.CreateIterator(); It; ++It)
	{
		TArray<FA2VisualEffectsMeshProperties>& MeshProperties = It.Value().MeshProperties;
		for (int32 Index = 0; MeshProperties.IsValidIndex(Index); ++Index)
		{
			MeshProperties[Index].LifeSpan -= DeltaTime;
			if (MeshProperties[Index].LifeSpan > 0.f)
			{
				if (Location == FVector::ZeroVector)
				{
					continue;
				}
				if (FVector::DistSquared(Location, MeshProperties[Index].Transform.GetLocation()) <= MaximumRenderDistanceSquaredForMeshEffects)
				{
					continue;
				}
			}
			It.Key()->RemoveInstanceById(FPrimitiveInstanceId{ MeshProperties[Index].Unknown08 });
			UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed mesh effect instance from %s; there are %d instances now."), *GetNameSafe(It.Key()), It.Key()->GetNumInstances());
			MeshProperties.RemoveAt(Index);
			--Index;
		}
		if (MeshProperties.Num() == 0)
		{
			UE_CLOG(bLogMeshEffects, LogA2VisualEffects, Display, TEXT("Removing the mesh effect array for %s."), *GetNameSafe(It.Key()));
			It.RemoveCurrent(); // 0x1454bfd70
			bRemovedMeshEffectArray = true;
		}
	}
	if (bRemovedMeshEffectArray && bDestroyUnusedInstancedStaticMeshComponents)
	{
		DestroyUnusedInstancedStaticMeshComponents();
	}
}

// 0x1454ce9b0 (source lines 471-525)
void UA2VisualEffectsSubsystem::TickSlideBraking()
{
	FScopeLock Lock(&CriticalSection);
	for (auto It = SlideBrakingHands.CreateIterator(); It; ++It)
	{
		USceneComponent* Hand = It.Key();
		FA2VisualEffectsSlideBrakeProperties& SlideBrakeProperties = It.Value();
		if (IsValid(Hand))
		{
			APlayerRenderer* PlayerRenderer = Cast<APlayerRenderer>(Hand->GetOwner());
			if (IsValid(PlayerRenderer) && IsValid(SlideBrakeProperties.VRPawn)
				&& (SlideBrakeProperties.bActive || SlideBrakeProperties.Instances.Num() != 0))
			{
				const double TimeSeconds = GetWorld()->TimeSeconds;
				if (SlideBrakeProperties.bActive && TimeSeconds >= SlideBrakeProperties.NextSpawnTime)
				{
					SlideBrakeProperties.NextSpawnTime = (float)(TimeSeconds + SlideBrakeProperties.Cooldown);
					// 0x1454cec1b: the spawn orientation is the renderer's hand contact normal (+0x580, or +0x598 with bUseSecondRendererVector)
					const FVector& Direction = SlideBrakeProperties.bUseSecondRendererVector ? PlayerRenderer->RightHandContactNormal : PlayerRenderer->LeftHandContactNormal;
					const FTransform SpawnTransform(Direction.ToOrientationQuat(), Hand->GetComponentLocation());
					const float EndTime = (float)(TimeSeconds + SlideBrakeProperties.LifeSpan);
					const FPrimitiveInstanceId InstanceId = SlideBrakeProperties.InstancedStaticMeshComponent->AddInstanceById(SpawnTransform, true);
					UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Added slide brake instances to %s, there are %d instances now."), *GetNameSafe(SlideBrakeProperties.InstancedStaticMeshComponent), SlideBrakeProperties.InstancedStaticMeshComponent->GetInstanceCount());
					UA2GravityComponent* GravityComponent = SlideBrakeProperties.VRPawn->GravityComponent; // +0x930
					const FVector Gravity = GravityComponent->GetGravityDir() * GravityComponent->GetGravityScale(); // 0x145370480, 0x143507c80
					TArray<float> CustomData = { (float)TimeSeconds, SlideBrakeProperties.LifeSpan,
						(float)(Gravity.X * SlideBrakeProperties.GravityScalar), (float)(Gravity.Y * SlideBrakeProperties.GravityScalar), (float)(Gravity.Z * SlideBrakeProperties.GravityScalar) };
					SlideBrakeProperties.InstancedStaticMeshComponent->SetCustomDataById(InstanceId, CustomData);
					SlideBrakeProperties.Instances.Add(FA2VisualEffectsTimedInstance{ EndTime, InstanceId });
					UE_CLOG(bLogSlideBraking, LogA2VisualEffects, Display, TEXT("Adding slide brake instance; there are %d instances now."), SlideBrakeProperties.Instances.Num());
				}
				for (int32 Index = 0; SlideBrakeProperties.Instances.IsValidIndex(Index); ++Index)
				{
					if (TimeSeconds >= SlideBrakeProperties.Instances[Index].Time)
					{
						SlideBrakeProperties.InstancedStaticMeshComponent->RemoveInstanceById(SlideBrakeProperties.Instances[Index].InstanceId);
						UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed slide brake instance from %s; there are %d instances."), *GetNameSafe(SlideBrakeProperties.InstancedStaticMeshComponent), SlideBrakeProperties.InstancedStaticMeshComponent->GetNumInstances());
						SlideBrakeProperties.Instances.RemoveAt(Index);
						--Index;
						UE_CLOG(bLogSlideBraking, LogA2VisualEffects, Display, TEXT("Removed slide brake instance; there are %d instances now."), SlideBrakeProperties.Instances.Num());
					}
				}
				continue;
			}
		}

		for (int32 Index = 0; Index < SlideBrakeProperties.Instances.Num(); ++Index)
		{
			SlideBrakeProperties.InstancedStaticMeshComponent->RemoveInstanceById(SlideBrakeProperties.Instances[Index].InstanceId);
		}
		UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed slide brake instances from %s; invalid hand, pawn, renderer, or inactive with no instances."), *GetNameSafe(SlideBrakeProperties.InstancedStaticMeshComponent));
		It.RemoveCurrent(); // 0x1454bfe50
	}
}

// 0x1454cf1e0 (source lines 637-742)
void UA2VisualEffectsSubsystem::TickSpeedLines(float DeltaTime)
{
	FScopeLock Lock(&CriticalSection);
	for (auto It = SpeedLines.CreateIterator(); It; ++It)
	{
		AVRPawn* Pawn = It.Key();
		FA2VisualEffectsSpeedLinesProperties& SpeedLinesProperties = It.Value();
		if (IsValid(Pawn))
		{
			const FVector Velocity = Pawn->PawnVelocity; // shipping +0xDF0
			const FVector Direction = Velocity.GetSafeNormal();
			const double Speed = Velocity.Size();
			const double PreviousSpeed = SpeedLinesProperties.LastVelocity.Size();
			if (Speed > PreviousSpeed)
			{
				SpeedLinesProperties.AccumulatedVelocity = FMath::Min<float>((float)((float)(Speed + SpeedLinesProperties.AccumulatedVelocity) - PreviousSpeed), SpeedLinesProperties.AccumulatedVelocityMaximum);
			}
			SpeedLinesProperties.AccumulatedVelocity = FMath::FInterpConstantTo(SpeedLinesProperties.AccumulatedVelocity, 0.f, DeltaTime, SpeedLinesProperties.AccumulatedVelocityLossInterpolationSpeed);

			const bool bFastLines = SpeedLinesProperties.AccumulatedVelocity > UE_SMALL_NUMBER && Speed >= SpeedLinesProperties.MinimumVelocityForSpeedLines;
			if (!bFastLines && Speed < SpeedLinesProperties.VelocityForLines)
			{
				SpeedLinesProperties.LastVelocity = Velocity;
				SpeedLinesProperties.AccumulatedVelocity = 0.f;
				SpeedLinesProperties.SpawnTimer = 0.f;
			}
			else
			{
				const float SpawnPeriod = bFastLines ? SpeedLinesProperties.FastLinesSpawnPeriod : SpeedLinesProperties.LinesSpawnPeriod;
				SpeedLinesProperties.LastVelocity = Velocity;
				if (SpawnPeriod > 0.f)
				{
					SpeedLinesProperties.SpawnTimer += DeltaTime;
					if (SpeedLinesProperties.SpawnTimer >= SpawnPeriod)
					{
						SpeedLinesProperties.SpawnTimer -= SpawnPeriod;

						const FMatrix RotationMatrix = FRotationMatrix::MakeFromX(Direction); // 0x143a25980
						FVector2D RandomPoint;
						FVector2D::FReal LengthSquared;
						do
						{
							RandomPoint.X = FMath::FRand() * 2.f - 1.f;
							RandomPoint.Y = FMath::FRand() * 2.f - 1.f;
							LengthSquared = RandomPoint.SizeSquared();
						}
						while (LengthSquared > 1.0f || LengthSquared < UE_KINDA_SMALL_NUMBER);
						RandomPoint = RandomPoint * (1.0f / FMath::Sqrt(LengthSquared));

						const FVector YAxis = RotationMatrix.GetUnitAxis(EAxis::Y);
						const FVector ZAxis = RotationMatrix.GetUnitAxis(EAxis::Z);
						const FVector TargetLocation = Pawn->HeadLocation + Direction * SpeedLinesProperties.TargetDistance; // head +0xDB8
						const FVector SpawnLocation = TargetLocation + (YAxis * RandomPoint.X + ZAxis * RandomPoint.Y) * SpeedLinesProperties.CircleLocationRadius;
						const FRotator Rotation = FRotationMatrix::MakeFromXZ(TargetLocation - SpawnLocation, Direction).Rotator(); // 0x1427acaa0
						const float LifeSpan = (float)FMath::FRandRange(SpeedLinesProperties.LifeSpanRange.X, SpeedLinesProperties.LifeSpanRange.Y);
						const float ScaleFactor = (float)FMath::FRandRange(SpeedLinesProperties.ScaleRange.X, SpeedLinesProperties.ScaleRange.Y);
						const FTransform SpawnTransform(Rotation, SpawnLocation, FVector(1.0, ScaleFactor * SpeedLinesProperties.Scale.X, ScaleFactor * SpeedLinesProperties.Scale.Y));

						const int32 LineIndex = SpeedLinesProperties.Lines.Add(FA2VisualEffectsTimedInstance{ LifeSpan, FPrimitiveInstanceId() });
						UE_CLOG(bLogSpeedLines, LogA2VisualEffects, Display, TEXT("Added speed line instance %d; there are %d instances."), LineIndex, SpeedLinesProperties.Lines.Num());
						SpeedLinesProperties.Lines[LineIndex].InstanceId = SpeedLinesProperties.InstancedStaticMeshComponent->AddInstanceById(SpawnTransform, true);
						UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Added speed line instance to %s; there are %d instances."), *GetNameSafe(SpeedLinesProperties.InstancedStaticMeshComponent), SpeedLinesProperties.InstancedStaticMeshComponent->GetNumInstances());
						TArray<float> CustomData = { (float)GetWorld()->TimeSeconds, LifeSpan };
						SpeedLinesProperties.InstancedStaticMeshComponent->SetCustomDataById(SpeedLinesProperties.Lines[LineIndex].InstanceId, CustomData);
					}
				}
				else
				{
					SpeedLinesProperties.SpawnTimer = 0.f;
				}
			}

			for (int32 Index = 0; SpeedLinesProperties.Lines.IsValidIndex(Index); ++Index)
			{
				SpeedLinesProperties.Lines[Index].Time -= DeltaTime;
				if (SpeedLinesProperties.Lines[Index].Time <= 0.f)
				{
					SpeedLinesProperties.InstancedStaticMeshComponent->RemoveInstanceById(SpeedLinesProperties.Lines[Index].InstanceId);
					UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed speed line instance from %s; there are %d instances."), *GetNameSafe(SpeedLinesProperties.InstancedStaticMeshComponent), SpeedLinesProperties.InstancedStaticMeshComponent->GetNumInstances());
					SpeedLinesProperties.Lines.RemoveAt(Index);
					--Index;
					UE_CLOG(bLogSpeedLines, LogA2VisualEffects, Display, TEXT("Removed speed line instance; there are %d instances now."), SpeedLinesProperties.Lines.Num());
				}
			}
			continue;
		}

		for (int32 Index = 0; Index < SpeedLinesProperties.Lines.Num(); ++Index)
		{
			SpeedLinesProperties.InstancedStaticMeshComponent->RemoveInstanceById(SpeedLinesProperties.Lines[Index].InstanceId);
		}
		UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed speed line instances from %s; invalid pawn."), *GetNameSafe(SpeedLinesProperties.InstancedStaticMeshComponent));
		It.RemoveCurrent(); // 0x1454bfcb0
	}
}

// 0x1454cffc0 (source lines 877-1049)
void UA2VisualEffectsSubsystem::TickTrails(float DeltaTime)
{
	FScopeLock Lock(&CriticalSection); // +0x48
	const FVector ViewLocation = IsValid(LocalVRPawn) ? LocalVRPawn->GetActorLocation() : FVector::ZeroVector; // +0xD0
	// more trails than allowed: the closest ones come first (0x1454a4200 / 0x1454951b0, rehash 0x1454bef30)
	if (Trails.Num() > MaximumNumberOfTrails && ViewLocation != FVector::ZeroVector) // +0x200, +0x1F8
	{
		Trails.KeySort([&ViewLocation](const USceneComponent& A, const USceneComponent& B)
		{
			return FVector::DistSquared(A.GetComponentLocation(), ViewLocation) < FVector::DistSquared(B.GetComponentLocation(), ViewLocation);
		});
	}
	auto RemoveAllInstances = [](FA2VisualEffectsTrailProperties& Trail)
	{
		for (const FA2VisualEffectsTrailSample& Sample : Trail.Samples)
		{
			if (Sample.InstanceId.IsValid() && Trail.InstancedStaticMeshComponent != nullptr)
			{
				Trail.InstancedStaticMeshComponent->RemoveInstanceById(Sample.InstanceId); // vtable +0xAF8
			}
		}
	};
	int32 DrawnTrails = 0;
	for (auto It = Trails.CreateIterator(); It; ++It)
	{
		USceneComponent* Component = It.Key();
		FA2VisualEffectsTrailProperties& Trail = It.Value();
		if (Component == nullptr || !IsValid(Component))
		{
			RemoveAllInstances(Trail);
			UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed trail instances from %s; invalid component."), *GetNameSafe(Trail.InstancedStaticMeshComponent)); // line 877
			It.RemoveCurrent(); // 0x14551fef0
			continue;
		}
		const FVector Location = Component->GetComponentLocation();
		int32 InstanceCount = -1;
		if (ViewLocation != FVector::ZeroVector && FVector::DistSquared(Location, ViewLocation) > MaximumRenderDistanceSquaredForTrails) // +0x1FC
		{
			InstanceCount = 0;
		}
		FVector Velocity = FVector::ZeroVector;
		if (!Trail.bUseGetComponentVelocity) // +0x74
		{
			if (DeltaTime > 0.f && Trail.LastLocation != FVector::ZeroVector)
			{
				Velocity = (Location - Trail.LastLocation) * (1.0 / DeltaTime);
			}
			Trail.LastLocation = Location; // +0x18
		}
		else
		{
			Velocity = Component->GetComponentVelocity(); // vtable +0x508
		}
		bool bDraw = false;
		if (InstanceCount == -1)
		{
			// instance count from the speed: VelocityRange (+0x78) -> NumberOfInstancesRange (+0x38), rounded
			const double Speed = (float)FMath::Max(FMath::Min(Velocity.Size(), Trail.VelocityRange.Y), 0.0);
			if (Speed >= Trail.VelocityRange.X)
			{
				const double Alpha = (float)((Speed - Trail.VelocityRange.X) / (Trail.VelocityRange.Y - Trail.VelocityRange.X));
				const double Count = Trail.NumberOfInstancesRange.X + Alpha * (Trail.NumberOfInstancesRange.Y - Trail.NumberOfInstancesRange.X);
				InstanceCount = (int32)(Count + 0.5 + Count) >> 1;
				bDraw = InstanceCount > 0 && DrawnTrails < MaximumNumberOfTrails;
			}
		}
		if (!bDraw)
		{
			// nothing to draw: every sample instance goes and the samples are reset (capacity NumberOfInstancesRange.Y)
			if (Trail.Samples.Num() > 0)
			{
				RemoveAllInstances(Trail);
				UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed trail instances from %s; not drawn."), *GetNameSafe(Trail.InstancedStaticMeshComponent)); // line 948
				Trail.Samples.Empty((int32)Trail.NumberOfInstancesRange.Y);
			}
			continue;
		}
		++DrawnTrails;
		// sampling: a new sample every LocationSamplePeriod (+0x30), the oldest beyond InstanceCount removed
		Trail.SampleTimer += DeltaTime; // +0x70
		if (Trail.SampleTimer >= Trail.LocationSamplePeriod)
		{
			Trail.SampleTimer -= Trail.LocationSamplePeriod;
			FA2VisualEffectsTrailSample& NewSample = Trail.Samples.AddDefaulted_GetRef();
			NewSample.Location = Location;
			while (Trail.Samples.Num() > InstanceCount)
			{
				if (Trail.Samples[0].InstanceId.IsValid() && Trail.InstancedStaticMeshComponent != nullptr)
				{
					Trail.InstancedStaticMeshComponent->RemoveInstanceById(Trail.Samples[0].InstanceId);
					UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Removed trail instance from %s (%d samples)."), *GetNameSafe(Trail.InstancedStaticMeshComponent), Trail.Samples.Num()); // line 973
				}
				Trail.Samples.RemoveAt(0);
			}
		}
		// per sample: segment to the next sample (the last one reaches the component), and 12 custom floats
		const int32 NumSamples = Trail.Samples.Num();
		const float Scale = (float)Component->GetComponentScale().X * Trail.Radius / Trail.InitialComponentScale; // +0x210, +0x48 / +0x4C
		for (int32 Index = 0; Index < NumSamples; ++Index)
		{
			FA2VisualEffectsTrailSample& Sample = Trail.Samples[Index];
			const bool bLast = Index >= NumSamples - 1;
			const FVector Next = bLast ? Location : Trail.Samples[Index + 1].Location;
			const FVector Segment = Next - Sample.Location;
			const bool bHasPrevious = bLast ? (InstanceCount > 1 && NumSamples > 1) : Index > 0;
			const FVector PreviousSegment = bHasPrevious ? Trail.Samples[Index - 1].Segment : Segment;
			Sample.Segment = Segment;
			const float InvCount = 1.f / (float)NumSamples;
			const float CustomData[12] = {
				(float)Sample.Location.X, (float)Sample.Location.Y, (float)Sample.Location.Z, (float)Next.X,
				(float)Next.Y, (float)Next.Z, (float)PreviousSegment.X, (float)PreviousSegment.Y,
				(float)PreviousSegment.Z, (float)Index * InvCount, (float)(Index + 1) * InvCount, Scale };
			if (Trail.InstancedStaticMeshComponent == nullptr)
			{
				continue;
			}
			if (!Sample.InstanceId.IsValid())
			{
				Sample.InstanceId = Trail.InstancedStaticMeshComponent->AddInstanceById(FTransform(FQuat::Identity, Sample.Location, FVector::OneVector), true); // 0x143a11d50
				UE_CLOG(bLogIsm, LogA2VisualEffects, Display, TEXT("Added trail instance to %s (%d instances)."), *GetNameSafe(Trail.InstancedStaticMeshComponent), Trail.InstancedStaticMeshComponent->GetInstanceCount()); // line 1049
			}
			Trail.InstancedStaticMeshComponent->SetCustomDataById(Sample.InstanceId, MakeArrayView(CustomData, 12)); // 0x143a310a0
		}
	}
}
