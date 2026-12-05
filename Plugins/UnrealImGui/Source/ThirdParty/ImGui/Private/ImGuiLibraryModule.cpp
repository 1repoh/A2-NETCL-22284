// A2 (not upstream): module entry point for the pristine Dear ImGui sources in this folder.
#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, ImGuiLibrary);

#if !UE_BUILD_SHIPPING
// Non-shipping IM_ASSERT target (A2ImGuiConfig.h). Shipping compiles IM_ASSERT out, so this has no binary counterpart.
void A2ImGuiAssertFailed(const char* Expr, const char* File, int Line)
{
	ensureAlwaysMsgf(false, TEXT("IM_ASSERT(%hs) failed at %hs:%d"), Expr, File, Line);
}
#endif
