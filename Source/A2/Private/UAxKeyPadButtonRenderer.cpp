// @reconstructed
// NOTE: done: all own code. Overrides of the UAxBatchRenderer game virtuals: RegisterRenderable 0x14547b990,
// NOTE: UnregisterRenderable 0x14548d830, IsRenderableSupported 0x14546ad90, IsMeshComponentCompatible 0x140b9c1f0 (shared
// NOTE: "return true" body), UpdateRenderer 0x14548e600, Initialize 0x1454691b0; factory 0x14544f9e0 (CreateKeyPadButtonRenderer,
// NOTE: post-increments UAxBatchRenderer::RendererCounter). Ctor 0x145455580 = UObject() + member defaults (parent's inlined,
// NOTE: bBatchRenderingEnabled +0xF0 = 1), so no user ctor; slot 0 dtor 0x14532b410 is the implicit one (TMap teardown).
// NOTE: Findings: 0x1453ea4e0(World) = Cast<UA2GameInstance>(World->OwningGameInstance) (null-world check); Initialize takes the
// NOTE: ISM materials from UA2GameInstance::KeypadButtonOff/OnMaterial and writes ISM NumCustomDataFloats (+0x6A0) = 0 directly;
// NOTE: cull distance 3000.f (float global 0x1476bf300). UnregisterRenderable does not remove the ButtonStateMap entry (shipping).
// NOTE: The ISM names print `this` with %08X (pointer passed as the vararg).
#include "UAxKeyPadButtonRenderer.h"

#include "AKeypadButton.h"
#include "UA2GameInstance.h"
#include "UAxTextRenderComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"
#include "UObject/UObjectGlobals.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UAxKeyPadButtonRenderer, ButtonOffISMComponent) == 0x90, "shipping +0x90");
static_assert(STRUCT_OFFSET(UAxKeyPadButtonRenderer, ButtonOnISMComponent) == 0x98, "shipping +0x98");
static_assert(STRUCT_OFFSET(UAxKeyPadButtonRenderer, ButtonStateMap) == 0xA0, "shipping +0xA0");
static_assert(STRUCT_OFFSET(UAxKeyPadButtonRenderer, bBatchRenderingEnabled) == 0xF0, "shipping +0xF0");
static_assert(sizeof(UAxKeyPadButtonRenderer) == 0xF8, "UAxKeyPadButtonRenderer shipping size 0xF8");
#endif

// Shared out-of-line helper 0x1453ea4e0 (7 callers; owner not identified): the world's game instance as UA2GameInstance.
static UA2GameInstance* GetA2GameInstance(UWorld* World)
{
	if (World == nullptr)
	{
		return nullptr;
	}
	return Cast<UA2GameInstance>(World->GetGameInstance());
}

// 0x14544f9e0
UAxBatchRenderer* UAxKeyPadButtonRenderer::CreateKeyPadButtonRenderer(AActor* InOwner, AActor* Renderable)
{
	if (Renderable == nullptr)
	{
		return nullptr;
	}
	AKeypadButton* Button = Cast<AKeypadButton>(Renderable);
	if (Button == nullptr)
	{
		return nullptr;
	}
	if (Button->buttonMesh == nullptr || Button->buttonMesh->GetStaticMesh() == nullptr)
	{
		return nullptr;
	}
	if (!Button->bShouldRegisterWithBatchRenderer)
	{
		return nullptr;
	}

	const FName BaseName(*FString::Printf(TEXT("BatchRenderer_%u_%u__"), Renderable->GetUniqueID(), RendererCounter++));
	UAxKeyPadButtonRenderer* NewRenderer = NewObject<UAxKeyPadButtonRenderer>(InOwner, MakeUniqueObjectName(InOwner, UAxKeyPadButtonRenderer::StaticClass(), BaseName));
	if (NewRenderer != nullptr)
	{
		NewRenderer->Initialize(InOwner, Renderable); // vtable slot 92
		return NewRenderer;
	}
	return nullptr;
}

