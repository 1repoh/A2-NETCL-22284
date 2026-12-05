// @reconstructed
// NOTE: done: ctor (0x1453d81b0; colors read with pedis at 0x14735cb50/0x14735cb90), BeginPlay (0x1453de9f0), EndPlay, OnComponentDestroyed,
// NOTE: AddWidgetsToLocalPlayer (0x1453dbbf0), Remove* (0x1453f3e00 onscreen, 0x1453f3d90 offscreen, 0x1453f3f20 both), Setup* (0x1453f6230 ...).
// NOTE: done (bin0 #3): TickComponent 0x1453fc8d0 (projection onto the HUD plane, onscreen ellipse test, behind-viewer angle bias, smoothing,
// NOTE: TauAngle = angle / 2pi), HUDIndicatorManagerComponent registration (BeginPlay) and removal 0x145404550. Constants read with pedis.
// NOTE: Head axes: 0x143791400 GetForwardVector, 0x1437DEA90 GetRightVector, 0x1437E1420 GetUpVector; 0x140FDA3F0 = atan2 (double);
// NOTE: 0x1471bb3e0 = __libm_sse2_sincosf (MSVC fusion of FMath::Sin + FMath::Cos). All SetVisibility calls pass DirtyOnly (no propagation).
// NOTE: Uncertain: the attach rules global 0x149a072b4 is runtime-initialised (read as KeepRelativeTransform); the MID parameter name
// NOTE: literal is pooled/unreadable (read as "Color"); UPrimitiveComponent byte +0x25B bit 0x40 is cleared on each billboard (not mapped).
#include "UHUDIndicatorComponent.h"
#include "AAxGameState.h"
#include "UHUDIndicatorManagerComponent.h"
#include "APlayerRenderer.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "Components/MaterialBillboardComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

namespace
{
	UMaterialBillboardComponent* CreateIndicator(USceneComponent* Parent, float Distance, UMaterialInterface* Material, const FVector2D& BaseSize)
	{
		UMaterialBillboardComponent* Indicator = NewObject<UMaterialBillboardComponent>(Parent);
		Indicator->CreationMethod = EComponentCreationMethod::Instance;
		Indicator->RegisterComponent();
		Indicator->SetRelativeTransform(FTransform(FQuat::Identity, FVector(Distance, 0.0, 0.0), FVector::OneVector));
		Indicator->AttachToComponent(Parent, FAttachmentTransformRules::KeepRelativeTransform);
		Indicator->AddElement(Material, nullptr, false, BaseSize.X, BaseSize.Y, nullptr);
		return Indicator;
	}
}

UHUDIndicatorComponent::UHUDIndicatorComponent()
{
	PrimaryComponentTick.bCanEverTick = true; // byte +0x42 |= 2
	bSubsystemTickEnabled = false;
	HUDDistance = 100.f;
	onscreenAreaEllipseRadii = FVector2D(52.0, 40.0);
	offscreenEdgeEllipseRadii = FVector2D(47.0, 35.0);
	onscreenBaseSize = FVector2D(3.0, 3.0);
	offscreenBaseSize = FVector2D(3.0, 3.0);
	placeOnscreenIndicatorAtTargetWorldPos = false;
	behindHorizontalAngleBiasLimitDegrees = 45.f;
	onscreenIndicatorColor = FLinearColor(1.f, 1.f, 1.f, 1.f);
	offscreenIndicatorColor = FLinearColor(1.f, 0.f, 0.f, 1.f);
	positionSmoothingRate = 15.f;
	offscreenTransitionRate = 4.f;
	offscreenTransitionParam = 0.f;
}

void UHUDIndicatorComponent::BeginPlay()
{
	Super::BeginPlay();
	SetComponentTickEnabled(false);
	if (AActor* Owner = GetOwner())
	{
		if (UWorld* World = Owner->GetWorld())
		{
			if (AAxGameState* GameState = World->GetGameState<AAxGameState>())
			{
				if (UHUDIndicatorManagerComponent* Manager = GameState->HUDIndicatorManagerComponent)
				{
					Manager->Components.Add(this);
				}
			}
		}
	}
	behindHorizontalAngleBiasLimit = FMath::DegreesToRadians(behindHorizontalAngleBiasLimitDegrees);
	if (onscreenIndicatorMaterial)
	{
		onscreenIndicatorMaterialDynamic = UMaterialInstanceDynamic::Create(onscreenIndicatorMaterial, this);
		onscreenIndicatorMaterialDynamic->SetVectorParameterValue(TEXT("Color"), onscreenIndicatorColor);
	}
	if (offscreenIndicatorMaterial)
	{
		offscreenIndicatorMaterialDynamic = UMaterialInstanceDynamic::Create(offscreenIndicatorMaterial, this);
		offscreenIndicatorMaterialDynamic->SetVectorParameterValue(TEXT("Color"), offscreenIndicatorColor);
	}
}

void UHUDIndicatorComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	RemoveOnscreenWidget();
	RemoveOffscreenWidget();
	UnregisterFromHUDIndicatorManager();
}

