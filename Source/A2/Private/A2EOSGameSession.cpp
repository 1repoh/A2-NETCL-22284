// @reconstructed
// NOTE: Done: whole shipping class. Vtable 0x14847a488 vs AGameSession differs only in slots 0/114/115/228/231/233/235/238.
// NOTE:   EndPlay / RegisterPlayer / NotifyLogout / UnregisterPlayer are single "jmp <AGameSession impl>" thunks = Super-only overrides
// NOTE:   (the EOS session code in A2EOSGameSession.cpp is compiled out of this build). ProcessAutoLogin = shared "return 1" body;
// NOTE:   PostLogin = shared empty body (no Super call).
// NOTE: No entitlement / purchase / ownership check exists anywhere in this class in the shipping binary.
// NOTE: Ctor 0x1452e1910 also zeroes non-reflected +0x2C4 (int32), +0x2C8 (bool), +0x2D0..+0x2FF (0x30 bytes); nothing in the build
// NOTE:   reads them, so they are not declared. MaxNumberOfPlayersInSession default 75 (Config may override).
// NOTE: Log: "Set max players to %i" A2EOSGameSession.cpp:425, category LogA2Session (Log verbosity).
#include "A2EOSGameSession.h"
#include "GameFramework/PlayerController.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2Session, Log, All);

A2EOSGameSession::A2EOSGameSession()
{
	MaxNumberOfPlayersInSession = 75;
}

void A2EOSGameSession::BeginPlay()
{
	Super::BeginPlay();
	MaxPlayers = MaxNumberOfPlayersInSession; // AGameSession +0x29C
	UE_LOG(LogA2Session, Log, TEXT("Set max players to %i"), MaxPlayers);
}

void A2EOSGameSession::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

bool A2EOSGameSession::ProcessAutoLogin()
{
	return true;
}

void A2EOSGameSession::RegisterPlayer(APlayerController* NewPlayer, const FUniqueNetIdRepl& UniqueId, bool bWasFromInvite)
{
	Super::RegisterPlayer(NewPlayer, UniqueId, bWasFromInvite);
}

void A2EOSGameSession::PostLogin(APlayerController* NewPlayer)
{
}

void A2EOSGameSession::NotifyLogout(FName InSessionName, const FUniqueNetIdRepl& UniqueId)
{
	Super::NotifyLogout(InSessionName, UniqueId);
}

void A2EOSGameSession::UnregisterPlayer(FName InSessionName, const FUniqueNetIdRepl& UniqueId)
{
	Super::UnregisterPlayer(InSessionName, UniqueId);
}
