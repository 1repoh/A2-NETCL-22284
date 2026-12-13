// @reconstructed
// NOTE: (mc helper #31) done: ctor 0x145455d20, slot 196 (LuauSlot196_OnServerDataChanged) 0x1454718d0; layout asserted. Nothing left.
// NOTE: Slots verified against the ULuauBehavior vtable: only 0 (implicit dtor 0x145333f50) and 196 differ (209 slots each, no new
// NOTE:   virtuals). No UFUNCTIONs.
// NOTE: The ctor exposes TargetQuests / Header / PreviousHeader / RewardHeader as the Luau net vars "TargetQuests", "Kiosk_Header",
// NOTE:   "Kiosk_Previous_Header", "Kiosk_Reward_Header" through 0x14472a150 (the out-of-line helper of the undeclared ULuauBehavior
// NOTE:   +0x230 helper type), now the ULuauBehavior member AddNetworkedProperty (mc #37; 15+ call sites).
// NOTE: Slot 196 pushes the valid quest GUIDs and the three headers to the owning AA2KioskActor's SetQuestLines event (0x1452e7950).
#include "UProgressionKioskComponent.h"
#include "AA2KioskActor.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(STRUCT_OFFSET(UProgressionKioskComponent, TargetQuests) == 0x450, "shipping +0x450");
static_assert(STRUCT_OFFSET(UProgressionKioskComponent, Header) == 0x460, "shipping +0x460");
static_assert(STRUCT_OFFSET(UProgressionKioskComponent, PreviousHeader) == 0x470, "shipping +0x470");
static_assert(STRUCT_OFFSET(UProgressionKioskComponent, RewardHeader) == 0x480, "shipping +0x480");
static_assert(sizeof(UProgressionKioskComponent) == 0x490, "UProgressionKioskComponent shipping size 0x490");
static_assert(sizeof(FProgressionQuestReference) == 0x10, "slot 196 walks TargetQuests with a 16-byte stride");
#endif

// AddNetworkedProperty = ULuauBehavior::AddNetworkedProperty 0x14472a150 (inherited static member, mc #37).

// 0x145455d20: default ctor (ULuauBehavior() 0x1446c0250 without an initializer). The UPROPERTY members are default-constructed
// (+0x450..+0x48F zeroed). ComponentName is move-assigned from an ANSI-built temporary (0x140fbd9e0); DefaultNetVarNames is not touched.
// Each registration calls UProgressionKioskComponent::StaticClass (0x145332b20) again. Strings: 0x14856a438, 0x14802a768, 0x14856a450 /
// 0x147697e88, 0x14856a460 / 0x14847fe10, 0x14856a478 / 0x14847fe20 (all ANSI).
UProgressionKioskComponent::UProgressionKioskComponent()
{
	ComponentName = FString("progressionKiosk");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "TargetQuests", "TargetQuests");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "Header", "Kiosk_Header");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "PreviousHeader", "Kiosk_Previous_Header");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "RewardHeader", "Kiosk_Reward_Header");
}

// slot 196, 0x1454718d0. Super (0x1446f05e0); Cast<AA2KioskActor>(OwnerPrivate +0x98) (AA2KioskActor::StaticClass 0x1452e4940, the
// struct-base-chain IsA); a local TArray<FGuid> gets every TargetQuests[i].Guid with (A|B|C|D) != 0 (FGuid::IsValid); then the UHT event
// caller AA2KioskActor::SetQuestLines 0x1452e7950 (Kiosk, &Guids, &Header, &PreviousHeader, &RewardHeader). Shipping has no null check on
// the cast result before the call.
void UProgressionKioskComponent::LuauSlot196_OnServerDataChanged()
{
	Super::LuauSlot196_OnServerDataChanged();
	AA2KioskActor* Kiosk = Cast<AA2KioskActor>(GetOwner());
	TArray<FGuid> Guids;
	for (const FProgressionQuestReference& Quest : TargetQuests)
	{
		if (Quest.Guid.IsValid())
		{
			Guids.Add(Quest.Guid);
		}
	}
	Kiosk->SetQuestLines(Guids, Header, PreviousHeader, RewardHeader);
}
