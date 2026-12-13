// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UAxBatchRenderer.generated.h"

class AActor;
class UInstancedStaticMeshComponent;
class UObject;
class UStaticMeshComponent;

// shipping size 0x90
UCLASS(Blueprintable, BlueprintType)
class A2_API UAxBatchRenderer : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<AActor> Owner; // 0x0028
	UPROPERTY()
	TMap<TObjectPtr<UObject>, FAxBatchRenderMeshDesc> RegisteredMeshes; // 0x0030
	UPROPERTY(Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> ISMComponent; // 0x0080

	// Non-reflected. Set by Register/Unregister/stale removal, consumed and cleared by UpdateRenderer (ctor 0x1454554c0 stores 1).
	bool bInstancesDirty = true; // shipping +0x88

	// Game virtuals introduced here (primary vtable slots 87..92, in slot order). Names are inferred from behaviour and
	// callers: UAxBatchRenderingManagerComponent::RegisterRenderable/UnregisterRenderable forward to 87/88 and
	// FindOrCreateRenderer queries 89. Every slot is overridden by UAxKeyPadButtonRenderer.
	virtual bool RegisterRenderable(AActor* Renderable);                         // slot 87 0x14547b770
	virtual void UnregisterRenderable(AActor* Renderable);                       // slot 88 0x14548d6b0
	virtual bool IsRenderableSupported(AActor* Renderable);                      // slot 89 0x14546ad20
	virtual bool IsMeshComponentCompatible(UStaticMeshComponent* MeshComponent); // slot 90 0x14546a9b0
	virtual void UpdateRenderer();                                               // slot 91 0x14548dec0
	virtual void Initialize(AActor* InOwner, AActor* Renderable);                // slot 92 0x145468e90

	// Non-virtual factory 0x14544f800 (called by UAxBatchRenderingManagerComponent::FindOrCreateRenderer 0x1454654a0
	// for AStaticMeshActor renderables). Name and ownership inferred.
	static UAxBatchRenderer* CreateStaticMeshRenderer(AActor* InOwner, AActor* Renderable);

	// Global uint32 0x149c5cdb0: post-incremented by the renderer factories (0x14544f800, keypad 0x14544f9e0) and
	// printed into the ISM name by Initialize. Name inferred.
	static uint32 RendererCounter;
};
