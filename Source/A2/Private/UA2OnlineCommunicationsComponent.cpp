// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: StartPushToTalk/StopPushToTalk declarations + TODO bodies by the AVRPlayerController helper.
// NOTE: bin3: ctor, BeginPlay/EndPlay (partial), ReceiveChannelJoinTokens storage, ReceiveVivoxLoginToken, RequestVivoxLoginToken,
// NOTE:   UpdateVivoxPositionalSettings. Real vtable 0x148492b08. The Vivox calls go through UA2VOIPSubsystem (+0x190), whose
// NOTE:   native API is not reconstructed yet: 0x145431f60 (disconnect/logout), 0x1454322c0 (login with token),
// NOTE:   0x145433210 (make login token), 0x145432a40 (make channel join token), 0x14541bd20 (join channel), 0x1454439b0 (start PTT).
// NOTE: Left: TickComponent 0x145445330, ForceVivoxReconnect 0x1454243f0, RequestChannelJoinTokens 0x14543c570 (TODOs inline).
#include "UA2OnlineCommunicationsComponent.h"
#include "UA2VOIPSubsystem.h"
#include "GameFramework/Actor.h"
#include "Engine/GameInstance.h"

// 0x14540dc20
UA2OnlineCommunicationsComponent::UA2OnlineCommunicationsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	DrawDebug = false;
	SetIsReplicatedByDefault(true);
}

// 0x145418580
void UA2OnlineCommunicationsComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	VOIPSubsystem = Owner->GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>();

	USceneComponent* Root = Owner->GetRootComponent();
	LastOwnerLocation = Root ? Root->GetComponentLocation() : FVector::ZeroVector;
	LastOwnerForward = Root ? Root->GetForwardVector() : FVector::ForwardVector;
	LastOwnerUp = Root ? Root->GetUpVector() : FVector::UpVector;

	// TODO(ida 0x145405b60): VOIPSubsystemDelegateHandle = VOIPSubsystem-><native multicast at +0x70>.AddUObject(this, <0x145437d20>);
	// TODO(ida 0x145418580): if Owner is an AVRPlayerController (flag byte +0x328 bit1 and vt+0x7A8 IsLocalController()), and
	//   IConsoleManager::Get() vt+0xF8 (lookup) fails, ConsoleVariableSinkHandle = IConsoleManager::Get() vt+0x98 registration
	//   with a UObject delegate to this (strings pooled; resolve with pedis wstr).
}

// 0x145421f70
void UA2OnlineCommunicationsComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// TODO(ida 0x145431f60): VOIPSubsystem-><disconnect>();
	// TODO(ida 0x140fed760): if (VOIPSubsystemDelegateHandle.IsValid()) VOIPSubsystem-><native multicast at +0x70>.Remove(VOIPSubsystemDelegateHandle);
	// TODO(ida 0x145421f70): IConsoleManager::Get() vt+0xB0 (ConsoleVariableSinkHandle, true) unregister.
}

// 0x145445330
void UA2OnlineCommunicationsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// TODO(ida 0x145445330): positional Vivox update (owner/spectator camera transform vs LastOwner*, debug draw when DrawDebug).
}

// native thunk 0x14401eba0
void UA2OnlineCommunicationsComponent::ForceVivoxReconnect_Implementation()
{
	// slot 149, 0x1454243f0
	if (VOIPSubsystem != nullptr)
	{
		bUnknown128 = false;
		// TODO(ida 0x145431f60): VOIPSubsystem-><disconnect>();
		// TODO(ida 0x1454243f0): rebuilds a string from UA2AuthSubsystem (0x1453d0070) +0x120 plus a pooled literal and
		//   passes it to the RequestVivoxLoginToken RPC (server).
	}
}

