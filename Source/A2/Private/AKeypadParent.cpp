// @reconstructed
// NOTE: done: CreateKeypad (0x14541f270), CreateTemplateIP (0x145420500), HandleButtonPressed (0x1454286b0).
// NOTE: Debug IP keypad: 12 keys "1".."9", ".", "0", "<-" in a 3-wide grid (25 units + 2 spacing) plus an ENTER key; ENTER appends
// NOTE: ":7777" when no port was typed and calls UA2SessionSubsystem::DirectConnectToServerByIPAndPort. CreateTemplateIP spawns
// NOTE: 4 preset-address buttons. Each button's OnLocalButtonPressedNative (+0x2C0) is bound to HandleButtonPressed.
// NOTE: The button text is placed at (Extent.X*2+1 + RelLoc.X, RelLoc.Y + Extent.Y, RelLoc.Z + Extent.Z), using the button mesh bounds.
// NOTE: ctor 0x14540b290 (RootComp + the "Enter Server IP" text) and BeginPlay 0x145416c60 (CreateKeypad, CreateTemplateIP).
// NOTE: the attachment rules global dword_149A072B4 is FAttachmentTransformRules::KeepRelativeTransform (verified, see KeypadAttachRules).
#include "AKeypadParent.h"
#include "AKeypadButton.h"
#include "UAxTextRenderComponent.h"
#include "UA2SessionSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"

namespace
{
	// dword_149A072B4 = FAttachmentTransformRules::KeepRelativeTransform: an all-zero (.bss, {KeepRelative x3, bWeld false})
	// 4-byte object that nothing writes (pedis refs: only reads/leas, ~30 engine sites). Its .data siblings decode as
	// KeepWorldTransform 0x149543bb0 (01 01 01 00) and SnapToTargetNotIncludingScale 0x149543bb4 (02 02 01 00).
	const FAttachmentTransformRules& KeypadAttachRules()
	{
		return FAttachmentTransformRules::KeepRelativeTransform;
	}

	// Places the button label just in front of the button mesh (inlined three times in shipping).
	void PlaceButtonText(AKeypadButton* Button)
	{
		UTextRenderComponent* Text = Button->buttonText;
		const FVector Extent = Button->buttonMesh->Bounds.BoxExtent;
		const FVector RelLoc = Text->GetRelativeLocation();
		Text->SetRelativeLocation(FVector(Extent.X * 2.0 + 1.0 + RelLoc.X, RelLoc.Y + Extent.Y, RelLoc.Z + Extent.Z));
	}
}

// native thunk 0x14532c090, impl 0x14541f270
// 0x14540b290
AKeypadParent::AKeypadParent()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));
	ipTextRender = CreateDefaultSubobject<UTextRenderComponent>(TEXT("ip_text")); // +0x298
	ipTextRender->SetupAttachment(RootComponent);
	ipTextRender->SetText(FText::FromString(TEXT("Enter Server IP"))); // 0x14588e450
	ipTextRender->SetHorizontalAlignment(EHTA_Center);
	ipTextRender->SetVerticalAlignment(EVRTA_TextCenter);
	// relative location (0, -25, 50), keeping the current relative rotation (0x14584f950)
	ipTextRender->SetRelativeLocationAndRotation(FVector(0.0, -25.0, 50.0), ipTextRender->GetRelativeRotation());
	ipTextRender->SetRelativeScale3D(FVector(1.0, 1.0, 1.0));
}

// slot 114, 0x145416c60
void AKeypadParent::BeginPlay()
{
	Super::BeginPlay();
	CreateKeypad();
	CreateTemplateIP();
}

