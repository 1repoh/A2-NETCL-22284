// @reconstructed
// NOTE: done: all own code. 4 UFUNCTIONs (Register* share impl 0x14547b950 -> UAxBatchRenderer slot 87 RegisterRenderable;
// NOTE: Unregister* share 0x14548d800 -> slot 88 UnregisterRenderable; both go through FindOrCreateRenderer, so an unregister
// NOTE: can create a renderer, as in shipping). FindOrCreateRenderer 0x1454654a0 (slot 89 IsRenderableSupported search, then
// NOTE: UAxBatchRenderer::CreateStaticMeshRenderer 0x14544f800 / UAxKeyPadButtonRenderer::CreateKeyPadButtonRenderer 0x14544f9e0),
// NOTE: EnsureRenderingManagerActor 0x145483cb0, ctor 0x145455520 (default ctor, bCanEverTick), BeginPlay 0x14545b840,
// NOTE: EndPlay 0x1446d29b0 (one-jmp Super, COMDAT-folded with ULuauScriptComponent::EndPlay), TickComponent 0x1454888b0
// NOTE: (Super, then slot 91 UpdateRenderer on every renderer). Dtor 0x145315770 is the implicit one.
// NOTE: Finding: the manager actor is spawned with SpawnActor(AActor::StaticClass(), &FTransform::Identity (global 0x1496ad0d0),
// NOTE: params with Owner = GetOwner()).
#include "UAxBatchRenderingManagerComponent.h"
#include "UAxBatchRenderer.h"
#include "UAxKeyPadButtonRenderer.h"
#include "AKeypadButton.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UAxBatchRenderingManagerComponent, RenderingManagerActor) == 0xA8, "shipping +0xA8");
static_assert(STRUCT_OFFSET(UAxBatchRenderingManagerComponent, Renderers) == 0xB0, "shipping +0xB0");
static_assert(sizeof(UAxBatchRenderingManagerComponent) == 0xC0, "UAxBatchRenderingManagerComponent shipping size 0xC0");
#endif

// 0x145455520
UAxBatchRenderingManagerComponent::UAxBatchRenderingManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true; // +0x42 |= 2
}

// slot 118, 0x14545b840
void UAxBatchRenderingManagerComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x143709dd0
	EnsureRenderingManagerActor();
}

// slot 119, 0x1446d29b0
void UAxBatchRenderingManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // jmp 0x143715a90
}

// slot 121, 0x1454888b0
void UAxBatchRenderingManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14372c3c0
	for (UAxBatchRenderer* Renderer : Renderers)
	{
		Renderer->UpdateRenderer(); // vtable slot 91
	}
}

// native thunk 0x145318400, impl 0x14547b950
bool UAxBatchRenderingManagerComponent::RegisterRenderable(AActor* Renderable)
{
	if (UAxBatchRenderer* Renderer = FindOrCreateRenderer(Renderable))
	{
		return Renderer->RegisterRenderable(Renderable); // vtable slot 87
	}
	return false;
}

// native thunk 0x145318400 (same exec/impl as RegisterRenderable)
bool UAxBatchRenderingManagerComponent::RegisterStaticMeshActor(AStaticMeshActor* NewStaticMeshActor)
{
	return RegisterRenderable(NewStaticMeshActor);
}

// native thunk 0x14531a760, impl 0x14548d800
void UAxBatchRenderingManagerComponent::UnregisterRenderable(AActor* ExistingRenderable)
{
	if (UAxBatchRenderer* Renderer = FindOrCreateRenderer(ExistingRenderable))
	{
		Renderer->UnregisterRenderable(ExistingRenderable); // vtable slot 88
	}
}

// native thunk 0x14531a760 (same exec/impl as UnregisterRenderable)
void UAxBatchRenderingManagerComponent::UnregisterStaticMeshActor(AStaticMeshActor* ExistingStaticMeshActor)
{
	UnregisterRenderable(ExistingStaticMeshActor);
}

// 0x1454654a0
UAxBatchRenderer* UAxBatchRenderingManagerComponent::FindOrCreateRenderer(AActor* Renderable)
{
	if (!Renderable)
	{
		return nullptr;
	}

	EnsureRenderingManagerActor();
	for (UAxBatchRenderer* Renderer : Renderers)
	{
		if (Renderer->IsRenderableSupported(Renderable)) // vtable slot 89
		{
			return Renderer;
		}
	}

	UAxBatchRenderer* NewRenderer = nullptr;
	if (Renderable->IsA<AStaticMeshActor>())
	{
		NewRenderer = UAxBatchRenderer::CreateStaticMeshRenderer(RenderingManagerActor, Renderable);
	}
	else if (Renderable->IsA<AKeypadButton>())
	{
		NewRenderer = UAxKeyPadButtonRenderer::CreateKeyPadButtonRenderer(RenderingManagerActor, Renderable);
	}
	else
	{
		return nullptr;
	}
	if (NewRenderer)
	{
		Renderers.Add(NewRenderer);
		return NewRenderer;
	}
	return nullptr;
}

// 0x145483cb0
void UAxBatchRenderingManagerComponent::EnsureRenderingManagerActor()
{
	if (RenderingManagerActor == nullptr)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = GetOwner();
		RenderingManagerActor = GetWorld()->SpawnActor(AActor::StaticClass(), &FTransform::Identity, SpawnParams); // 0x143abb120
		USceneComponent* BatchRoot = NewObject<USceneComponent>(RenderingManagerActor, TEXT("Batch Renderer Root Component"));
		BatchRoot->RegisterComponent();
		RenderingManagerActor->SetRootComponent(BatchRoot);
	}
}
