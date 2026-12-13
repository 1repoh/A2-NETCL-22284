using UnrealBuildTool;

// Viewer-only aids (owner: Maya). Not part of the 1:1 reconstruction.
public class A2ViewerAids : ModuleRules
{
	public A2ViewerAids(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PrivateDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "Json", "UnrealEd", "RenderCore", "RHI", "LevelEditor", "Slate", "SlateCore", "A2InstancedRendering" });   // A2InstancedRendering: cluster F test (a2.InstancedVFTest)
		// a2.DrawPolicyCensus reads FScene's cached mesh draw commands (ScenePrivate.h); viewer aid only.
		PrivateDependencyModuleNames.Add("Renderer");
		PrivateIncludePaths.AddRange(new string[] {
			System.IO.Path.Combine(EngineDirectory, "Source/Runtime/Renderer/Private"),
			System.IO.Path.Combine(EngineDirectory, "Source/Runtime/Renderer/Internal"),
		});
	}
}