void AKeypadParent::CreateKeypad()
{
	TArray<FString> Labels = { TEXT("1"), TEXT("2"), TEXT("3"), TEXT("4"), TEXT("5"), TEXT("6"), TEXT("7"), TEXT("8"), TEXT("9"), TEXT("."), TEXT("0"), TEXT("<-") };

	int32 Row = 0;
	float Col = 0.f;
	for (uint32 Index = 0; Index < 12; ++Index)
	{
		const uint32 ColIndex = Index % 3;
		if (Index % 3 == 0 && Index != 0)
		{
			++Row;
		}
		Col = (float)ColIndex;
		const FVector SpawnLocation(0.0, (float)ColIndex * -25.f - ((double)ColIndex + (double)ColIndex), (float)Row * -25.f - ((double)Row + (double)Row));
		FActorSpawnParameters SpawnParams;
		AKeypadButton* Button = GetWorld()->SpawnActor<AKeypadButton>(AKeypadButton::StaticClass(), SpawnLocation, FRotator::ZeroRotator, SpawnParams);
		Keys.Add(Button);
		Button->SetOwner(this);
		Button->buttonMesh->SetStaticMesh(buttonBaseMesh);
		Button->AttachToComponent(RootComponent, KeypadAttachRules(), NAME_None);
		Button->OnMaterial = OnMaterial;
		Button->buttonMesh->SetMaterial(0, Button->OffMaterial);
		if (Button->buttonText)
		{
			Button->ButtonTextString = Labels[Index];
			Button->buttonText->SetText(FText::FromString(Labels[Index]));
		}
		if (Button->buttonMesh)
		{
			PlaceButtonText(Button);
		}
		Button->OnLocalButtonPressedNative.BindUFunction(this, FName("HandleButtonPressed"));
	}

	// ENTER key, below the grid.
	const FVector EnterLocation(0.0, -2.0 - (float)(Col * 25.f), (double)(Row + 1) * -2.0 - (float)((float)(Row + 1) * 25.f));
	FActorSpawnParameters SpawnParams;
	AKeypadButton* Enter = GetWorld()->SpawnActor<AKeypadButton>(AKeypadButton::StaticClass(), EnterLocation, FRotator::ZeroRotator, SpawnParams);
	Keys.Add(Enter);
	Enter->SetOwner(this);
	Enter->AttachToComponent(RootComponent, KeypadAttachRules(), NAME_None);
	Enter->buttonMesh->SetStaticMesh(buttonBaseMesh);
	Enter->buttonMesh->SetRelativeScale3D(FVector(0.25, 0.75, 0.25));
	Enter->OnMaterial = OnMaterial;
	Enter->buttonMesh->SetMaterial(0, Enter->OffMaterial);
	{
		UTextRenderComponent* Text = Enter->buttonText;
		const FVector RelLoc = Text->GetRelativeLocation();
		Text->SetRelativeLocation(FVector(RelLoc.X, RelLoc.Y * 3.0, RelLoc.Z));
	}
	const FString EnterLabel(TEXT("ENTER"));
	if (Enter->buttonText)
	{
		Enter->ButtonTextString = EnterLabel;
		Enter->buttonText->SetText(FText::FromString(EnterLabel));
	}
	Enter->OnLocalButtonPressedNative.BindUFunction(this, FName("HandleButtonPressed"));
	if (Enter->buttonMesh)
	{
		PlaceButtonText(Enter);
	}
}

// native thunk 0x14532c0b0, impl 0x145420500
void AKeypadParent::CreateTemplateIP()
{
	TArray<FString> Addresses = { TEXT("127.0.0.1:7777"), TEXT("97.99.194.243:7777"), TEXT("72.213.139.123:7777"), TEXT("76.121.98.84:7777") };

	int32 Index = 0;
	for (const FString& Address : Addresses)
	{
		const FString Label = Address;
		FActorSpawnParameters SpawnParams;
		const FVector SpawnLocation(0.0, -158.0, (double)Index * -2.0 - (float)((float)Index * 25.f));
		AKeypadButton* Button = GetWorld()->SpawnActor<AKeypadButton>(AKeypadButton::StaticClass(), SpawnLocation, FRotator::ZeroRotator, SpawnParams);
		Button->buttonMesh->SetRelativeScale3D(FVector(0.25, 0.75, 0.25));
		Keys.Add(Button);
		Button->SetOwner(this);
		Button->AttachToComponent(RootComponent, KeypadAttachRules(), NAME_None);
		Button->buttonMesh->SetStaticMesh(buttonBaseMesh);
		{
			UTextRenderComponent* Text = Button->buttonText;
			const FVector RelLoc = Text->GetRelativeLocation();
			Text->SetRelativeLocation(FVector(RelLoc.X, RelLoc.Y * 3.0, RelLoc.Z));
		}
		Button->buttonText->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.3f));
		if (Button->buttonMesh)
		{
			PlaceButtonText(Button);
		}
		if (Button->buttonText)
		{
			Button->ButtonTextString = Label;
			Button->buttonText->SetText(FText::FromString(Label));
		}
		Button->OnMaterial = OnMaterial;
		Button->buttonMesh->SetMaterial(0, Button->OffMaterial);
		Button->OnLocalButtonPressedNative.BindUFunction(this, FName("HandleButtonPressed"));
		++Index;
	}
}

// native thunk 0x14532c1c0, impl 0x1454286b0
void AKeypadParent::HandleButtonPressed(const FString& buttonValue)
{
	if (buttonValue == FString("<-"))
	{
		if (EnteredIP.IsEmpty())
		{
			return;
		}
		EnteredIP = EnteredIP.LeftChop(1);
	}
	else if (buttonValue == FString("ENTER"))
	{
		if (EnteredIP.Find(FString(TEXT(":")), ESearchCase::IgnoreCase, ESearchDir::FromStart, -1) == INDEX_NONE)
		{
			EnteredIP.Append(TEXT(":7777"), 5);
		}
		GetGameInstance()->GetSubsystem<UA2SessionSubsystem>()->DirectConnectToServerByIPAndPort(FString(EnteredIP));
	}
	else if (EnteredIP.Len() <= 18)
	{
		EnteredIP += buttonValue;
	}

	ipTextRender->SetText(FText::FromString(EnteredIP));
}
