// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxBatchRenderer.h"
#include "UAxKeyPadButtonRenderer.generated.h"

class UInstancedStaticMeshComponent;
class UObject;

// shipping size 0xF8
UCLASS(Blueprintable, BlueprintType)
class A2_API UAxKeyPadButtonRenderer : public UAxBatchRenderer
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> ButtonOffISMComponent; // 0x0090
	UPROPERTY(Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> ButtonOnISMComponent; // 0x0098
	UPROPERTY()
	TMap<TWeakObjectPtr<UObject>, TEnumAsByte<EAxKeypadButtonState::Type>> ButtonStateMap; // 0x00A0

	// Non-reflected. Ctor 0x145455580 stores 1. UpdateRenderer shows the two ISMs and hides the source button meshes while
	// it is set (and the reverse when clear). Name inferred; no writer other than the ctor found.
	bool bBatchRenderingEnabled = true; // shipping +0xF0

	// UAxBatchRenderer game virtuals (slots 87..92), all overridden.
	virtual bool RegisterRenderable(AActor* Renderable) override;                         // slot 87 0x14547b990
	virtual void UnregisterRenderable(AActor* Renderable) override;                       // slot 88 0x14548d830
	virtual bool IsRenderableSupported(AActor* Renderable) override;                      // slot 89 0x14546ad90
	virtual bool IsMeshComponentCompatible(UStaticMeshComponent* MeshComponent) override; // slot 90 0x140b9c1f0 (shared "return true")
	virtual void UpdateRenderer() override;                                               // slot 91 0x14548e600
	virtual void Initialize(AActor* InOwner, AActor* Renderable) override;                // slot 92 0x1454691b0

	// Non-virtual factory 0x14544f9e0 (called by UAxBatchRenderingManagerComponent::FindOrCreateRenderer 0x1454654a0 for
	// AKeypadButton renderables). Name and ownership inferred.
	static UAxBatchRenderer* CreateKeyPadButtonRenderer(AActor* InOwner, AActor* Renderable);
};
