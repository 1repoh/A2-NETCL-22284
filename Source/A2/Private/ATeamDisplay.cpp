// @reconstructed
// NOTE: done: ctor (0x14538a0d0). Subobject names come from pooled literals that IDA shows shifted by one. "teamDisplay" (prefab)
// NOTE: and "displayText" are the readable ones; "teamNameText" is a guess.
// NOTE: left: BeginPlay/EndPlay register/unregister a lambda (sub_1453979c0) on the attach-parent AModuleSlot (sub_1446dd8f0 /
// NOTE: EndPlay counterpart). UpdateColors (0x1453caf60) reads the ULuauBehavior property bag: "Team0Name"/"Team1Name", " (Home)"/" (Away)",
// NOTE: "NoPreference", "Home Team"/"Away Team" (the bag API is not declared in the stubs). BindLuauClasses registers "teamDisplay"/"getTeamDisplay" (TODO(luau)).
// NOTE: The non-reflected state at +0x298..+0x2D8 (ILuauPlugin bookkeeping) and +0x318..+0x370 is not declared.
#include "ATeamDisplay.h"
#include "UPrefabComponent.h"
#include "UAxTextRenderComponent.h"

ATeamDisplay::ATeamDisplay(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>(TEXT("teamDisplay"));
	SetRootComponent(ObjectPrefabComp);
	ObjectPrefabComp->SetMobility(EComponentMobility::Static);

	DisplayText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("displayText"));
	DisplayText->SetMobility(EComponentMobility::Static);
	DisplayText->SetupAttachment(ObjectPrefabComp);

	TeamNameText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("teamNameText"));
	TeamNameText->SetMobility(EComponentMobility::Static);
	TeamNameText->SetupAttachment(ObjectPrefabComp);

	PrimaryActorTick.bCanEverTick = false;
}

void ATeamDisplay::BeginPlay()
{
	// TODO(ida 0x145395180): Cast<AModuleSlot>(attach parent actor) -> register lambda sub_1453979c0 (sub_1446dd8f0)
	Super::BeginPlay();
}

void ATeamDisplay::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// TODO(ida 0x14539eb80): unregister the AModuleSlot lambda
	Super::EndPlay(EndPlayReason);
}

// native thunk 0x14534d900
void ATeamDisplay::BindLuauClasses(ULuauVM* luauVM)
{
	// TODO(luau): registers "teamDisplay" / "getTeamDisplay"
}

// native thunk 0x1453563c0, impl 0x1453caf60
void ATeamDisplay::UpdateColors()
{
	// TODO(ida 0x1453caf60): property-bag driven; see NOTE.
}
