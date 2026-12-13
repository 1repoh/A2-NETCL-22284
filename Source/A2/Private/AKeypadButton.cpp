// @reconstructed
// NOTE: Done: all 8 native UFUNCTIONs (GetButtonState 0x145424950, GetButtonText 0x145424960, GetCallbackText 0x144fb0590,
// NOTE: OnOverlapBegin 0x145436690, OnOverlapEnd 0x145436b20, SetButtonColor 0x14543fe30, SetButtonText 0x14543fe60,
// NOTE: SetCallbackText 0x14543fec0).
// NOTE: Done (bin1b 2026-12-05): ctor 0x14540aeb0, BeginPlay (slot 114, 0x145416c10), Tick (slot 158, 0x145445130).
// NOTE: Batch-renderer registration 0x14547bbb0: the AAxGameState (World +0x160) BatchRenderingManagerComponent (+0x338)
// NOTE:   finds or creates the renderer (0x1454654a0) and calls its RegisterRenderable (slot 87). +0x318 int 250 is ctor-only.
// NOTE: Findings: 0x1437f3400 = USceneComponent::SetWorldScale3D; 0x1437a66a0 = UPrimitiveComponent::SetCullDistance;
// NOTE:   0x14383aab0/0x1438387f0/0x14383af70 = UTextRenderComponent SetTextRenderColor/SetHorizontalAlignment/SetVerticalAlignment.
// NOTE: Native delegates: +0x2B0 / +0x2C0 are TDelegate<void(FString)>. AKeypadParent binds +0x2C0 to UFUNCTION HandleButtonPressed.
// NOTE: Names OnButtonPressedNative / OnLocalButtonPressedNative are guesses.
// NOTE: Uncertain: the second (local) branch checks OtherActor's local role in {AutonomousProxy, Authority}.
#include "AKeypadButton.h"
#include "UAxBatchRenderer.h"
#include "UAxBatchRenderingManagerComponent.h"
#include "AAxGameState.h"
#include "Components/PrimitiveComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/Material.h"
#include "UAxTextRenderComponent.h"
#include "Engine/World.h"
#include "Components/SceneComponent.h"

// shipping 0x14540aeb0
AKeypadButton::AKeypadButton()
{
	UnknownInt318 = 250;
	ButtonCullDistance = 3000.f;
	ButtonTextString = TEXT("Default");
	PrimaryActorTick.bCanEverTick = true;

	buttonRoot = CreateDefaultSubobject<USceneComponent>(TEXT("keypadParent"));
	SetRootComponent(buttonRoot);
	buttonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("keypadButtonMesh"));
	buttonText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("buttonText"));
	buttonMesh->SetupAttachment(RootComponent);
	buttonText->SetupAttachment(buttonMesh);
	buttonText->SetTextRenderColor(FColor(0, 0, 0, 255));
	buttonText->SetHorizontalAlignment(EHTA_Center);
	buttonText->SetVerticalAlignment(EVRTA_TextCenter);
	buttonText->SetWorldScale3D(FVector(0.75, 0.75, 0.75));
	OffMaterial = buttonMesh->GetMaterial(0);
	buttonMesh->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), true);
	buttonMesh->OnComponentBeginOverlap.AddUniqueDynamic(this, &AKeypadButton::OnOverlapBegin);
	buttonMesh->OnComponentEndOverlap.AddUniqueDynamic(this, &AKeypadButton::OnOverlapEnd);
	ButtonState = static_cast<EAxKeypadButtonState::Type>(0);
}

// slot 114, shipping 0x145416c10
void AKeypadButton::BeginPlay()
{
	Super::BeginPlay();
	if (buttonMesh)
	{
		buttonMesh->SetCullDistance(ButtonCullDistance);
	}
	if (buttonText)
	{
		buttonText->SetCullDistance(ButtonCullDistance);
	}
}

// slot 158, shipping 0x145445130
void AKeypadButton::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bRegisteredWithBatchRenderer && bShouldRegisterWithBatchRenderer)
	{
		return;
	}
	if (!bRegisteredWithBatchRenderer && bShouldRegisterWithBatchRenderer)
	{
		bRegisteredWithBatchRenderer = RegisterWithBatchRenderer(); // 0x14547bbb0
	}
	SetActorTickEnabled(false);
}

// native thunk 0x14532c0d0
// impl 0x145424950
TEnumAsByte<EAxKeypadButtonState::Type> AKeypadButton::GetButtonState() const
{
	return ButtonState;
}

// native thunk 0x14532c110
// impl 0x145424960
FString AKeypadButton::GetButtonText() const
{
	return ButtonTextString;
}

// native thunk 0x14532c150
// impl 0x144fb0590
FString AKeypadButton::GetCallbackText() const
{
	return CallbackText;
}

// native thunk 0x14532c420
// impl 0x145436690
void AKeypadButton::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherComp->ComponentTags.Contains(FName("UICollision")))
	{
		return;
	}
	if (GetWorld()->TimeSeconds - LastPressTime < 0.2f || !OverlappedComp)
	{
		return;
	}
	LastPressTime = GetWorld()->TimeSeconds;
	const FString PressedValue = CallbackText.Len() > 0 ? CallbackText : ButtonTextString;

	OverlappedComp->SetMaterial(0, OnMaterial);
	ButtonState = EAxKeypadButtonState::On;

	if (OnButtonPressedNative.IsBound())
	{
		OnButtonPressedNative.Execute(PressedValue);
		OnButtonBlueprintPressEvent.Broadcast(PressedValue);
	}

	const ENetRole OtherRole = OtherActor->GetLocalRole();
	if (OtherRole == ROLE_AutonomousProxy || OtherRole == ROLE_Authority)
	{
		OnLocalButtonPressedNative.ExecuteIfBound(PressedValue);
		OnLocalBlueprintButtonPressEvent.Broadcast(PressedValue);
	}
}

// native thunk 0x14532c9b0
// impl 0x145436b20
void AKeypadButton::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherComp->ComponentTags.Contains(FName("UICollision")))
	{
		return;
	}
	if (OverlappedComp)
	{
		OverlappedComp->SetMaterial(0, OffMaterial);
		ButtonState = EAxKeypadButtonState::Off;
	}
}

// native thunk 0x14532ce70
// impl 0x14543fe30
void AKeypadButton::SetButtonColor(UMaterial* onMat)
{
	OnMaterial = onMat;
	buttonMesh->SetMaterial(0, OffMaterial);
}

// native thunk 0x14532cf00
// impl 0x14543fe60
void AKeypadButton::SetButtonText(const FString& text)
{
	if (buttonText)
	{
		ButtonTextString = text;
		buttonText->SetText(FText::FromString(text));
	}
}

// native thunk 0x14532cfa0
// impl 0x14543fec0
void AKeypadButton::SetCallbackText(const FString& text)
{
	CallbackText = text;
}

// 0x14547bbb0
bool AKeypadButton::RegisterWithBatchRenderer()
{
	UWorld* World = GetWorld();
	AAxGameState* GameState = World != nullptr ? Cast<AAxGameState>(World->GetGameState()) : nullptr; // 0x1453ea5d0
	UAxBatchRenderingManagerComponent* Manager = GameState != nullptr ? GameState->BatchRenderingManagerComponent.Get() : nullptr; // 0x1430085d0
	UAxBatchRenderer* Renderer = Manager != nullptr ? Manager->FindOrCreateRenderer(this) : nullptr; // 0x1454654a0
	return Renderer != nullptr && Renderer->RegisterRenderable(this); // slot 87
}