// slot 87, 0x14547b990
bool UAxKeyPadButtonRenderer::RegisterRenderable(AActor* Renderable)
{
	if (Renderable == nullptr)
	{
		return false;
	}
	AKeypadButton* Button = Cast<AKeypadButton>(Renderable);
	if (Button == nullptr || IsMeshComponentCompatible(Button->buttonMesh) != true)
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
	ButtonStateMap.Add(TWeakObjectPtr<UObject>(Renderable), Button->ButtonState); // direct read of +0x2F0
	RegisteredMeshes.Add(Renderable, Desc);
	bInstancesDirty = true;
	return true;
}

// slot 88, 0x14548d830
void UAxKeyPadButtonRenderer::UnregisterRenderable(AActor* Renderable)
{
	if (Renderable == nullptr)
	{
		return;
	}
	AKeypadButton* Button = Cast<AKeypadButton>(Renderable);
	if (Button != nullptr && IsMeshComponentCompatible(Button->buttonMesh) == true)
	{
		if (RegisteredMeshes.Find(Renderable) != nullptr)
		{
			Button->buttonMesh->SetHiddenInGame(false);
			Button->buttonMesh->SetVisibility(true);
			Button->buttonText->SetHiddenInGame(false);
			Button->buttonText->SetVisibility(true);
			RegisteredMeshes.Remove(Renderable);
			bInstancesDirty = true;
		}
	}
}

// slot 89, 0x14546ad90
bool UAxKeyPadButtonRenderer::IsRenderableSupported(AActor* Renderable)
{
	if (Renderable != nullptr)
	{
		AKeypadButton* Button = Cast<AKeypadButton>(Renderable);
		if (Button != nullptr && Button->buttonMesh != nullptr)
		{
			return IsMeshComponentCompatible(Button->buttonMesh); // tail call, vtable slot 90
		}
	}
	return false;
}

// slot 90, 0x140b9c1f0 (COMDAT-folded "return true" shared by 71 functions)
bool UAxKeyPadButtonRenderer::IsMeshComponentCompatible(UStaticMeshComponent* MeshComponent)
{
	return true;
}

// slot 91, 0x14548e600
void UAxKeyPadButtonRenderer::UpdateRenderer()
{
	GetWorld(); // shipping makes this virtual call (vtable +0x188) and ignores the result

	if (ButtonOffISMComponent == nullptr || ButtonOnISMComponent == nullptr)
	{
		return;
	}

	TArray<FTransform> OffTransforms;
	ButtonOffISMComponent->SetHiddenInGame(bBatchRenderingEnabled == false);
	ButtonOffISMComponent->SetVisibility(bBatchRenderingEnabled);
	OffTransforms.Reserve(RegisteredMeshes.Num());

	TArray<FTransform> OnTransforms;
	ButtonOnISMComponent->SetHiddenInGame(bBatchRenderingEnabled == false);
	ButtonOnISMComponent->SetVisibility(bBatchRenderingEnabled);
	OnTransforms.Reserve(RegisteredMeshes.Num());

	for (auto It = RegisteredMeshes.CreateIterator(); It; ++It)
	{
		FAxBatchRenderMeshDesc& Desc = It.Value();
		TWeakObjectPtr<AKeypadButton> Button = Cast<AKeypadButton>(Desc.RefActor.Get());
		if (Button.IsValid())
		{
			// Shipping reads scale, location, then rotation, each through a fresh weak Get() (MSVC right-to-left args).
			const FTransform InstanceTransform(
				Button->buttonMesh->GetComponentQuat(),
				Button->buttonMesh->GetComponentLocation(),
				Button->buttonMesh->GetComponentScale());
			const TEnumAsByte<EAxKeypadButtonState::Type> State = Button->GetButtonState();
			if (State.GetValue() != EAxKeypadButtonState::Off)
			{
				OnTransforms.Add(InstanceTransform);
			}
			else
			{
				OffTransforms.Add(InstanceTransform);
			}

			if (TEnumAsByte<EAxKeypadButtonState::Type>* StoredState = ButtonStateMap.Find(Desc.RefActor))
			{
				if (StoredState->GetValue() != State.GetValue())
				{
					bInstancesDirty = true;
					*StoredState = State;
				}
			}

			Button->buttonMesh->SetHiddenInGame(bBatchRenderingEnabled);
			Button->buttonMesh->SetVisibility(bBatchRenderingEnabled == false);
			Button->buttonMesh->SetCullDistance(3000.f); // float global 0x1476bf300
		}
		else
		{
			It.RemoveCurrent();
			bInstancesDirty = true;
		}
	}

	if (bInstancesDirty == true)
	{
		ButtonOffISMComponent->ClearInstances();
		ButtonOffISMComponent->AddInstances(OffTransforms, false, true, true);
		ButtonOnISMComponent->ClearInstances();
		ButtonOnISMComponent->AddInstances(OnTransforms, false, true, true);
		bInstancesDirty = false;
	}
}

