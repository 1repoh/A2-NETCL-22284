// @wip NOT COMPLETE: Initialize/Deinitialize/slot 90/slot 99 need the UA2AuthStateMachine framework (base +0x30..+0x80, state objects)
// NOTE: Real vtable 0x148491a38 (ictor 0x1452ec2d0 inlines this ctor after the base ctor 0x1452dc200, so vtables.json shows the
// NOTE:   base's). Verified diff vs the base vtable 0x14846ee60 (mc #37): slot 0 dtor 0x1452ed380, slot 88 Initialize 0x14542d230,
// NOTE:   slot 89 Deinitialize 0x1452edfa0, slot 90 0x1452ed880, slot 99 0x143722ac0. (The earlier "no overrides beyond the dtor" was wrong.)
// NOTE: ctor: the base ctor 0x1452dc200 owns +0x30..+0x78 (UA2AuthStateMachine members, not this class's); this class's own
// NOTE:   members +0x80..+0x108 are zeroed (18 qwords) in the ictor. Type of those members is unknown until Initialize is read.
// NOTE: Auth code: reconstruct exactly as shipping, never bypass or weaken any check (team rule).
// TODO(ida 0x14542d230, 0x1452edfa0, 0x1452ed880, 0x143722ac0): reconstruct these overrides and the +0x80..+0x110 members once the
//   UA2AuthStateMachine framework is declared (same blocker as UA2EOSAuthStateMachine).
#include "UA2AMothershipAuthStateMachine.h"
