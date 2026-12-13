// @reconstructed
// NOTE: Real vtable 0x148491a38 (ictor 0x1452ec2d0 inlines this ctor after the base ctor 0x1452dc200, so vtables.json shows the
// NOTE:   base's). Verified diff vs the base vtable 0x14846ee60 (mc #37): slot 0 dtor 0x1452ed380, slot 88 Initialize 0x14542d230,
// NOTE:   slot 89 Deinitialize 0x1452edfa0, slot 90 0x1452ed880, slot 99 0x143722ac0. (The earlier "no overrides beyond the dtor" was wrong.)
// NOTE: ctor: the base ctor 0x1452dc200 owns +0x30..+0x78 (UA2AuthStateMachine members, not this class's); this class's own
// NOTE:   members +0x80..+0x108 are zeroed (18 qwords) in the ictor. Type of those members is unknown until Initialize is read.
// NOTE: Auth code: reconstruct exactly as shipping, never bypass or weaken any check (team rule).
// NOTE: The framework (UA2AuthStateMachine +0x30..+0x78) and the result members read by UA2AuthSubsystem (+0x80 / +0x90 / +0xD0 / +0xE0 /
// NOTE:   +0xF0) are now declared. Initialize 0x14542d230 builds five states (ctors 0x145409750 / 0x145409bd0 / 0x145409990 / 0x145409ab0 /
// NOTE:   0x145409870) and names the machine "Mothership Auth State Machine".
// TODO(mothership 0x14542d230): Initialize 0x14542d230 (0x776 bytes), Deinitialize 0x1452edfa0, slot 90 0x1452ed880, slot 99 0x143722ac0 and the five
//   state classes (ctors above; Enter = vtable slot 0 of each) talk to the MOTHERSHIP backend through the "MOTHERSHIP" online subsystem
//   (OnlineSubsystemMothership client). Results expected by UA2AuthSubsystem 0x14542b3f0: +0x80 platform account id, +0x90 display name,
//   +0xD0 Mothership id, +0xE0 Mothership token, +0xF0 player tags; completion = OnStateMachineComplete(bool bSuccess, const FString& Error).
//   State shapes (Enter = vtable slot 0; states 2-5 run a lambda through 0x1454087f0 on the machine (+0x2C weak ptr)):
//     state 1 (vt 0x148560428, Enter 0x14543d290): resolves the owner and runs 0x1454138d0 (framework step, no backend call).
//     states 2-4 (vt 0x1485604e8 / 0x148560520 / 0x148560558; lambdas 0x14544c810 / 0x14544c5d0 / 0x14544c6e0): bind the state's
//       delegate (+0x60) to 0x1454293d0 / 0x14542ac60 / 0x14542b0b0 and issue OVRPlatform requests 0x145050740 / 0x145050c20 /
//       0x145050d70 (UOvrPlatformSubsystem, Meta plugin not in this project: platform user, user proof (nonce) and access token;
//       results land in +0x80 account id / +0xC0 proof).
//     state 5 (vt 0x148560588, lambda 0x14544c590 -> 0x145410870, "Finishing Motherhsip Auth"): OSS = FOnlineSubsystemModule
//       ("OnlineSubsystem") vtable +0x50 GetOnlineSubsystem("MOTHERSHIP") (else Error "Could not get Mothership subsystem--is ...");
//       Identity = OSS vtable +0x80 (GetIdentityInterface; null -> "Could not get Mothership subsystem ID i...");
//       machine +0x60 = Identity vtable +0x70 AddOnLoginCompleteDelegate_Handle(0, <this, 0x14542b390>);
//       Identity vtable +0x68 Login(0, FOnlineAccountCredentials{Type = "RIFT", Id = machine +0x80, Token = machine +0xC0}).
#include "UA2AMothershipAuthStateMachine.h"
