// @reconstructed
// NOTE: done: all own code. Game virtuals slots 87..92 (RegisterRenderable 0x14547b770, UnregisterRenderable 0x14548d6b0,
// NOTE: IsRenderableSupported 0x14546ad20, IsMeshComponentCompatible 0x14546a9b0, UpdateRenderer 0x14548dec0,
// NOTE: Initialize 0x145468e90), the static-mesh renderer factory 0x14544f800 (CreateStaticMeshRenderer) and the shared
// NOTE: counter global 0x149c5cdb0 (RendererCounter). Ctor 0x1454554c0 = UObject() + member defaults (bInstancesDirty = 1),
// NOTE: so no user ctor; slot 0 is the implicit dtor (TMap teardown).
// NOTE: Slot names are inferred (manager forwards RegisterRenderable/UnregisterRenderable to 87/88; 92 is linked among the
// NOTE: Initialize bodies). FAxBatchRenderMeshDesc's non-reflected members (A2Types.h) come from RegisterRenderable.
// NOTE: Finding: UpdateRenderer ends with ISM SetHiddenInGame(false)/SetVisibility(true)/SetHiddenInGame(true)/
// NOTE: SetVisibility(false), and re-shows each source mesh after reading its transform, so the shipping batch ISM is
// NOTE: left hidden and the original meshes stay visible (verified at 0x14548e35a..0x14548e5b7).
// NOTE: Subclass UAxKeyPadButtonRenderer overrides all six slots (87 0x14547b990, 88 0x14548d830, 89 0x14546ad90,
// NOTE: 90 0x140b9c1f0 = return true, 91 0x14548e600, 92 0x1454691b0); its factory is 0x14544f9e0.
#include "UAxBatchRenderer.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"
#include "UObject/UObjectGlobals.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UObject) == 0x28, "UObject shipping size 0x28");
static_assert(STRUCT_OFFSET(UAxBatchRenderer, Owner) == 0x28, "shipping +0x28");
static_assert(STRUCT_OFFSET(UAxBatchRenderer, RegisteredMeshes) == 0x30, "shipping +0x30");
static_assert(STRUCT_OFFSET(UAxBatchRenderer, ISMComponent) == 0x80, "shipping +0x80");
static_assert(STRUCT_OFFSET(UAxBatchRenderer, bInstancesDirty) == 0x88, "shipping +0x88");
static_assert(sizeof(UAxBatchRenderer) == 0x90, "UAxBatchRenderer shipping size 0x90");
static_assert(STRUCT_OFFSET(FAxBatchRenderMeshDesc, RefActor) == 0x00, "shipping +0x00");
static_assert(STRUCT_OFFSET(FAxBatchRenderMeshDesc, Origin) == 0x08, "shipping +0x08");
static_assert(STRUCT_OFFSET(FAxBatchRenderMeshDesc, BoxExtent) == 0x20, "shipping +0x20");
static_assert(STRUCT_OFFSET(FAxBatchRenderMeshDesc, Radius) == 0x38, "shipping +0x38");
static_assert(STRUCT_OFFSET(FAxBatchRenderMeshDesc, InstanceIndex) == 0x3C, "shipping +0x3C (UpdateRenderer writes entry +0x44)");
static_assert(sizeof(FAxBatchRenderMeshDesc) == 0x40, "FAxBatchRenderMeshDesc shipping size 0x40");
#endif

uint32 UAxBatchRenderer::RendererCounter = 0; // shipping global 0x149c5cdb0

// 0x14544f800
UAxBatchRenderer* UAxBatchRenderer::CreateStaticMeshRenderer(AActor* InOwner, AActor* Renderable)
{
	if (Renderable == nullptr)
	{
		return nullptr;
	}
	AStaticMeshActor* MeshActor = Cast<AStaticMeshActor>(Renderable);
	if (MeshActor == nullptr)
	{
		return nullptr;
	}
	UStaticMeshComponent* MeshComponent = MeshActor->GetStaticMeshComponent();
	if (MeshComponent == nullptr || MeshComponent->GetStaticMesh() == nullptr)
	{
		return nullptr;
	}

	const FName BaseName(*FString::Printf(TEXT("BatchRenderer_%u_%u__"), Renderable->GetUniqueID(), RendererCounter++));
	UAxBatchRenderer* NewRenderer = NewObject<UAxBatchRenderer>(InOwner, MakeUniqueObjectName(InOwner, UAxBatchRenderer::StaticClass(), BaseName));
	if (NewRenderer != nullptr)
	{
		NewRenderer->Initialize(InOwner, Renderable); // vtable slot 92
		return NewRenderer;
	}
	return nullptr;
}

