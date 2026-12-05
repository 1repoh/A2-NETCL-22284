// @reconstructed
// NOTE: HandleButtonPressed: impl 0x145428950 tail-calls sub_140FDA410(&qword_1495DF8A0, buttonVal); sub_140FDA410 is
// NOTE:   TMulticastDelegate<void(const FString&)>::Broadcast (same callee as UA2AuthSubsystem::A2ChangeDisplayName), so this
// NOTE:   broadcasts a global/static native delegate at 0x1495DF8A0 with the pressed button value.
// NOTE: Left: identify the owner/name of the global delegate at 0x1495DF8A0. No virtuals file (no overrides).
#include "ALevelSwitcher.h"

// native thunk 0x14532c2b0, impl 0x145428950
void ALevelSwitcher::HandleButtonPressed(const FString& buttonVal)
{
	// TODO(ida 0x1495DF8A0): <global FString delegate>.Broadcast(buttonVal); the delegate's declaration isn't known yet.
}
