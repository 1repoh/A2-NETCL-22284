// @reconstructed
// NOTE: Complete: ctor 0x14538c170, BeginPlay (slot 118), TickComponent (slot 121), OnComponentDestroyed (slot 141),
// NOTE:   ActivateReaction_Implementation (slot 149 0x1453903d0, called by exec thunk 0x14401eba0), and all UFUNCTIONs.
// NOTE: Vtable 0x14851cc00 differs from UActorComponent only in slots 0, 118, 121, 141, 149.
// NOTE: sub_143B283D0 = UMaterialInstanceDynamic::SetVectorParameterValue.
#include "UReactiveHitComponent.h"
#include "UReactiveHitManagerComponent.h"
#include "AAxGameState.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"

// 0x14538c170 (default ctor)
UReactiveHitComponent::UReactiveHitComponent()
{
	PrimaryComponentTick.bCanEverTick = true; // byte +0x42 |= 2
	enabled = true;                           // +0xC0
	materialFadeDuration = 1.0f;              // +0xC4
	activationCooldown = 0.25f;               // +0xC8
	bSubsystemTickEnabled = false;            // +0xA8
	FadeTimeRemaining = -1.0f;                // +0xB8
	CooldownRemaining = -1.0f;                // +0xBC
	flashColor = FLinearColor(1.0f, 0.0f, 0.0f, 1.0f); // +0xCC (xmmword 0x14735cb90)
	baseColor = FLinearColor(0.0f, 0.0f, 0.0f, 1.0f);  // +0xDC
	materialParameterName = NAME_None;                 // +0xEC
	OnReactionActivated.AddDynamic(this, &UReactiveHitComponent::ReceiveReactionActivated); // +0xF8
}

// 0x1453f32e0
bool UReactiveHitComponent::RegisterWithManager()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return false;
	}
	AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState()); // World +0x160
	if (GameState == nullptr || GameState->ReactiveHitManagerComponent == nullptr) // +0x368
	{
		return false;
	}
	GameState->ReactiveHitManagerComponent->Components.Add(this); // manager +0xA8
	return true;
}

// 0x1454046b0 (inlined TArray::Remove: stable compaction of every entry == this, no shrink)
bool UReactiveHitComponent::UnregisterFromManager()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return false;
	}
	AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
	if (GameState == nullptr || GameState->ReactiveHitManagerComponent == nullptr)
	{
		return false;
	}
	GameState->ReactiveHitManagerComponent->Components.Remove(this);
	return true;
}

// slot 118, 0x1453960f0
void UReactiveHitComponent::BeginPlay()
{
	Super::BeginPlay();
	SetComponentTickEnabled(false); // vtable +0x3D8 (slot 123): ticked by UReactiveHitManagerComponent instead
	RegisterWithManager();
}

// slot 141, 0x1453a9560
void UReactiveHitComponent::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	Super::OnComponentDestroyed(bDestroyingHierarchy);
	UnregisterFromManager();
}

// slot 121, 0x1453c9bd0
void UReactiveHitComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (enabled && Material != nullptr && FadeTimeRemaining > 0.0f)
	{
		FadeTimeRemaining -= DeltaTime;
		const float T = 1.0f - FMath::Max(FMath::Min(FadeTimeRemaining / materialFadeDuration, 1.0f), 0.0f);
		// cubic ease (constants verbatim from the binary)
		const float S = (((T * T) * (T * 6.9196f)) - ((T * 13.7118f) * T)) + (T * 6.79212f);
		const float InvS = 1.0f - S;
		const FLinearColor Color(
			(InvS * baseColor.R) + (S * flashColor.R),
			(InvS * baseColor.G) + (S * flashColor.G),
			(InvS * baseColor.B) + (S * flashColor.B),
			(InvS * baseColor.A) + (S * flashColor.A));
		Material->SetVectorParameterValue(materialParameterName, Color);
	}
	if (CooldownRemaining <= 0.0f || (CooldownRemaining -= DeltaTime) <= 0.0f)
	{
		if (FadeTimeRemaining <= 0.0f)
		{
			bSubsystemTickEnabled = false;
		}
	}
}

// vtable slot 149, 0x1453903d0 (called by the exec/RPC thunk 0x14401eba0)
void UReactiveHitComponent::ActivateReaction_Implementation()
{
	if (CooldownRemaining <= 0.0f)
	{
		OnReactionActivated.Broadcast(); // 0x143232340; ReceiveReactionActivated (bound in the ctor) restarts the fade
		CooldownRemaining = activationCooldown;
		bSubsystemTickEnabled = true;
	}
}

// native thunk 0x1453396a0, impl 0x14206be20
UMaterialInstanceDynamic* UReactiveHitComponent::GetMaterial() const
{
	return Material;
}

// native thunk 0x145339ea0
void UReactiveHitComponent::ReceiveReactionActivated()
{
	FadeTimeRemaining = materialFadeDuration;
}

// native thunk 0x145339fb0, impl 0x1453ba7a0
void UReactiveHitComponent::ResetColor()
{
	if (Material)
	{
		Material->SetVectorParameterValue(materialParameterName, baseColor);
	}
}

// native thunk 0x14533a480, impl 0x1453c0190
void UReactiveHitComponent::SetMaterial(UMaterialInstanceDynamic* _material)
{
	Material = _material;
	if (_material)
	{
		_material->SetVectorParameterValue(materialParameterName, baseColor);
	}
}
