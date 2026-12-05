// @reconstructed
// NOTE: Done: ctor 0x1453893b0, Server_ClientLeaving_Implementation (slot 227, 0x1453bdc80),
// NOTE:   Server_ClientRequestingTicket_Implementation (slot 228, 0x1453bdd30).
// NOTE: Both RPCs reach the ticket manager through ObjectPrefabComp->Gamemode->AttachedSlot->TicketManager, not the
// NOTE:   TicketManager UPROPERTY (+0x2E8); that is what the binary does.
#include "AArenaSignUpActor.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "AVRPawn.h"
#include "UArenaSignUpComponent.h"
#include "UAxTextRenderComponent.h"
#include "ULoadedGameMode.h"
#include "UPrefabComponent.h"

AArenaSignUpActor::AArenaSignUpActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>(TEXT("ObjectPrefabComponent"));
	SetRootComponent(ObjectPrefabComp);

	ArenaSignUpComponent = CreateDefaultSubobject<UArenaSignUpComponent>(TEXT("ArenaSignUpComponent"));
	ArenaSignUpComponent->SetupAttachment(RootComponent);

	DisplayText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("DisplayText"));
	DisplayText->SetMobility(EComponentMobility::Movable);
	DisplayText->SetupAttachment(RootComponent);
}

// native thunk 0x1439495c0, slot 227 0x1453bdc80
void AArenaSignUpActor::Server_ClientLeaving_Implementation(AVRPawn* Pawn)
{
	if (GetWorld() && GetWorld()->GetNetMode() == NM_Client)
	{
		return;
	}
	if (ObjectPrefabComp && ObjectPrefabComp->Gamemode && ObjectPrefabComp->Gamemode->AttachedSlot)
	{
		ATicketManager* Manager = ObjectPrefabComp->Gamemode->AttachedSlot->TicketManager;
		Manager->HandleClearTeam(Pawn, true, false, false, true);
	}
}

// native thunk 0x1453036d0, slot 228 0x1453bdd30
void AArenaSignUpActor::Server_ClientRequestingTicket_Implementation(AVRPawn* Pawn)
{
	if (GetWorld() && GetWorld()->GetNetMode() == NM_Client)
	{
		return;
	}
	if (ObjectPrefabComp && ObjectPrefabComp->Gamemode && ObjectPrefabComp->Gamemode->AttachedSlot)
	{
		ATicketManager* Manager = ObjectPrefabComp->Gamemode->AttachedSlot->TicketManager;
		Manager->GiveTicket(Pawn, false);
	}
}