// slot 87, 0x14547b770
bool UAxBatchRenderer::RegisterRenderable(AActor* Renderable)
{
	if (Renderable == nullptr)
	{
		return false;
	}
	AStaticMeshActor* MeshActor = Cast<AStaticMeshActor>(Renderable);
	if (MeshActor == nullptr || IsMeshComponentCompatible(MeshActor->GetStaticMeshComponent()) != true)
	{
		return false;
	}
	if (RegisteredMeshes.Find(Renderable) != nullptr)
	{
		return false;
	}

	FAxBatchRenderMeshDesc Desc;
	Desc.RefActor = Renderable;
	Desc.RefActor->GetActorBounds(true, Desc.Origin, Desc.BoxExtent, false); // AActor vtable +0x350
	Desc.Radius = FMath::Max3<float>(Desc.BoxExtent.X, Desc.BoxExtent.Y, Desc.BoxExtent.Z);
	RegisteredMeshes.Add(Renderable, Desc);
	bInstancesDirty = true;
	return true;
}

// slot 88, 0x14548d6b0
void UAxBatchRenderer::UnregisterRenderable(AActor* Renderable)
{
	if (Renderable == nullptr)
	{
		return;
	}
	AStaticMeshActor* MeshActor = Cast<AStaticMeshActor>(Renderable);
	if (MeshActor != nullptr && IsMeshComponentCompatible(MeshActor->GetStaticMeshComponent()) == true)
	{
		if (RegisteredMeshes.Find(Renderable) != nullptr)
		{
			MeshActor->GetStaticMeshComponent()->SetHiddenInGame(false);
			MeshActor->GetStaticMeshComponent()->SetVisibility(true);
			RegisteredMeshes.Remove(Renderable);
			bInstancesDirty = true;
		}
	}
}

// slot 89, 0x14546ad20
bool UAxBatchRenderer::IsRenderableSupported(AActor* Renderable)
{
	if (Renderable != nullptr)
	{
		AStaticMeshActor* MeshActor = Cast<AStaticMeshActor>(Renderable);
		if (MeshActor != nullptr && MeshActor->GetStaticMeshComponent() != nullptr)
		{
			return IsMeshComponentCompatible(MeshActor->GetStaticMeshComponent()); // tail call, vtable slot 90
		}
	}
	return false;
}

// slot 90, 0x14546a9b0
bool UAxBatchRenderer::IsMeshComponentCompatible(UStaticMeshComponent* MeshComponent)
{
	if (MeshComponent == nullptr || MeshComponent->GetStaticMesh() == nullptr)
	{
		return false;
	}
	UStaticMesh* BatchMesh = ISMComponent->GetStaticMesh();
	if (MeshComponent->GetStaticMesh()->GetName() == BatchMesh->GetName())
	{
		const int32 NumMaterials = MeshComponent->GetNumMaterials();
		ISMComponent->GetNumMaterials(); // shipping makes this virtual call and ignores the result (0x14546aac7)
		for (int32 MaterialIndex = 0; MaterialIndex < NumMaterials; ++MaterialIndex)
		{
			UMaterialInterface* Material = MeshComponent->GetMaterial(MaterialIndex);
			UMaterialInterface* BatchMaterial = ISMComponent->GetMaterial(MaterialIndex);
			if ((Material == nullptr) != (BatchMaterial == nullptr))
			{
				return false;
			}
			if (Material != nullptr && Material->GetName() != BatchMaterial->GetName())
			{
				return false;
			}
		}

		if (MeshComponent->GetGenerateOverlapEvents() == ISMComponent->GetGenerateOverlapEvents()
			&& MeshComponent->GetCollisionObjectType() == ISMComponent->GetCollisionObjectType())
		{
			const FName ProfileName = MeshComponent->GetCollisionProfileName();
			if (ProfileName == ISMComponent->GetCollisionProfileName())
			{
				if (ProfileName != UCollisionProfile::CustomCollisionProfileName)
				{
					return true;
				}
				if (MeshComponent->GetCollisionEnabled() == ISMComponent->GetCollisionEnabled()
					&& MeshComponent->GetCollisionResponseToChannels() == ISMComponent->GetCollisionResponseToChannels())
				{
					return true;
				}
			}
		}
	}
	return false;
}

