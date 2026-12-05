using UnrealBuildTool;

public class A2Target : TargetRules
{
	public A2Target(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		bWithPushModel = true;
		BuildEnvironment = TargetBuildEnvironment.Unique;
		ExtraModuleNames.AddRange(new string[] { "A2", "SandboxEngine", "AAProgression", "NetVars", "Luau", "A2ImGui", "AAFileWatcher", "AAMass", "AALevelEditor_Minimal", "OculusUtils" });
	}
}
