// @reconstructed (no own code: verified ctor 0x14540e090, vtable 0x148509780)
// NOTE: done: ctor. Verified (mc helper #6, offline capstone): InternalConstructor 0x14532f370 tail-jumps to ctor 0x14540e090 without
// NOTE: forwarding the initializer (default ctor). The ctor calls UWorldSubsystem::UWorldSubsystem() 0x143f6eee0, stores the vtable,
// NOTE: default-constructs the FString at +0x30 inline (zeroes Data/Num/Max), then assigns L"127.0.0.1:7777" through
// NOTE: FString::operator=(const TCHAR*) 0x140fbebd0 (it starts with the Data == Src self-assign check, so it is the assign, not a ctor).
// NOTE: Primary vtable 0x148509780 (95 slots) equals UWorldSubsystem's 0x147f25688 except slot 0, the compiler dtor 0x14532fc00 (vtable store,
// NOTE: free of the +0x30 FString buffer, UWorldSubsystem dtor 0x143f6f590). No interfaces, no UFUNCTIONs, no statics.
// NOTE: No code calls UNetworkingGUI::StaticClass 0x14532e250 (direct-call + RIP-ref scans). The only other use of the literal, 0x145420529 in
// NOTE: the actor ctor 0x145420500, is string pooling and does not touch this class. The member name is a guess from that default value.
// NOTE: Cooked data: no asset references NetworkingGUI (asset registry), so there are no CDO deltas to check.
#include "UNetworkingGUI.h"

// 0x14540e090
UNetworkingGUI::UNetworkingGUI()
{
	ServerAddress = TEXT("127.0.0.1:7777"); // FString::operator=(const TCHAR*) 0x140fbebd0
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UNetworkingGUI, ServerAddress) == 0x30, "UNetworkingGUI::ServerAddress +0x30");
static_assert(sizeof(UNetworkingGUI) == 0x40, "UNetworkingGUI size 0x40");
#endif