void UHUDIndicatorComponent::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	Super::OnComponentDestroyed(bDestroyingHierarchy);
	RemoveOnscreenWidget();
	RemoveOffscreenWidget();
	UnregisterFromHUDIndicatorManager();
}

void UHUDIndicatorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!playerRenderer || (!onscreenIndicator && !offscreenIndicator))
	{
		return;
	}

	// Shipping dereferences the owner and the renderer's head unchecked.
	const FVector TargetPos = GetOwner()->GetActorLocation();
	USceneComponent* Head = playerRenderer->head;
	const FVector HeadPos = Head->GetComponentLocation();
	const FVector HeadForward = Head->GetForwardVector();
	const FVector HeadUp = Head->GetUpVector();
	const FVector HeadRight = Head->GetRightVector();

	// Project the target onto the HUD plane HUDDistance in front of the head.
	const FVector PlaneCenter = HeadPos + HeadForward * HUDDistance;
	const FVector ToTarget = TargetPos - HeadPos;
	const FVector TargetDir = ToTarget.GetSafeNormal();
	const float PlaneT = FVector::DotProduct(PlaneCenter - HeadPos, HeadForward) / FVector::DotProduct(TargetDir, HeadForward);
	const FVector PlanePos = HeadPos + TargetDir * PlaneT;
	const FVector PlaneOffset = PlanePos - PlaneCenter;

	float Angle = FMath::Atan2(FVector::DotProduct(PlaneOffset, HeadUp), FVector::DotProduct(PlaneOffset, HeadRight));
	const FVector2D OnscreenEdge(FMath::Cos(Angle) * onscreenAreaEllipseRadii.X, FMath::Sin(Angle) * onscreenAreaEllipseRadii.Y);

	const bool bInFront = FVector::DotProduct(ToTarget, HeadForward) >= 0.0;
	bool bOnscreen;
	if (bInFront && PlaneT != 0.f && PlaneOffset.Size() < OnscreenEdge.Size())
	{
		bOnscreen = true;
		if (offscreenTransitionParam > 0.f)
		{
			offscreenTransitionParam -= DeltaTime * offscreenTransitionRate;
			if (offscreenTransitionParam < 0.f)
			{
				offscreenTransitionParam = 0.f;
			}
		}
		if (onscreenIndicator)
		{
			onscreenIndicator->SetVisibility(true);
			FVector NewPos = placeOnscreenIndicatorAtTargetWorldPos ? TargetPos : PlanePos;
			if (bOnscreenIndicatorShown)
			{
				NewPos = FMath::Lerp(onscreenIndicator->GetComponentLocation(), NewPos, DeltaTime * positionSmoothingRate);
			}
			onscreenIndicator->SetWorldLocation(NewPos);
			bOnscreenIndicatorShown = true;
		}
		if (offscreenIndicator && offscreenTransitionParam <= 0.f)
		{
			offscreenIndicator->SetVisibility(false);
			bOffscreenIndicatorShown = false;
		}
	}
	else
	{
		bOnscreen = false;
		if (offscreenTransitionParam < 1.f)
		{
			offscreenTransitionParam += DeltaTime * offscreenTransitionRate;
			if (offscreenTransitionParam > 1.f)
			{
				offscreenTransitionParam = 1.f;
			}
		}
		if (onscreenIndicator)
		{
			if (placeOnscreenIndicatorAtTargetWorldPos)
			{
				onscreenIndicator->SetVisibility(true);
				onscreenIndicator->SetWorldLocation(TargetPos);
			}
			else
			{
				onscreenIndicator->SetVisibility(false);
				bOnscreenIndicatorShown = false;
			}
		}
	}

	if (offscreenIndicator && offscreenTransitionParam > 0.f)
	{
		if (!bInFront)
		{
			// Target behind the viewer: flip the angle and push it out of the horizontal bias band.
			Angle += UE_PI;
			if (Angle >= UE_PI)
			{
				Angle -= UE_TWO_PI;
			}
			const float BiasLimit = behindHorizontalAngleBiasLimit;
			if (BiasLimit < Angle && Angle < UE_HALF_PI)
			{
				Angle = UE_HALF_PI - BiasLimit;
			}
			else if (UE_HALF_PI < Angle && Angle < BiasLimit + UE_HALF_PI)
			{
				Angle = BiasLimit + UE_HALF_PI;
			}
			else if (-BiasLimit > Angle && Angle > -UE_HALF_PI)
			{
				Angle = BiasLimit - UE_HALF_PI;
			}
			else if (Angle < -UE_HALF_PI)
			{
				Angle = FMath::Min(-UE_HALF_PI - BiasLimit, Angle);
			}
		}

		const FVector EdgePos = PlaneCenter
			+ HeadRight * (FMath::Cos(Angle) * offscreenEdgeEllipseRadii.X)
			+ HeadUp * (FMath::Sin(Angle) * offscreenEdgeEllipseRadii.Y);
		FVector NewPos = FMath::Lerp(EdgePos, FMath::Lerp(EdgePos, TargetPos, 0.5f), 1.f - offscreenTransitionParam);
		if (bOffscreenIndicatorShown && !bOnscreen)
		{
			NewPos = FMath::Lerp(offscreenIndicator->GetComponentLocation(), NewPos, DeltaTime * positionSmoothingRate);
		}
		offscreenIndicator->SetWorldLocation(NewPos);

		FLinearColor Color = offscreenIndicatorColor;
		Color.A *= offscreenTransitionParam;
		offscreenIndicatorMaterialDynamic->SetVectorParameterValue(TEXT("Color"), Color);
		offscreenIndicatorMaterialDynamic->SetScalarParameterValue(TEXT("TauAngle"), Angle * 0.15915494f); // 1 / (2 pi)
		offscreenIndicator->SetVisibility(true);
		bOffscreenIndicatorShown = true;
	}
}

