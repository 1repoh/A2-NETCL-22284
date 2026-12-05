// mc helper #26: Luau 0.638 (upstream luau-lang/luau, pristine) as an engine-side module.
// Libraries linked in shipping A2: Common, Ast, Compiler, VM only (no CodeGen, no Analysis, no Config/EqSat).
// Shipping config: C++ exceptions (lua_exception RTTI 0x149687e58, LUA_USE_LONGJMP 0), C++17, no unity.
using System.IO;
using UnrealBuildTool;

public class LuauLib : ModuleRules
{
	public LuauLib(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.NoPCHs;
		bUseUnity = false;
		bEnableExceptions = true;
		CppStandard = CppStandardVersion.Cpp17;
		bDisableStaticAnalysis = true;
		bEnableUndefinedIdentifierWarnings = false;
		ShadowVariableWarningLevel = WarningLevel.Off;
		UnsafeTypeCastWarningLevel = WarningLevel.Off;

		PrivateDependencyModuleNames.Add("Core"); // LuauLibModule.cpp only

		string Luau = Path.Combine(ModuleDirectory, "luau");
		PublicIncludePaths.AddRange(new string[]
		{
			Path.Combine(Luau, "Common", "include"),
			Path.Combine(Luau, "Ast", "include"),
			Path.Combine(Luau, "Compiler", "include"),
			Path.Combine(Luau, "VM", "include"),
		});

		// The modular editor build makes this module a DLL: export the C APIs (lua.h/lualib.h, luacode.h) through the
		// UBT-generated LUAULIB_API (dllexport here, dllimport in Luau). Luau::* C++ internals stay module-private.
		PublicDefinitions.Add("LUA_API=LUAULIB_API");
		PublicDefinitions.Add("LUACODE_API=LUAULIB_API");
		// (Theo, build 18 fix) Luau's own TUs don't include UE headers, so the UBT-generated LUAULIB_API=DLLEXPORT had no DLLEXPORT
		// macro there (C2144 in lua.h). Define it for this module only; it is token-identical to UE's WindowsPlatform.h definition.
		if (Target.Platform == UnrealTargetPlatform.Win64)
		{
			PrivateDefinitions.Add("DLLEXPORT=__declspec(dllexport)");
		}
	}
}
