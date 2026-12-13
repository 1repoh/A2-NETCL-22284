// @reconstructed
#include "A2Shaders.h"
#include "Misc/Paths.h"
#include "ShaderCore.h"

DEFINE_LOG_CATEGORY(A2Shaders);

// 0x1451f3500
// - UE_LOG verbosity Log (the >= 4 check), line 11.
// - The directory is FPaths::Combine over the two views {ProjectPluginsDir(), L"/A2Shaders/Shaders" (len 18)} (0x141101310).
// - In shipping, the AddShaderSourceDirectoryMapping call lands on the folded empty body, because it returns at once
//   when RequiresCookedData() is true (ShaderCore.cpp).
void FA2ShadersModule::StartupModule()
{
	UE_LOG(A2Shaders, Log, TEXT("A2 Shaders Module loaded"));
	const FString ShaderDirectory = FPaths::Combine(FPaths::ProjectPluginsDir(), TEXT("/A2Shaders/Shaders"));
	AddShaderSourceDirectoryMapping(TEXT("/Plugin/A2Shaders"), ShaderDirectory);
}

IMPLEMENT_MODULE(FA2ShadersModule, A2Shaders)