// slot 91, 0x14548dec0
void UAxBatchRenderer::UpdateRenderer()
{
	GetWorld(); // shipping makes this virtual call (vtable +0x188) and ignores the result

	if (ISMComponent != nullptr)
	{
		for (auto It = RegisteredMeshes.CreateIterator(); It; ++It)
		{
			TWeakObjectPtr<AStaticMeshActor> MeshActor = Cast<AStaticMeshActor>(It.Value().RefActor.Get());
			if (!MeshActor.IsValid())
			{
				It.RemoveCurrent();
				bInstancesDirty = true;
			}
		}

		if (bInstancesDirty == true)
		{
			ISMComponent->ClearInstances();
			ISMComponent->PreAllocateInstancesMemory(RegisteredMeshes.Num());

			TArray<FTransform> InstanceTransforms;
			InstanceTransforms.Reserve(RegisteredMeshes.Num());
			int32 InstanceIndex = 0;
			for (auto It = RegisteredMeshes.CreateIterator(); It; ++It)
			{
				FAxBatchRenderMeshDesc& Desc = It.Value();
				TWeakObjectPtr<AStaticMeshActor> MeshActor = Cast<AStaticMeshActor>(Desc.RefActor.Get());
				Desc.InstanceIndex = InstanceIndex++;
				MeshActor->GetStaticMeshComponent()->SetHiddenInGame(true);
				MeshActor->GetStaticMeshComponent()->SetVisibility(false);
				// Shipping reads scale, location, then rotation, each through a fresh weak Get() (MSVC right-to-left args).
				InstanceTransforms.Add(FTransform(
					MeshActor->GetStaticMeshComponent()->GetComponentQuat(),
					MeshActor->GetStaticMeshComponent()->GetComponentLocation(),
					MeshActor->GetStaticMeshComponent()->GetComponentScale()));
				MeshActor->GetStaticMeshComponent()->SetHiddenInGame(false);
				MeshActor->GetStaticMeshComponent()->SetVisibility(true);
			}

			ISMComponent->AddInstances(InstanceTransforms, false, true, true);
			bInstancesDirty = false;
		}

		ISMComponent->SetHiddenInGame(false);
		ISMComponent->SetVisibility(true);
		ISMComponent->SetHiddenInGame(true);
		ISMComponent->SetVisibility(false);
	}
}

// slot 92, 0x145468e90
void UAxBatchRenderer::Initialize(AActor* InOwner, AActor* Renderable)
{
	GetWorld(); // shipping makes this virtual call (vtable +0x188) and ignores the result

	if (ISMComponent == nullptr && Renderable != nullptr)
	{
		AStaticMeshActor* MeshActor = Cast<AStaticMeshActor>(Renderable);
		if (MeshActor != nullptr)
		{
			UStaticMeshComponent* MeshComponent = MeshActor->GetStaticMeshComponent();
			if (MeshComponent != nullptr)
			{
				UStaticMesh* StaticMesh = MeshComponent->GetStaticMesh();
				Owner = InOwner;

				const FName BaseName(*FString::Printf(TEXT("BatchRenderer_ISM_%s_%u_%u__"), *StaticMesh->GetName(), GetUniqueID(), RendererCounter));
				ISMComponent = NewObject<UInstancedStaticMeshComponent>(Owner, MakeUniqueObjectName(this, UInstancedStaticMeshComponent::StaticClass(), BaseName));
				ISMComponent->RegisterComponent();
				ISMComponent->AttachToComponent(Owner->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform); // rules global 0x149a072b4 (all zero)
				ISMComponent->SetStaticMesh(StaticMesh);
				ISMComponent->SetMobility(EComponentMobility::Static);
				for (int32 MaterialIndex = 0; MaterialIndex < MeshComponent->GetNumMaterials(); ++MaterialIndex)
				{
					ISMComponent->SetMaterial(MaterialIndex, MeshComponent->GetMaterial(MaterialIndex));
				}
				ISMComponent->SetGenerateOverlapEvents(MeshComponent->GetGenerateOverlapEvents());

				const FName ProfileName = MeshComponent->GetCollisionProfileName();
				ISMComponent->SetCollisionProfileName(ProfileName, true);
				if (ProfileName == UCollisionProfile::CustomCollisionProfileName)
				{
					ISMComponent->SetCollisionEnabled(MeshComponent->GetCollisionEnabled());
					ISMComponent->SetCollisionObjectType(MeshComponent->GetCollisionObjectType());
					ISMComponent->SetCollisionResponseToChannels(MeshComponent->GetCollisionResponseToChannels());
				}

				ISMComponent->SetHiddenInGame(false);
				ISMComponent->SetVisibility(true);
			}
		}
	}
}
