// @reconstructed
// NOTE: Done: BeginPlay (UFUNCTION + AActor slot 114, 0x1454a1640), HandleButtonPressed (0x145350fa0 thunk).
// NOTE: Left: RefreshDeviceButtons (0x1454bdb40, size 0x1092): rebuilds one AKeypadButton per VOIP input/output device
// NOTE:   (same spawn/attach/scale pattern as the Refresh button, 3 SpawnActor sites, binds HandleButtonPressed) - Vivox device lists, TODO(vivox).
// NOTE:   The UA2VOIPSubsystem device helpers used by HandleButtonPressed are not declared on UA2VOIPSubsystem:
// NOTE:   0x145424b90 / 0x145427560 = input / output device info via the IVoiceChat at +0x158 (vfuncs +0x28 / +0x30),
// NOTE:   0x1454404e0 / 0x145440e60 = select input / output device by name.
// NOTE: Findings: 0x1454934a0 = UGameInstance::GetSubsystem<UA2VOIPSubsystem>; 0x1437f0be0 = SetRelativeScale3D;
// NOTE:   0x1437ef950 = SetRelativeLocationAndRotation (used with the unchanged rotation, i.e. SetRelativeLocation);
// NOTE:   0x145405d50 = TDelegate::BindUFunction.
#include "AVOIPAudioSwitcher.h"
#include "AKeypadButton.h"
#include "UA2VOIPSubsystem.h"
#include "UAxTextRenderComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

// native thunk 0x14534d8e0, impl 0x1454a1640
void AVOIPAudioSwitcher::BeginPlay()
{
	Super::BeginPlay();

	GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>()->worldSwitcher = this;

	FActorSpawnParameters SpawnParams;
	const FVector SpawnLocation = FVector::ZeroVector;
	const FRotator SpawnRotation = FRotator::ZeroRotator;
	AKeypadButton* Button = GetWorld()->SpawnActor<AKeypadButton>(AKeypadButton::StaticClass(), SpawnLocation, SpawnRotation, SpawnParams);

	Button->buttonMesh->SetRelativeScale3D(FVector(0.25, 0.75, 0.25));
	Button->SetOwner(this);
	Button->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);
	Button->buttonMesh->SetStaticMesh(buttonBaseMesh);

	{
		UAxTextRenderComponent* Text = Button->buttonText;
		const FVector Loc = Text->GetRelativeLocation();
		Text->SetRelativeLocation(FVector(Loc.X, Loc.Y * 3.0, Loc.Z));
	}
	Button->buttonText->SetRelativeScale3D(FVector(0.300000011920929, 0.300000011920929, 0.300000011920929));

	if (UStaticMeshComponent* Mesh = Button->buttonMesh)
	{
		UAxTextRenderComponent* Text = Button->buttonText;
		const FVector Extent = Mesh->Bounds.BoxExtent;
		const FVector Loc = Text->GetRelativeLocation();
		Text->SetRelativeLocation(FVector(Loc.X + Extent.X * 2.0 + 1.0, Loc.Y + Extent.Y, Loc.Z + Extent.Z));
	}

	Button->SetButtonText(FString(TEXT("Refresh")));
	Button->SetButtonColor(OnMaterial);
	Button->OnLocalButtonPressedNative.BindUFunction(this, FName(TEXT("HandleButtonPressed")));

	RefreshDeviceButtons();
}

// native thunk 0x145350fa0
void AVOIPAudioSwitcher::HandleButtonPressed(const FString& buttonVal)
{
	if (FCString::Stricmp(*buttonVal, TEXT("Refresh")) == 0)
	{
		RefreshDeviceButtons();
	}
	UA2VOIPSubsystem* VOIPSubsystem = GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>();
	(void)VOIPSubsystem;
	// TODO(vivox): 0x145424b90 / 0x145427560 / 0x1454404e0 / 0x145440e60 go through the VivoxCore IClient at subsystem +0x158
	// (AudioInputDevices / AudioOutputDevices, vfuncs +0x28 / +0x30, the same object Login 0x1454322c0 uses). Shipping: VOIPSubsystem reads the current input and output
	//   device info, then selects buttonVal as the input device and as the output device. Not declared on UA2VOIPSubsystem.
}

// shipping 0x1454bdb40
void AVOIPAudioSwitcher::RefreshDeviceButtons()
{
	// TODO(vivox 0x1454bdb40) (0x1092 bytes): shipping destroys the previous device buttons and spawns one AKeypadButton per device of the VivoxCore IClient's
	// AudioInputDevices / AudioOutputDevices lists (subsystem +0x158; SetButtonText(device name), SetButtonColor, BindUFunction
	// "HandleButtonPressed").
}

// ctor 0x145496d80 (shipping; AActor() first)
AVOIPAudioSwitcher::AVOIPAudioSwitcher()
{
	PrimaryActorTick.bCanEverTick = true; // byte +0x3A |= 2
	// +0x298 / +0x2A0 zeroed (non-reflected, no member)
}
