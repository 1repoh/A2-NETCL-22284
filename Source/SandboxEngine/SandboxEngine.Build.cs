using UnrealBuildTool;

public class SandboxEngine : ModuleRules
{
	public SandboxEngine(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "A2", "A2ImGui", "AAProgression", "Core", "CoreUObject", "Engine", "Luau", "NetCore", "NetVars" });
		PrivateDependencyModuleNames.AddRange(new string[] { "AssetRegistry", "Json", "JsonUtilities", "LuauLib" });
		// Luau calls (lua_* raise C++ exceptions, LUA_USE_LONGJMP 0)
		bEnableExceptions = true;
		CircularlyReferencedDependentModules.Add("A2");
	}
}
