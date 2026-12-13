// @reconstructed
// NOTE: done: BindCallbackEvent_Actor (empty in shipping), Blueprint_BindCallbackEvent.
// NOTE: finding: BindCallbackEvent_Actor's exec thunk calls the empty-function body, so it does nothing in shipping.
// NOTE: finding: Blueprint_BindCallbackEvent only looks the function up on the owning actor and discards the result
// NOTE:   (the rest is presumably WITH_EDITOR-only); UserFacingName is unused. Virtuals dump shows only the folded UObject ctor.
#include "ULE_ComponentGenerator.h"
#include "UPrefabComponent.h"
#include "GameFramework/Actor.h"

// native thunk 0x14469e5c0 (empty body)
void ULE_ComponentGenerator::BindCallbackEvent_Actor(AActor* Object, FName FunctionName)
{
}

// native thunk 0x14469e690
// impl 0x1446cc060
void ULE_ComponentGenerator::Blueprint_BindCallbackEvent(FName UFunctionOrEventName, const FString& UserFacingName)
{
	// 0x141353a00 = UObject::FindFunction (verified: `mov rcx,[rcx+0x10]; mov r8d,1; jmp FindFunctionByName` = GetClass()->
	// FindFunctionByName(InName, EIncludeSuperFlag::IncludeSuper); FindFunctionChecked follows at 0x141353a10). Result unused.
	// GetOwner() is the inlined OwnerPrivate read (component +0x98).
	PrefabComponent->GetOwner()->FindFunction(UFunctionOrEventName);
}