// 0x145404550
bool UHUDIndicatorComponent::UnregisterFromHUDIndicatorManager()
{
	if (AActor* Owner = GetOwner())
	{
		if (UWorld* World = Owner->GetWorld())
		{
			if (AAxGameState* GameState = World->GetGameState<AAxGameState>())
			{
				if (UHUDIndicatorManagerComponent* Manager = GameState->HUDIndicatorManagerComponent)
				{
					Manager->Components.Remove(this);
					return true;
				}
			}
		}
	}
	return false;
}

// native thunk 0x14532be10, impl 0x1453dbbf0
void UHUDIndicatorComponent::AddWidgetsToLocalPlayer()
{
	if (!playerRenderer)
	{
		// 0x1453dbc20: rcx = this, edx = 0, call 0x14391f0e0 = UGameplayStatics::GetPlayerController(WorldContextObject, PlayerIndex)
		AVRPlayerController* PC = Cast<AVRPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
		AVRPawn* Pawn = PC ? Cast<AVRPawn>(PC->GetPawn()) : nullptr;                            // PC +0x2D8
		if (!Pawn)
		{
			return;
		}
		playerRenderer = Pawn->GetRenderer(); // sub_1454ebf90 (read as the GetRenderer impl)
		if (!playerRenderer)
		{
			return;
		}
	}

	RemoveOnscreenWidget();
	USceneComponent* Head = playerRenderer->head;
	if (Head && onscreenIndicatorMaterial)
	{
		onscreenIndicator = CreateIndicator(Head, HUDDistance, onscreenIndicatorMaterialDynamic, onscreenBaseSize);
		bSubsystemTickEnabled = playerRenderer != nullptr;
	}
	if (playerRenderer)
	{
		RemoveOffscreenWidget();
		USceneComponent* OffscreenParent = playerRenderer->head; // +0x388
		if (OffscreenParent && offscreenIndicatorMaterial)
		{
			offscreenIndicator = CreateIndicator(OffscreenParent, HUDDistance, offscreenIndicatorMaterialDynamic, offscreenBaseSize);
			bSubsystemTickEnabled = playerRenderer != nullptr;
		}
	}
}

// native thunk 0x14532ce10, impl 0x1453f3d90
void UHUDIndicatorComponent::RemoveOffscreenWidget()
{
	if (offscreenIndicator)
	{
		offscreenIndicator->DestroyComponent();
		offscreenIndicator = nullptr;
		bOffscreenIndicatorShown = false;
		if (bSubsystemTickEnabled)
		{
			bSubsystemTickEnabled = playerRenderer && onscreenIndicator;
		}
	}
}

// native thunk 0x14532ce30, impl 0x1453f3e00
void UHUDIndicatorComponent::RemoveOnscreenWidget()
{
	if (onscreenIndicator)
	{
		onscreenIndicator->DestroyComponent();
		onscreenIndicator = nullptr;
		bOnscreenIndicatorShown = false;
		if (bSubsystemTickEnabled)
		{
			bSubsystemTickEnabled = playerRenderer && offscreenIndicator;
		}
	}
}

// native thunk 0x14532ce50, impl 0x1453f3f20
void UHUDIndicatorComponent::RemoveWidgetsFromLocalPlayer()
{
	RemoveOnscreenWidget();
	RemoveOffscreenWidget();
}

// native thunk 0x14532d450, impl 0x1453f6230
void UHUDIndicatorComponent::SetupOffscreenWidget()
{
	if (playerRenderer)
	{
		RemoveOffscreenWidget();
		USceneComponent* Head = playerRenderer->head;
		if (Head && offscreenIndicatorMaterial)
		{
			offscreenIndicator = CreateIndicator(Head, HUDDistance, offscreenIndicatorMaterialDynamic, offscreenBaseSize);
			bSubsystemTickEnabled = playerRenderer != nullptr;
		}
	}
}

// native thunk 0x14532d470
void UHUDIndicatorComponent::SetupOnscreenWidget()
{
	if (playerRenderer)
	{
		RemoveOnscreenWidget();
		USceneComponent* Head = playerRenderer->head;
		if (Head && onscreenIndicatorMaterial)
		{
			onscreenIndicator = CreateIndicator(Head, HUDDistance, onscreenIndicatorMaterialDynamic, onscreenBaseSize);
			bSubsystemTickEnabled = playerRenderer != nullptr;
		}
	}
}