// slot 92, 0x1454691b0
void UAxKeyPadButtonRenderer::Initialize(AActor* InOwner, AActor* Renderable)
{
	GetWorld(); // shipping makes this virtual call (vtable +0x188) and ignores the result

	if (ButtonOffISMComponent == nullptr || ButtonOnISMComponent == nullptr)
	{
		AKeypadButton* Button = Cast<AKeypadButton>(Renderable); // no null check on Button below (shipping)
		Owner = InOwner;
		UA2GameInstance* GameInstance = GetA2GameInstance(GetWorld()); // no null check on the result (shipping)
		UStaticMesh* StaticMesh = Button->buttonMesh->GetStaticMesh();
		UMaterialInterface* OffMaterial = GameInstance->KeypadButtonOffMaterial;
		UMaterialInterface* OnMaterial = GameInstance->KeypadButtonOnMaterial;

		// Shipping passes `this` itself as the %08X vararg.
		const FName OffName = MakeUniqueObjectName(this, UAxKeyPadButtonRenderer::StaticClass(), FName(*FString::Printf(TEXT("KeypadButtonOff_%08X__"), (UPTRINT)this)));
		const FName OnName = MakeUniqueObjectName(this, UAxKeyPadButtonRenderer::StaticClass(), FName(*FString::Printf(TEXT("KeypadButtonOn_%08X__"), (UPTRINT)this)));

		if (StaticMesh != nullptr && OffMaterial != nullptr && OnMaterial != nullptr)
		{
			ButtonOffISMComponent = NewObject<UInstancedStaticMeshComponent>(this, OffName);
			ButtonOffISMComponent->RegisterComponent();
			ButtonOffISMComponent->AttachToComponent(Owner->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform); // rules global 0x149a072b4
			ButtonOffISMComponent->SetStaticMesh(StaticMesh);
			ButtonOffISMComponent->SetMaterial(0, OffMaterial);
			ButtonOffISMComponent->SetHiddenInGame(false);
			ButtonOffISMComponent->NumCustomDataFloats = 0;

			ButtonOnISMComponent = NewObject<UInstancedStaticMeshComponent>(this, OnName);
			ButtonOnISMComponent->RegisterComponent();
			ButtonOnISMComponent->AttachToComponent(Owner->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
			ButtonOnISMComponent->SetStaticMesh(StaticMesh);
			ButtonOnISMComponent->SetMaterial(0, OnMaterial);
			ButtonOnISMComponent->SetHiddenInGame(false);
			ButtonOnISMComponent->NumCustomDataFloats = 0;

			ButtonOnISMComponent->SetCullDistance(3000.f); // float global 0x1476bf300
			ButtonOffISMComponent->SetCullDistance(3000.f);
		}
	}
}