// native thunk 0x1452efa40
void UA2OnlineCommunicationsComponent::ReceiveChannelJoinTokens_Implementation(const FString& spatialJoinToken, const FString& spatialChannelId, const FString& pTTJoinToken, const FString& pTTChannelId, const FString& echoJoinToken, const FString& echoChannelId)
{
	// slot 151, 0x14543a690
	ChannelIds[0] = spatialChannelId;
	ChannelIds[1] = echoChannelId;
	ChannelIds[2] = pTTChannelId;
	JoinTokens[0] = spatialJoinToken;
	JoinTokens[1] = echoJoinToken;
	JoinTokens[2] = pTTJoinToken;
	// TODO(ida 0x14543a690): Index = <0x141111e50(0x1410ba460(), L"...")> (selects which channel to join);
	//   VOIPSubsystem-><JoinChannel 0x14541bd20>(ChannelIds[Index], JoinTokens[Index], true);
}

// native thunk 0x1452efca0
void UA2OnlineCommunicationsComponent::ReceiveVivoxLoginToken_Implementation(const FString& LoginToken)
{
	// slot 154, 0x14543b8a0
	if (!bLoginTokenReceived)
	{
		bLoginTokenReceived = true;
		// TODO(ida 0x1453ce3f0): LoginStateChangedHandle = VOIPSubsystem-><native multicast at +0x58>.AddUObject(this, <0x145437d80>);
		// TODO(ida 0x1454322c0): VOIPSubsystem-><Login>(LoginToken);
	}
}

// native thunk 0x1452efd40
void UA2OnlineCommunicationsComponent::RequestChannelJoinTokens_Implementation(const FString& AccountId)
{
	// slot 153, 0x14543c570: three VOIPSubsystem join tokens (0x145432a40(AccountId, ChannelName)) for the spatial, echo and PTT
	// channels, each logged at Warning in the VOIP log category, then the ReceiveChannelJoinTokens client RPC.
	// TODO(ida 0x14543c570): channel names are pooled literals; resolve them before reconstructing.
}

bool UA2OnlineCommunicationsComponent::RequestChannelJoinTokens_Validate(const FString& AccountId)
{
	return true;
}

// native thunk 0x1452efe00
void UA2OnlineCommunicationsComponent::RequestVivoxLoginToken_Implementation(const FString& AccountId)
{
	// slot 156, 0x14543c7b0
	// TODO(ida 0x145433210): const FString LoginToken = VOIPSubsystem-><MakeLoginToken>(AccountId);
	// ReceiveVivoxLoginToken(LoginToken);
}

bool UA2OnlineCommunicationsComponent::RequestVivoxLoginToken_Validate(const FString& AccountId)
{
	return true;
}

// native thunk 0x1452f0550
void UA2OnlineCommunicationsComponent::UpdateVivoxPositionalSettings_Implementation(const int32 AudibleDistnace, const int32 ConversationDistance, const double FadeIntenisty, const int32 FadeModel)
{
	// slot 150, 0x14544bc30
	VOIPSubsystem->AudibleDistance = AudibleDistnace;
	VOIPSubsystem->AudioFadeIntensityByDistance = FadeIntenisty;
	VOIPSubsystem->ConversationalDistance = ConversationDistance;
	// TODO(ida 0x14544bc30): VOIPSubsystem +0xE8 (fade model, non-reflected) = FadeModel; then 0x140fda4b0(VOIPSubsystem + 0x88).
	(void)FadeModel;
}

// shipping 0x1454438a0
void UA2OnlineCommunicationsComponent::StartPushToTalk(const FInputActionValue& Value)
{
	// TODO(ida 0x1454438a0): if (<native Vivox client at +0x190>) {
	//   if (Cast<AVRPlayerController>(<owner at +0x98>) && 0x145511460(owner, FString(...)) ) 0x1454439b0(<+0x190>);   // transmit to the owner's channel
	//   if (<game-instance subsystem 0x1453cf6c0(GEngine world ctx)>) { query FName("global_voip") via 0x145370290; if found and enabled, 0x1454439b0(<+0x190>); } }
}

// shipping 0x1454221b0
void UA2OnlineCommunicationsComponent::StopPushToTalk(const FInputActionValue& Value)
{
	// TODO(ida 0x1454221b0): if the native Vivox client at +0x190 is logged in (+0x148 == 1) and its login session (+0x160, vt+0x30) and channel session (+0x110, vt+0x20)
	//   are both in state 2 (connected): clear +0x120, stop audio transmission (vt calls +0x28/+0x48 with false) and set the transmission mode to none (+0xE8).
}
