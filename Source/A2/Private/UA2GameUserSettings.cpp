// @reconstructed
// NOTE: done. UA2GameUserSettings has no native UFUNCTIONs and overrides no virtuals (only the dtor differs from
// NOTE:   UGameUserSettings). Ctor is inlined in InternalConstructor 0x1452e1c20 (forwards the FObjectInitializer).
// NOTE: finding: decomp/virtuals for this class shows UGameUserSettings' ctor/vtable (wrong resolution).
#include "UA2GameUserSettings.h"

UA2GameUserSettings::UA2GameUserSettings(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SpectatorOverlayUrl = TEXT("http://127.0.0.1:5420/ui");
	SpectatorUseCustomUIDir = false;
	ReplayFileSaveInterval = 0.0333000011742115f;
	EnableLods = false;
	EnableVoip = true;
	DefaultCameraId = TEXT("anotheraxiom.freecam");
	bRecordOnStartup = false;
	MaximumReplayDuration = 600.f;
}
