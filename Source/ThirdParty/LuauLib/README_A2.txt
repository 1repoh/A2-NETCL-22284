LuauLib: upstream Luau for the A2 reconstruction (staged by mc helper #26, 2026-12-05)

Source
  Upstream : https://github.com/luau-lang/luau
  Tag      : 0.638 (tag 0.637 points to the same commit)
  Commit   : ce8495a69e7a4e774a5402f99e1fc282a92ced91
  Archive  : https://github.com/luau-lang/luau/archive/refs/tags/0.638.tar.gz
             sha256 87ea29188f0d788e3b8649a063cda6b1e1804a648f425f4d0e65ec8449f2d171
  Included : luau/Common, luau/Ast, luau/Compiler, luau/VM, copied byte-for-byte (diff -r clean).
             LICENSE.txt (MIT, Luau) and lua_LICENSE.txt (MIT, Lua 5.1) are kept.
  Excluded : CodeGen, Analysis, Config, EqSat, CLI, tests, fuzz, bench, tools, extern. Shipping links none of them.
  A2 files : LuauLib.Build.cs, LuauLibModule.cpp, this README. There are no A2 PATCH files; see "Spot diff".

Version pin (evidence from A2-Win64-Shipping.exe)
  - luau_load 0x146e411b0: bytecode version gate (cmp (version-3) > 3, i.e. [3..6]) matches LBC_VERSION_MIN 3 / MAX 6.
    The type-version gate rejects outside [1..3], which matches LBC_TYPE_VERSION_MIN 1 / MAX 3.
    The format strings at 0x148e3ec08 / 0x148e3ec48 ("bytecode [type ]version mismatch (expected [%d..%d], got %d)")
    are upstream's.
  - FFlag/FInt set: all 17 of the 18 LUAU_FASTFLAG/FASTINT variables defined in 0.638 Common/Ast/Compiler/VM are present
    as strings. The missing one, DebugLuauTimeTracing, is only compiled with LUAU_ENABLE_TIME_TRACE, which is off.
    LuauUserDefinedTypeFunctions is present, which excludes 0.636 and older. LuauDeclarationExtraPropData is present,
    which excludes 0.639 and newer.
  - The opcode dispatch table of luau_execute<false> 0x146e58100 at 0x146e5c440 has 83 entries (LOP__COUNT 83 in 0.638).
    Index 70 (LOP_CAPTURE, LUAU_UNREACHABLE upstream) is 0, and a different table follows it.
  - luaconf: LUAI_MAXCSTACK 8000 (lua_checkstack cmp 0x1f40), LUAI_MAXCCALLS 200 (luaD_call cmp 0xc8), and C++ exceptions
    (lua_exception RTTI 0x149687e58), so LUA_USE_LONGJMP is 0, the default.
  - Strings: luau_ident 0x148e3eba0 "$Luau: Copyright (C) 2019-2023 Roblox Corporation $", plus 39 checked upstream VM
    runtime strings (e.g. "wrong number of arguments to 'insert'" 0x148e3f610). The only misses are LUAU_ASSERT and
    static_assert texts, which are compiled out.

Spot diff (binary against upstream 0.638; instruction-level reading, no differences found)
  lua_pcall      0x146e3f2b0  index2addr(errfunc) inline, f_call 0x146e3e2e0, luaD_pcall 0x146e42460, adjustresults: same
  luaD_call      0x146e422b0  ++nCcalls >= 200 -> checkCstack, precall, CALLINFO_RETURN, isactive, threadbarrier,
                              luau_execute 0x146e5c760 (singlestep ? 0x146e54190 : 0x146e58100), top, --nCcalls, checkGC: same
  luau_execute   0x146e58100  83-opcode switch dispatch (see above): same shape
  lua_unref      0x146e40d50  ref <= LUA_REFNIL return; luaH_setnum(registry, ref) = registryfree; registryfree = ref: same
  lua_checkstack 0x146e3e420  LUAI_MAXCSTACK checks, luaD_checkstack, expandstacklimit: same
  Conclusion: stock Luau 0.638, with no Open Studios patches in the checked functions.

Build configuration (matches shipping)
  Common/Ast/Compiler/VM only; C++ exceptions on; C++17; no unity build; no PCH.
  LUA_API and LUACODE_API are defined to LUAULIB_API so the C API is exported from the editor DLL.

Wiring (NOT done; this is for the next quiet full build)
  1. Copy this folder to C:\RE\A2Project\Source\ThirdParty\LuauLib.
  2. Add "LuauLib" to "Luau" in C:\RE\A2\extra_module_deps.json, so genproject.py emits it in Luau.Build.cs.
  3. Then the lua_* TODO(ida ...) calls in Source\Luau can be replaced with real calls (#include "lua.h", "lualib.h",
     "luacode.h").
  Not compile-tested: nothing from this tree has been built yet.
