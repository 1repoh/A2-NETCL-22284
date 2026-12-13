// @reconstructed
// NOTE: PURCHASE / IAP CODE. Reconstructed only as far as it can be done faithfully. Nothing here reports success without the
// NOTE:   real online call; every online flow is a precise NOTE that does nothing (no delegate broadcast, no fake inventory).
// NOTE: Done: GetSubsystem (impl 0x1454284f0). Initialize documents the five console commands (not registered, see there).
// NOTE: Blocker for the rest: the flows go through IOnlineSubsystem::Get("MOTHERSHIP") (custom OSS plugin, not in this project)
// NOTE:   and the OnlineSubsystem module (not in A2's deps; needs Theo + extra_module_deps.json). The shipping code then casts the
// NOTE:   purchase interface to the Mothership-specific purchase class, so the plugin headers are required.
// NOTE: Shared flow of StartLoadingStore (0x1454434d0) / StartLoadingPlayerInventory (0x145442f30) / RefreshIAP (0x14543bb90) /
// NOTE:   StartClientPurchase (0x145442360):
// NOTE:   OSS = IOnlineSubsystem::Get("MOTHERSHIP")            fail -> Warning "Could not get Mothership subsystem--is there something off with initialization?"
// NOTE:   Store = OSS->GetStoreV2Interface() (vt+0x90)          fail -> "Could not get Mothership store subsystem--..."
// NOTE:   Purchase = OSS->GetPurchaseInterface() (vt+0x98)     fail -> "Could not get Mothership purchase subsystem--..."; failed cast -> "Could not cast to Mothership purchase subsystem--..."
// NOTE:   Identity = OSS->GetIdentityInterface() (vt+0x80)     fail -> "Could not get Mothership identity subsystem--..." / "Could not get Mothership Identity subsystem --..."
// NOTE:   UserId = Identity->GetUniquePlayerId(0)              fail -> "Could not get User at index 0, have you logged in?"
// NOTE:   Failures broadcast (false, ..., "Mothership Lifecycle Error" / "Mothership Lifecycle Error!") through the native delegate
// NOTE:   (0x1454195a0) and the BlueprintAssignable one (0x145302e90); inventory load writes both at +0x68 / +0x58.
// NOTE:   StartLoadingStore failure path: Log "Tried to get the store but we weren't logged in or something else broke bad" (line 159).
// NOTE:   StartClientPurchase: offer looked up by display name (fail: "Could not find specified OfferDisplayName, purchase did not
// NOTE:   continue", error "Bad Parameters"), then by OfferId ("Could not find specified Offer, purchase did not continue"); external
// NOTE:   offers are routed by ecosystem "RIFT"/"QUEST" (else "Tried to purchase an external offer for an ecosystem we don't currently
// NOTE:   support %s"); then Purchase->Checkout via the Mothership purchase class.
// NOTE: GetOfferByDisplayName (0x1454261a0, 0x1102 bytes) / GetOfferDisplayNames (0x1454272b0) read the cached offer map filled by
// NOTE:   the store query callback (non-reflected TMaps at +0xF0 / +0x140 per ctor 0x145302100); left with the rest (Mothership).
// NOTE: All log lines are A2\Source\A2\Private\Online\A2StoreSubsystem.cpp; category resolved only by address (0x149C5CA90).
#include "UA2StoreSubsystem.h"
#include "UA2GameInstance.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"

void UA2StoreSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// NOTE (0x14542f800, needs the MOTHERSHIP OSS): shipping binds each command to a member handler (FConsoleCommandDelegate / WithArgs) and also wires
	// the Mothership store/purchase delegates (0x145405e10 / 0x145405eb0 / 0x14138bc80). The handlers are not reconstructed, so the
	// commands are not registered here to avoid exposing no-op commands:
	//   a2.FetchStore        "Fetch the in game store for this client user"
	//   a2.DisplayStore      "Log the store"
	//   a2.RefreshIAP        "Test Refresh IAP api"
	//   a2.GetUserInventory  "Get the user's Mothership inventory"
	//   a2.PurchaseOffer     "Purchase offer (offer display name, Offer ID)"
}

// native thunk 0x1453037b0, impl 0x1454261a0
int32 UA2StoreSubsystem::GetOfferByDisplayName(const FString& DisplayName, TArray<FA2OnlineStoreMothershipOffer>& OutOffers) const
{
	// NOTE (0x1454261a0, needs the MOTHERSHIP OSS): shipping fills OutOffers from the cached Mothership offers matching DisplayName and
	// returns the count. The cache is only filled by the Mothership store query callback (offer type from the Mothership plugin, not
	// available), so it is always empty here and the result is 0.
	return 0;
}

// native thunk 0x145303950, impl 0x1454272b0
int32 UA2StoreSubsystem::GetOfferDisplayNames(TArray<FString>& OutOfferDisplayNames) const
{
	// NOTE (0x1454272b0, needs the MOTHERSHIP OSS): appends each cached offer's display name and returns the count; the cache is
	// never filled without the Mothership plugin (see GetOfferByDisplayName), so nothing is appended.
	return 0;
}

// native thunk 0x145303a90, impl 0x1454284f0
UA2StoreSubsystem* UA2StoreSubsystem::GetSubsystem(const UWorld* Context)
{
	if (Context == nullptr)
	{
		return nullptr;
	}
	UA2GameInstance* GameInstance = Cast<UA2GameInstance>(Context->GetGameInstance());
	return GameInstance != nullptr ? GameInstance->GetSubsystem<UA2StoreSubsystem>() : nullptr;
}

// native thunk 0x145304560, impl 0x14543bb90
void UA2StoreSubsystem::RefreshIAP()
{
	// NOTE (0x14543bb90): Mothership purchase refresh (see the file NOTE). Not implementable: requires the MOTHERSHIP online subsystem plugin, which is not part of
	// the project (no headers, no module); nothing is faked.
}

// native thunk 0x145304a00, impl 0x145442360
void UA2StoreSubsystem::StartClientPurchase(const FString& OfferDisplayName, const FString& OfferId)
{
	// NOTE (0x145442360): offer lookup + Mothership checkout (see the file NOTE). Not implementable: requires the MOTHERSHIP online subsystem plugin, which is not part of
	// the project (no headers, no module); nothing is faked.
}

// native thunk 0x145304b00, impl 0x145442f30
void UA2StoreSubsystem::StartLoadingPlayerInventory()
{
	// NOTE (0x145442f30): Mothership receipts/inventory query (see the file NOTE). Not implementable: requires the MOTHERSHIP online subsystem plugin, which is not part of
	// the project (no headers, no module); nothing is faked.
}

// native thunk 0x145304b20, impl 0x1454434d0
void UA2StoreSubsystem::StartLoadingStore()
{
	// NOTE (0x1454434d0): Mothership store offers query (see the file NOTE). Not implementable: requires the MOTHERSHIP online subsystem plugin, which is not part of
	// the project (no headers, no module); nothing is faked.
}
