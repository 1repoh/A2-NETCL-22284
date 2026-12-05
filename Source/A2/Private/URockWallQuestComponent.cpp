// NOTE: Not complete (slot overrides below). Done: ctor (0x145456120, default ctor; ULuauBehavior() 0x1446c0250 without an initializer), complete (mc #37).
// NOTE: Left: the overrides of ULuauBehavior game virtuals (ULuauBehavior now declares slots 190..208; see its header):
// NOTE:   slot 191 0x145467bb0 (0x54f bytes, not analysed);
// NOTE:   slot 196 0x145471ba0: Super (0x1446f05e0); if TargetQuest (+0x480, 16 bytes) is non-zero, UClientProgression subsystem
// NOTE:     (World->GetSubsystem<UClientProgression>): unregister this (0x14548d9b0 on +0x30), register for TargetQuest (0x1454684e0),
// NOTE:     bind two delegates on the returned entry (0x145470ee0, 0x145470990), then OnQuestStartEvent.Broadcast();
// NOTE:   slot 200 0x14545e530: Super (0x1446cd5e0); UClientProgression unregister (0x14548d9b0); OnCleanupEvent.Broadcast();
// NOTE:   slot 207 0x145471e70: OnStartInspectionEvent.Broadcast(); slot 208 0x14546ffe0: OnEndInspectionEvent.Broadcast().
// TODO(ida 0x145467bb0, 0x145471ba0, 0x14545e530, 0x145471e70, 0x14546ffe0): reconstruct the five ULuauBehavior slot overrides above.
#include "URockWallQuestComponent.h"

// 0x145456120. The UPROPERTY arrays/struct/delegates are zeroed (+0x450..+0x4F8); ThrusterResponseType byte +0x490 = 0.
// ComponentName is move-assigned from an ANSI-built temporary (0x140fbd9e0, "rockWallQuest" 0x14856a550); DefaultNetVarNames = {} is
// TSet's initializer_list operator= (inlined Reset, then Append 0x1453906c0 with an empty list). Each registration calls
// URockWallQuestComponent::StaticClass (0x1453362b0) again; property name == net var name for all five (ANSI 0x1485162c0, 0x1485162a8,
// 0x148516290, 0x14851abc8, 0x14849adc8).
URockWallQuestComponent::URockWallQuestComponent()
{
	ThrusterResponseType = EA2RockWallThrusterResponseType::FailOnThrusters; // +0x490 = 0
	ComponentName = FString("rockWallQuest");
	DefaultNetVarNames = {};
	AddNetworkedProperty(PropertyOwner, StaticClass(), "DisabledHandholds", "DisabledHandholds");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "FailureHandholds", "FailureHandholds");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "RequiredHandholds", "RequiredHandholds");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "TargetQuest", "TargetQuest");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "ThrusterResponseType", "ThrusterResponseType");
}
