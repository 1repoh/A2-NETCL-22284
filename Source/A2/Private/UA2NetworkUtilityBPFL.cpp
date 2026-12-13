// @reconstructed
// NOTE: done: all 12 static UFUNCTIONs. Original file A2\Source\A2\Private\Utils\NetworkUtility.cpp (log lines 84, 138).
// NOTE: every Context-taking function inlines A2::GetWorldFromContextObject (reconstructed below as a file-local helper;
// NOTE:   messages go through FFrame::KismetExecutionMessage 0x141356c60: null object = Error, no world = Warning).
// NOTE: no virtual overrides: vtables.json listed the shared UBlueprintFunctionLibrary vtable (inlined ctor 0x142094b20).
// NOTE: IsDedicatedServer folds to false in the client build (IsNetMode(NM_DedicatedServer) is compile-time false); IsServer folds
// NOTE:   to NetMode == NM_ListenServer for the same reason. Both are written as the semantic UWorld::IsNetMode checks.
#include "UA2NetworkUtilityBPFL.h"
#include "Components/ActorComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"

namespace A2
{
	static UWorld* GetWorldFromContextObject(const UObject* Context)
	{
		if (!Context)
		{
			FFrame::KismetExecutionMessage(TEXT("A2::GetWorldFromContextObject(): A null object was passed in."), ELogVerbosity::Error);
			return nullptr;
		}

		UWorld* World = Context->GetWorld();
		if (!World)
		{
			FFrame::KismetExecutionMessage(*FString::Printf(TEXT("A2::GetWorldFromContextObject(): No world was found for context object (%s)."), *GetFullNameSafe(Context)), ELogVerbosity::Warning);
		}
		return World;
	}
}

// native thunk 0x145330680, impl 0x1454af360
EA2NetMode UA2NetworkUtilityBPFL::GetNetMode(const UObject* Context)
{
	if (UWorld* World = A2::GetWorldFromContextObject(Context))
	{
		return (EA2NetMode)World->GetNetMode();
	}
	return EA2NetMode::Standalone;
}

// native thunk 0x145330850, impl 0x1454b0db0
bool UA2NetworkUtilityBPFL::HasActorAuthority(const AActor* Actor)
{
	return IsValid(Actor) && Actor->HasAuthority();
}

// native thunk 0x1453308e0, impl 0x1454b0dd0
bool UA2NetworkUtilityBPFL::HasActorComponentAuthority(const UActorComponent* ActorComponent)
{
	if (IsValid(ActorComponent))
	{
		const AActor* Owner = ActorComponent->GetOwner();
		return IsValid(Owner) && Owner->HasAuthority();
	}
	return false;
}

// native thunk 0x145330970, impl 0x1454b0ee0 (true when no world)
bool UA2NetworkUtilityBPFL::HasWorldAuthority(const UObject* Context)
{
	return !IsClient(Context);
}

// native thunk 0x145330ad0, impl 0x1454b2ea0
bool UA2NetworkUtilityBPFL::IsClient(const UObject* Context)
{
	if (UWorld* World = A2::GetWorldFromContextObject(Context))
	{
		return World->IsNetMode(NM_Client);
	}
	return false;
}

// native thunk 0x145330b60, impl 0x1454b2f70
bool UA2NetworkUtilityBPFL::IsClientOrStandalone(const UObject* Context)
{
	if (UWorld* World = A2::GetWorldFromContextObject(Context))
	{
		return World->IsNetMode(NM_Client) || World->IsNetMode(NM_Standalone);
	}
	return false;
}

// native thunk 0x145330bf0, impl 0x1454b30e0
bool UA2NetworkUtilityBPFL::IsDedicatedServer(const UObject* Context)
{
	if (UWorld* World = A2::GetWorldFromContextObject(Context))
	{
		return World->IsNetMode(NM_DedicatedServer);
	}
	return false;
}

// native thunk 0x145330c80, impl 0x1454b32a0
bool UA2NetworkUtilityBPFL::IsListenServer(const UObject* Context)
{
	if (UWorld* World = A2::GetWorldFromContextObject(Context))
	{
		return World->IsNetMode(NM_ListenServer);
	}
	return false;
}

// native thunk 0x145330d10, impl 0x1454b3400 (true when no world)
bool UA2NetworkUtilityBPFL::IsNetworkedWorld(const UObject* Context)
{
	return !IsStandalone(Context);
}

// native thunk 0x145330da0, impl 0x1454b34d0
bool UA2NetworkUtilityBPFL::IsServer(const UObject* Context)
{
	UWorld* World = A2::GetWorldFromContextObject(Context);
	return World && (World->IsNetMode(NM_DedicatedServer) || World->IsNetMode(NM_ListenServer));
}

// native thunk 0x145330e30, impl 0x1454b3930
bool UA2NetworkUtilityBPFL::IsStandalone(const UObject* Context)
{
	if (UWorld* World = A2::GetWorldFromContextObject(Context))
	{
		return World->IsNetMode(NM_Standalone);
	}
	return false;
}

// native thunk 0x145330ec0, impl 0x1454b5280
void UA2NetworkUtilityBPFL::LogNetModeRoleAndLocallyControlled(AActor* Actor, const FString& Context)
{
	if (!IsValid(Actor))
	{
		UE_LOG(LogTemp, Warning, TEXT("UA2NetworkUtilityBPFL::LogNetModeRoleAndLocallyControlled: Actor is invalid; context %s."), *Context);
		return;
	}

	FString Description;
	switch (Actor->GetNetMode())
	{
	case NM_Standalone:      Description += TEXT("Standalone"); break;
	case NM_DedicatedServer: Description += TEXT("DedicatedServer"); break;
	case NM_ListenServer:    Description += TEXT("ListenServer"); break;
	case NM_Client:          Description += TEXT("Client"); break;
	default: break;
	}

	switch (Actor->GetLocalRole())
	{
	case ROLE_None:            Description += TEXT(", None"); break;
	case ROLE_SimulatedProxy:  Description += TEXT(", SimulatedProxy"); break;
	case ROLE_AutonomousProxy: Description += TEXT(", AutonomousProxy"); break;
	case ROLE_Authority:       Description += TEXT(", Authority"); break;
	default: break;
	}

	if (const APawn* Pawn = Cast<APawn>(Actor))
	{
		Description += Pawn->IsLocallyControlled() ? TEXT(", Local") : TEXT(", Remote");
	}

	UE_LOG(LogTemp, Warning, TEXT("%s: %s - %s"), *Actor->GetName(), *Description, *Context);
}
