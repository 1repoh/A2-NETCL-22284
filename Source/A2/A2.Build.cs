using UnrealBuildTool;

public class A2 : ModuleRules
{
	public A2(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		// (Theo, build 12) no unity: shipping has duplicated file-local helpers (e.g. IsLocalPlayerPawn 0x1453ee890 is a
		// separate file-static copy in AVRPawn.cpp and AHeartBallExclusionVolume.cpp) that collide when unity-bundled.
		bUseUnity = false;
		PublicDependencyModuleNames.AddRange(new string[] { "A2EngineFork", "A2ImGui", "A2InstancedRendering", "A2Rendering", "AAFileWatcher", "AALevelEditor_Minimal", "AAMass", "AAProgression", "AkAudio", "WwiseSoundEngine", "CommonUI", "Core", "CoreUObject", "DeveloperSettings", "Engine", "EnhancedInput", "GameplayTags", "HTTP", "HTTPServer", "HeadMountedDisplay", "OculusXRHMD", "ImGui", "InputCore", "IrisCore", "Json", "JsonUtilities", "Luau", "LuauLib", "MassEntity", "MassSpawner", "NetCore", "NetVars", "OnlineSubsystem", "OnlineSubsystemUtils", "ReplicationGraph", "RenderCore", "RHI", "SandboxEngine", "Slate", "SlateCore", "UMG", "WebBrowserWidget" });
	}
}
