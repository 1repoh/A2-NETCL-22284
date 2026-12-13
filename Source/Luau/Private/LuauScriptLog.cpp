// @reconstructed
// FLuauScriptLog (shipping source Luau/Private/Logging/LuauLogManager.cpp): the script message log of ULuauVM (+0x460) and
// UCameraLoader (+0x168).
// NOTE: Done: ctor 0x1445e59c0, dtor 0x1445ebb40, FindOrAddSource 0x144609a40, AddValue 0x144614390, InternStack 0x144603110,
// NOTE:   Draw 0x14461a510 with DrawStyleEditor 0x14461bb20, DrawStackTrace 0x14461b590, IsExpandable 0x1446141d0,
// NOTE:   DrawValueInline 0x14461a0d0, DrawValueChildren 0x14461bd50, DrawTableRow 0x144619d10, DrawKey 0x14461b320, the source color
// NOTE:   0x1446098d0, and the A2ImGui list helpers it uses (0x1445c4400 chunked line skipping, 0x1445c5cb0 auto-scroll), which have
// NOTE:   no other caller in the reconstruction and are kept file-local here.
// NOTE: Deviations: the stack set hashes the frames with HashCombine (shipping 0x1446105e0 not decoded; only equality matters);
// NOTE:   the dtor also frees the sources and stacks (shipping 0x1445ebb40 only frees the containers); the Lua table entry list
// NOTE:   (FLuaRef::GetEntries 0x14460f870) is built with lua_next here; "Open" in the stack trace checks the source's runner for null.
#include "ULuauVM.h"
#include "ULuauScriptRunner.h"
#include "LuauBinding.h"
#include "UImGuiManager.h" // ImGui::InputText(const char*, int32, FString&, ...) 0x1445c56b0 (A2ImGui)
#include "HAL/PlatformProcess.h"
#include "Misc/Crc.h"
#include "Misc/Paths.h"
#include "imgui.h"
#include "imgui_internal.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
#include "lualib.h"
THIRD_PARTY_INCLUDES_END


#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FLuauScriptLogSource) == 0x28, "FLuauScriptLogSource shipping size is 0x28");
static_assert(sizeof(FLuauScriptLogFrame) == 0x28, "FLuauScriptLogFrame shipping size is 0x28");
static_assert(sizeof(FLuauScriptLogEntry) == 0x68, "FLuauScriptLogEntry shipping size is 0x68");
static_assert(STRUCT_OFFSET(FLuauScriptLogEntry, Value) == 0x40, "FLuauScriptLogEntry::Value +0x40");
static_assert(STRUCT_OFFSET(FLuauScriptLog, Entries) == 0x0B0, "FLuauScriptLog::Entries +0xB0");
static_assert(STRUCT_OFFSET(FLuauScriptLog, LogLevelColors) == 0x120, "FLuauScriptLog::LogLevelColors +0x120");
static_assert(STRUCT_OFFSET(FLuauScriptLog, bShowStyleEditor) == 0x1A0, "FLuauScriptLog::bShowStyleEditor +0x1A0");
static_assert(STRUCT_OFFSET(FLuauScriptLog, PendingEntries) == 0x1B0, "FLuauScriptLog::PendingEntries +0x1B0");
#endif

namespace
{
	ImVec4 ToImVec4(const FLinearColor& Color)
	{
		return ImVec4(Color.R, Color.G, Color.B, Color.A);
	}

	// lua_type of a referenced value (0x144629ef0 for FLuauBridgeRef; FLuaRef: push, lua_type, pop).
	int RefType(const FLuaRef& Ref)
	{
		if (Ref.L == nullptr)
		{
			return LUA_TNIL;
		}
		lua_rawgeti(Ref.L, LUA_REGISTRYINDEX, Ref.Ref);
		const int Type = lua_type(Ref.L, -1);
		lua_pop(Ref.L, 1);
		return Type;
	}

	// luaL_tolstring (0x146e44320) of a referenced value as UTF-8 (shipping: FString, then FTCHARToUTF8).
	FString RefToString(const FLuaRef& Ref)
	{
		if (Ref.L == nullptr)
		{
			return FString(TEXT("nil"));
		}
		lua_rawgeti(Ref.L, LUA_REGISTRYINDEX, Ref.Ref);
		const FString Text = LuauBinding::ToDisplayString(Ref.L, -1);
		lua_pop(Ref.L, 1);
		return Text;
	}

	// FLuaRef::GetEntries (0x14460f870): every key / value pair of a referenced table.
	TArray<TPair<FLuaRef, FLuaRef>> GetEntries(const FLuaRef& Table)
	{
		TArray<TPair<FLuaRef, FLuaRef>> Entries;
		lua_State* L = Table.L;
		if (L == nullptr || !lua_checkstack(L, 3))
		{
			return Entries;
		}
		lua_rawgeti(L, LUA_REGISTRYINDEX, Table.Ref);
		if (lua_istable(L, -1))
		{
			lua_pushnil(L);
			while (lua_next(L, -2) != 0)
			{
				Entries.Emplace(FLuaRef::FromStack(L, -2), FLuaRef::FromStack(L, -1));
				lua_pop(L, 1);
			}
		}
		lua_pop(L, 1);
		return Entries;
	}

	// 0x144610120 + 0x1445ee5a0: getmetatable(Value).__render (an unset reference when missing).
	FLuaRef GetRenderFunction(const FLuaRef& Value)
	{
		lua_State* L = Value.L;
		if (L == nullptr || !lua_checkstack(L, 2))
		{
			return FLuaRef();
		}
		lua_rawgeti(L, LUA_REGISTRYINDEX, Value.Ref);
		FLuaRef Result;
		if (lua_getmetatable(L, -1) != 0)
		{
			lua_getfield(L, -1, "__render");
			if (lua_isfunction(L, -1)) // 0x144612340
			{
				Result = FLuaRef::FromStack(L, -1);
			}
			lua_pop(L, 2);
		}
		lua_pop(L, 1);
		return Result;
	}

	// 0x1446098d0: a color per source name (case-insensitive CRC of the name, mixed with the hash of a "0" literal's address the way
	// shipping does), lightened towards white by Lighten.
	ImVec4 SourceColor(const FString& Name, float Lighten)
	{
		static const char* const SeedLiteral = "0";
		const uint32 Seed = PointerHash(SeedLiteral);
		const uint32 Hash = FCrc::Strihash_DEPRECATED(*Name);
		const uint32 RedBits = Hash - 0x21C88688u;
		uint32 Mixed = ~RedBits;
		Mixed ^= Seed + 0x9E3779B9u + (Mixed << 6) + (Mixed >> 2);
		const uint32 GreenBits = ~Mixed;
		Mixed ^= Seed + 0x9E3779B9u + (Mixed << 6) + (Mixed >> 2);
		const uint32 BlueBits = ~Mixed;
		const float Scale = 2.3283064365386963e-10f; // 1 / 2^32
		const float R = float(RedBits) * Scale;
		const float G = float(GreenBits) * Scale;
		const float B = float(BlueBits) * Scale;
		return ImVec4(R + (1.0f - R) * Lighten, G + (1.0f - G) * Lighten, B + (1.0f - B) * Lighten, 1.0f);
	}

	// A2ImGui 0x1445c4400 (globals 0x149c078cc..0x149c078f0, chunk size 0x14957c1c8 = 100): call between PushID(Index) and an item;
	// returns false when the item should not be drawn. Chunks of 100 items that were measured while off screen are skipped with one
	// Dummy of their cached height (window state storage "CacheHeight" / "CacheLength" under the chunk's first item ID).
	int32 GClipChunkSize = 100;
	bool GClipMeasuring = false;
	ImGuiID GClipHeightId = 0;
	ImGuiID GClipLengthId = 0;
	int32 GClipMeasureStart = 0;
	int32 GClipMeasureCount = 0;
	ImVec2 GClipMeasureStartCursor(0.0f, 0.0f);
	ImVec2 GClipMeasureStartScreen(0.0f, 0.0f);
	int32 GClipSkipRemaining = 0;

	bool ClipListItem(int32 Index)
	{
		bool bMeasuring = false;
		if (Index != 0)
		{
			bMeasuring = GClipMeasuring;
		}
		else
		{
			GClipMeasuring = false;
		}
		if (--GClipSkipRemaining > 0)
		{
			return false;
		}
		if (bMeasuring)
		{
			if (Index >= GClipMeasureStart)
			{
				if (++GClipMeasureCount >= GClipChunkSize)
				{
					ImGuiWindow* Window = ImGui::GetCurrentContext()->CurrentWindow;
					const float Height = ImGui::GetCursorPos().y - GClipMeasureStartCursor.y;
					if (Height > 0.0f)
					{
						const float AvailX = ImGui::GetContentRegionAvail().x;
						const ImVec2 Cursor = ImGui::GetCursorScreenPos();
						const ImVec2 Max(AvailX + Cursor.x, Cursor.y + 100.0f);
						const ImVec2 Min(GClipMeasureStartScreen.x, GClipMeasureStartScreen.y - 100.0f);
						if (!ImGui::IsRectVisible(Min, Max))
						{
							Window->StateStorage.SetFloat(GClipHeightId, Height);
							Window->StateStorage.SetInt(GClipLengthId, GClipMeasureCount);
						}
					}
					GClipMeasuring = false;
				}
				return true;
			}
			GClipMeasuring = false;
			GClipMeasureCount = 0;
		}
		const ImGuiID HeightId = ImGui::GetID("CacheHeight");
		const ImGuiID LengthId = ImGui::GetID("CacheLength");
		ImGuiStorage& Storage = ImGui::GetCurrentContext()->CurrentWindow->StateStorage;
		const float CachedHeight = Storage.GetFloat(HeightId, 0.0f);
		const int32 CachedLength = Storage.GetInt(LengthId, 0);
		if (CachedHeight == 0.0f)
		{
			const ImVec2 Cursor = ImGui::GetCursorScreenPos();
			const ImVec2 Avail = ImGui::GetContentRegionAvail();
			if (!ImGui::IsRectVisible(ImVec2(Cursor.x, Cursor.y - 100.0f), ImVec2(Cursor.x + Avail.x, Cursor.y + 100.0f))
				&& Index % GClipChunkSize == 0)
			{
				GClipHeightId = HeightId;
				GClipLengthId = LengthId;
				GClipMeasuring = true;
				GClipMeasureStart = Index;
				GClipMeasureCount = 0;
				GClipMeasureStartCursor = ImGui::GetCursorPos();
				GClipMeasureStartScreen = Cursor;
			}
		}
		else if (Index % GClipChunkSize == 0)
		{
			const ImVec2 Cursor = ImGui::GetCursorScreenPos();
			const ImVec2 Avail = ImGui::GetContentRegionAvail();
			if (!ImGui::IsRectVisible(ImVec2(Cursor.x, Cursor.y - 100.0f), ImVec2(Cursor.x + Avail.x, CachedHeight + 100.0f + Cursor.y)))
			{
				GClipSkipRemaining = CachedLength;
				ImGui::Dummy(ImVec2(1.0f, CachedHeight));
				return false;
			}
			Storage.SetFloat(HeightId, 0.0f);
			Storage.SetInt(LengthId, 0);
		}
		return true;
	}

	// A2ImGui 0x1445c5cb0 (global 0x149c078ca): keeps a child window scrolled to the bottom while bScroll is set; the mouse wheel
	// and the scrollbar turn it off / on.
	bool GAutoScrollWasDragging = false;

	void AutoScrollToBottom(bool& bScroll)
	{
		const float Wheel = ImGui::GetIO().MouseWheel;
		if (Wheel > 0.0f)
		{
			bScroll = false;
		}
		else if (Wheel < 0.0f && ImGui::GetScrollY() == ImGui::GetScrollMaxY())
		{
			bScroll = true;
		}
		ImGuiContext* Context = ImGui::GetCurrentContext();
		bool bDragging = false;
		if (Context->ActiveId != 0)
		{
			ImGuiWindow* Window = Context->CurrentWindow;
			bDragging = Context->ActiveId == ImGui::GetWindowScrollbarID(Window, ImGuiAxis_X)
				|| Context->ActiveId == ImGui::GetWindowScrollbarID(Window, ImGuiAxis_Y);
		}
		if (GAutoScrollWasDragging && !bDragging)
		{
			bScroll = ImGui::GetScrollY() > ImGui::GetScrollMaxY() - 200.0f;
		}
		GAutoScrollWasDragging = bDragging;
		if (bScroll && !bDragging)
		{
			ImGui::SetScrollHereY(0.99999f);
		}
	}

	// The 0x14461a510 statics: the search text (0x149c07fe0) and "Scroll To Bottom" (0x149c07ff4).
	FString GLogSearchText;
	bool GLogScrollToBottom = false;
}

uint32 FLuauScriptLogStackKeyFuncs::GetKeyHash(KeyInitType Frames)
{
	uint32 Hash = 0;
	for (const FLuauScriptLogFrame& Frame : Frames)
	{
		Hash = HashCombine(Hash, GetTypeHash(Frame.bNative));
		Hash = HashCombine(Hash, GetTypeHash(Frame.Name)); // case-insensitive, matching operator==
		Hash = HashCombine(Hash, PointerHash(Frame.Source));
		Hash = HashCombine(Hash, GetTypeHash(Frame.Line));
	}
	return Hash;
}

// 0x1445e59c0
FLuauScriptLog::FLuauScriptLog()
	: ObjectKeyStringColor(0.337254912f, 0.725490212f, 0.784313798f, 1.0f)
	, StringColor(0.337254912f, 0.725490212f, 0.784313798f, 1.0f)
	, BoolColor(0.600000024f, 0.501960814f, 1.0f, 1.0f)
	, NilColor(0.549019635f, 0.572549045f, 0.576470613f, 1.0f)
	, NumberColor(0.600000024f, 0.501960814f, 1.0f, 1.0f)
	, FunctionColor(0.996078491f, 0.552941203f, 0.349019617f, 1.0f)
	, NativeStackTracePrimaryTextColor(1.0f, 0.46274513f, 0.905882418f, 1.0f)
	, NativeStackTraceTextColor(1.0f, 0.741176486f, 0.976470649f, 1.0f)
	, NativeStackTraceTextBackground(0.552941203f, 0.552941203f, 0.996078491f, 0.0392156877f)
	, LuaStackTraceTextDeadScript(0.392156899f, 0.392156899f, 0.392156899f, 1.0f)
	, LuaStackTraceTextFunction(1.0f, 1.0f, 1.0f, 1.0f)
	, LuaStackTraceTextScript(0.392156899f, 0.392156899f, 0.392156899f, 1.0f)
{
	LogLevelColors = {
		FLinearColor(0.870588303f, 0.890196145f, 0.898039281f, 1.0f), // debug
		FLinearColor(0.870588303f, 0.890196145f, 0.898039281f, 1.0f), // print / log
		FLinearColor(1.0f, 0.890196145f, 0.0f, 1.0f),                 // warn
		FLinearColor(1.0f, 0.427451015f, 0.427451015f, 1.0f),         // issue / error
		FLinearColor(1.0f, 0.427451015f, 0.427451015f, 1.0f),
	};
	LogBackgroundLevelColors = {
		FLinearColor(0.870588303f, 0.890196145f, 0.898039281f, 0.0f),
		FLinearColor(0.870588303f, 0.890196145f, 0.898039281f, 0.0f),
		FLinearColor(0.878431439f, 0.745098054f, 0.0f, 0.254901975f),
		FLinearColor(1.0f, 0.0f, 0.0f, 0.231372565f),
		FLinearColor(1.0f, 0.0f, 0.0f, 0.231372565f),
	};
}

// 0x1445ebb40
FLuauScriptLog::~FLuauScriptLog()
{
	PendingEntries.Empty();
	Entries.Empty();
	for (FLuauScriptLogStack* Stack : Stacks)
	{
		delete Stack;
	}
	Stacks.Empty();
	for (FLuauScriptLogSource* Source : Sources)
	{
		delete Source;
	}
	Sources.Empty();
	SourcesByRunner.Empty();
}

// 0x144609a40
FLuauScriptLogSource* FLuauScriptLog::FindOrAddSource(ULuauScriptRunner* Runner, FString Name)
{
	TMap<FString, FLuauScriptLogSource*>& RunnerSources = SourcesByRunner.FindOrAdd(Runner); // 0x1445d7690 (pointer hash)
	if (FLuauScriptLogSource** Found = RunnerSources.Find(Name))
	{
		return *Found;
	}
	FLuauScriptLogSource* Source = new FLuauScriptLogSource();
	Source->Name = Name;
	Source->Runner = Runner;
	if (Runner != nullptr)
	{
		Source->Path = FPaths::Combine(Runner->FolderLocation, Name); // runner +0xE0
	}
	RunnerSources.Add(Name, Source);
	Sources.Add(Source); // +0x50
	return Source;
}

// 0x144603110
FLuauScriptLogStack* FLuauScriptLog::InternStack(FLuauScriptLogSource* Source, lua_State* L, FString& NativeTrace)
{
	TArray<FLuauScriptLogFrame> Frames;
	for (int Level = 1; Level < 10; ++Level)
	{
		lua_Debug Info;
		if (L == nullptr || lua_getinfo(L, Level, "sln", &Info) == 0)
		{
			continue;
		}
		FLuauScriptLogFrame& Frame = Frames.AddDefaulted_GetRef();
		Frame.Name = FString(UTF8_TO_TCHAR(Info.name != nullptr ? Info.name : ""));
		if (Info.what != nullptr && Info.what[0] == 'C' && Info.what[1] == 0)
		{
			Frame.bNative = true;
			Frame.Source = Source;
			Frame.Line = -1;
			NativeTrace += FString::Printf(TEXT("[A2] %hs\n"), Info.name != nullptr ? Info.name : "");
		}
		else
		{
			const FString FrameSource(UTF8_TO_TCHAR(Info.source != nullptr ? Info.source : ""));
			Frame.bNative = false;
			// frames of the Promise library get a runner-less source of their own
			Frame.Source = FrameSource.Find(TEXT("Promise"), ESearchCase::IgnoreCase) == INDEX_NONE ? Source : FindOrAddSource(nullptr, FrameSource);
			Frame.Line = Info.currentline;
		}
	}
	if (FLuauScriptLogStack** Existing = Stacks.Find(Frames)) // +0x60
	{
		return *Existing;
	}
	FLuauScriptLogStack* Stack = new FLuauScriptLogStack(); // 0x1445e5750
	Stack->Frames = MoveTemp(Frames);
	Stacks.Add(Stack); // 0x1445d5c50
	return Stack;
}

// 0x144614390
void FLuauScriptLog::AddValue(FLuauScriptLogSource* Source, uint8 Severity, const FLuauBridgeRef& Value)
{
	lua_State* L = Value.L;
	FLuauScriptLogEntry& Entry = (bDrawing ? PendingEntries : Entries).AddDefaulted_GetRef(); // +0x1B0 while Draw runs, else +0xB0
	Entry.Severity = (ELuauScriptLogSeverity)Severity;
	Entry.Source = Source;
	FString NativeTrace;
	ULuauScriptRunner* Runner = Source->Runner.Get();
	if (!Source->Runner.IsValid() || Runner->bUnknown0C0) // runner +0xC0
	{
		Entry.Stack = InternStack(Source, L, NativeTrace);
	}
	int Type = LUA_TNIL;
	if (L != nullptr)
	{
		lua_rawgeti(L, LUA_REGISTRYINDEX, Value.Ref); // 0x144629ef0
		Type = lua_type(L, -1);
		switch (Type)
		{
		case LUA_TNIL:
			Entry.bIsNil = true;
			break;
		case LUA_TBOOLEAN:
			Entry.Bool = lua_toboolean(L, -1) != 0;
			break;
		case LUA_TNUMBER:
			Entry.Number = (float)lua_tonumber(L, -1); // 0x144625610
			break;
		case LUA_TSTRING:
			Entry.Text = LuauBinding::ToDisplayString(L, -1); // 0x1446298e0
			break;
		case LUA_TLIGHTUSERDATA:
		case LUA_TTABLE:
		case LUA_TFUNCTION:
		case LUA_TUSERDATA:
		case LUA_TTHREAD:
			Entry.Value = FLuaRef::FromStack(L, -1); // counted reference on the main thread
			break;
		default:
			// other types (vectors, buffers) leave an empty entry: shipping resets every field (severity and source included)
			Entry = FLuauScriptLogEntry();
			break;
		}
		lua_pop(L, 1);
	}
	else
	{
		Entry.bIsNil = true;
	}
	if (Severity >= 3)
	{
		const FLuauScriptLogStack* Stack = InternStack(Source, L, NativeTrace);
		FString Trace;
		for (const FLuauScriptLogFrame& Frame : Stack->Frames)
		{
			if (Frame.bNative)
			{
				Trace += FString::Printf(TEXT("[A2] %s\n"), *Frame.Name);
			}
			else
			{
				Trace += FString::Printf(TEXT("%s() %s:%i\n"), *Frame.Name, *Frame.Source->Name, Frame.Line);
			}
		}
		UE_LOG(LogLuau, Error, TEXT("[Error] Stacktrace: \n%s"), *Trace); // LuauLogManager.cpp:155
	}
}

// 0x14461bb20
void FLuauScriptLog::DrawStyleEditor()
{
	if (!bShowStyleEditor)
	{
		return;
	}
	if (ImGui::Begin("Style Editor", &bShowStyleEditor, 0))
	{
		ImGui::ColorEdit4("ObjectKeyStringColor", &ObjectKeyStringColor.R, 0);
		ImGui::ColorEdit4("StringColor", &StringColor.R, 0);
		ImGui::ColorEdit4("BoolColor", &BoolColor.R, 0);
		ImGui::ColorEdit4("NilColor", &NilColor.R, 0);
		ImGui::ColorEdit4("NumberColor", &NumberColor.R, 0);
		ImGui::ColorEdit4("FunctionColor", &FunctionColor.R, 0);
		ImGui::ColorEdit4("LogLevelColors: 0", &LogLevelColors[0].R, 0);
		ImGui::ColorEdit4("LogLevelColors: 1", &LogLevelColors[1].R, 0);
		ImGui::ColorEdit4("LogLevelColors: 2", &LogLevelColors[2].R, 0);
		ImGui::ColorEdit4("LogLevelColors: 3", &LogLevelColors[3].R, 0);
		ImGui::ColorEdit4("LogLevelColors: 4", &LogLevelColors[4].R, 0);
		ImGui::ColorEdit4("LogBackgroundLevelColors: 0", &LogBackgroundLevelColors[0].R, 0);
		ImGui::ColorEdit4("LogBackgroundLevelColors: 1", &LogBackgroundLevelColors[1].R, 0);
		ImGui::ColorEdit4("LogBackgroundLevelColors: 2", &LogBackgroundLevelColors[2].R, 0);
		ImGui::ColorEdit4("LogBackgroundLevelColors: 3", &LogBackgroundLevelColors[3].R, 0);
		ImGui::ColorEdit4("LogBackgroundLevelColors: 4", &LogBackgroundLevelColors[4].R, 0);
		ImGui::ColorEdit4("NativeStackTracePrimaryTextColor", &NativeStackTracePrimaryTextColor.R, 0);
		ImGui::ColorEdit4("NativeStackTraceTextColor", &NativeStackTraceTextColor.R, 0);
		ImGui::ColorEdit4("NativeStackTraceTextBackground", &NativeStackTraceTextBackground.R, 0);
		ImGui::ColorEdit4("LuaStackTraceTextFunction", &LuaStackTraceTextFunction.R, 0);
		ImGui::ColorEdit4("LuaStackTraceTextScript", &LuaStackTraceTextScript.R, 0);
	}
	ImGui::End();
}

// 0x1446141d0: tables, functions, userdata and light userdata can be expanded.
bool FLuauScriptLog::IsExpandable(const FLuaRef& Value) const
{
	const int Type = RefType(Value);
	return Type == LUA_TLIGHTUSERDATA || Type == LUA_TTABLE || Type == LUA_TFUNCTION || Type == LUA_TUSERDATA;
}

// 0x14461b320
void FLuauScriptLog::DrawKey(const FLuaRef& Key)
{
	switch (RefType(Key))
	{
	case LUA_TBOOLEAN:
		ImGui::TextColored(ToImVec4(BoolColor), "%s", TCHAR_TO_UTF8(*RefToString(Key)));
		break;
	case LUA_TNUMBER:
		ImGui::TextColored(ToImVec4(NumberColor), "%s", TCHAR_TO_UTF8(*RefToString(Key)));
		break;
	case LUA_TSTRING:
		ImGui::TextColored(ToImVec4(StringColor), "%s", TCHAR_TO_UTF8(*RefToString(Key)));
		break;
	default:
		ImGui::Text("Unknown");
		break;
	}
}

// 0x14461a0d0
void FLuauScriptLog::DrawValueInline(const FLuaRef& Value, bool bCompact)
{
	switch (RefType(Value))
	{
	case LUA_TNIL:
		ImGui::TextColored(ToImVec4(NilColor), "nil");
		break;
	case LUA_TBOOLEAN:
		ImGui::TextColored(ToImVec4(BoolColor), "%s", TCHAR_TO_UTF8(*RefToString(Value)));
		break;
	case LUA_TNUMBER:
		ImGui::TextColored(ToImVec4(NumberColor), "%s", TCHAR_TO_UTF8(*RefToString(Value)));
		break;
	case LUA_TSTRING:
		ImGui::TextColored(ToImVec4(StringColor), "\"%s\"", TCHAR_TO_UTF8(*RefToString(Value)));
		break;
	case LUA_TTABLE:
	{
		if (bCompact)
		{
			ImGui::Text("{ ... }");
			break;
		}
		ImGui::Text("{");
		ImGui::SameLine();
		int32 Shown = 0;
		const TArray<TPair<FLuaRef, FLuaRef>> TableEntries = GetEntries(Value);
		for (const TPair<FLuaRef, FLuaRef>& Pair : TableEntries)
		{
			if (Shown > 0)
			{
				ImGui::TextUnformatted(", ");
				ImGui::SameLine();
			}
			if (Shown > 4)
			{
				Shown = 5;
				ImGui::Text("... }");
				break;
			}
			ImGui::PushID(Shown++);
			DrawKey(Pair.Key);
			ImGui::SameLine();
			ImGui::TextUnformatted(": ");
			ImGui::SameLine();
			DrawValueInline(Pair.Value, true);
			ImGui::SameLine();
			ImGui::PopID();
		}
		if (Shown <= 4)
		{
			ImGui::Text("}");
		}
		break;
	}
	case LUA_TFUNCTION:
		ImGui::TextColored(ToImVec4(FunctionColor), "f()");
		break;
	case LUA_TUSERDATA:
		ImGui::TextColored(ToImVec4(LogLevelColors[0]), "%s", TCHAR_TO_UTF8(*RefToString(Value)));
		break;
	default:
		ImGui::Text("Unknown");
		break;
	}
}

// 0x144619d10
void FLuauScriptLog::DrawTableRow(const FLuaRef& Key, const FLuaRef& Value)
{
	const int KeyType = RefType(Key);
	const FString KeyText = KeyType == LUA_TSTRING || KeyType == LUA_TNUMBER ? RefToString(Key) : FString();
	if (IsExpandable(Value))
	{
		ImGui::PushID(TCHAR_TO_UTF8(*KeyText));
		const float CursorX = ImGui::GetCursorPosX();
		const bool bOpen = ImGui::TreeNode("");
		ImGui::SameLine(CursorX + ImGui::GetTreeNodeToLabelSpacing(), -1.0f);
		DrawKey(Key);
		ImGui::SameLine();
		ImGui::TextUnformatted(": ");
		ImGui::SameLine();
		DrawValueInline(Value, false);
		if (bOpen)
		{
			DrawValueChildren(Value);
			ImGui::TreePop();
		}
		ImGui::PopID();
		return;
	}
	ImGui::Indent(ImGui::GetTreeNodeToLabelSpacing());
	ImGui::TextColored(ToImVec4(ObjectKeyStringColor), "%s", TCHAR_TO_UTF8(*KeyText));
	ImGui::SameLine();
	ImGui::TextUnformatted(": ");
	ImGui::SameLine();
	DrawValueInline(Value, false);
	ImGui::Unindent(ImGui::GetTreeNodeToLabelSpacing());
}

// 0x14461bd50
void FLuauScriptLog::DrawValueChildren(const FLuaRef& Value)
{
	// a metatable __render(value) draws its own children (0x144601320 under pcall)
	const FLuaRef Render = GetRenderFunction(Value);
	if (Render.IsValid())
	{
		ImGui::Indent(ImGui::GetTreeNodeToLabelSpacing());
		LuauBinding::CallRefWith(Render, FString(), [&Value](lua_State* L)
		{
			lua_rawgeti(L, LUA_REGISTRYINDEX, Value.Ref);
			return 1;
		});
		ImGui::Unindent(ImGui::GetTreeNodeToLabelSpacing());
	}
	if (RefType(Value) == LUA_TTABLE) // 0x1446123b0
	{
		int32 Index = 0;
		for (const TPair<FLuaRef, FLuaRef>& Pair : GetEntries(Value))
		{
			ImGui::PushID(Index++);
			DrawTableRow(Pair.Key, Pair.Value);
			ImGui::PopID();
		}
	}
	if (RefType(Value) == LUA_TFUNCTION) // 0x144612340
	{
		ImGui::Indent(ImGui::GetTreeNodeToLabelSpacing());
		if (ImGui::SmallButton("Call"))
		{
			LuauBinding::CallRef(Value, FString()); // 0x144601710
		}
		ImGui::Unindent(ImGui::GetTreeNodeToLabelSpacing());
	}
}

// 0x14461b590
void FLuauScriptLog::DrawStackTrace(const FLuauScriptLogEntry& Entry, bool bTooltip)
{
	ImGui::PushID("Stack");
	if (Entry.Stack == nullptr)
	{
		ImGui::Text("No Stack Trace Available, Make sure Debugging is enabled for your scripts");
		ImGui::PopID();
		return;
	}
	int32 Index = 0;
	for (const FLuauScriptLogFrame& Frame : Entry.Stack->Frames)
	{
		ImGui::PushID(++Index);
		if (Frame.bNative)
		{
			ImGui::TextColored(ToImVec4(NativeStackTracePrimaryTextColor), "[A2] ");
			ImGui::SameLine();
			ImGui::TextColored(ToImVec4(NativeStackTraceTextColor), "%s", TCHAR_TO_UTF8(*Frame.Name));
		}
		else
		{
			if (!bTooltip)
			{
				if (ImGui::SmallButton("Open"))
				{
					// vscode://file/<full path of <runner FolderLocation>/<script>>:<line>
					const ULuauScriptRunner* Runner = Frame.Source->Runner.Get();
					const FString Directory = Runner != nullptr ? Runner->FolderLocation : FString();
					const FString FullPath = FPaths::ConvertRelativePathToFull(FPaths::Combine(Directory, Frame.Source->Name));
					const FString Url = FString::Printf(TEXT("vscode://file/%s:%i"), *FullPath, Frame.Line);
					FPlatformProcess::LaunchURL(*Url, nullptr, nullptr);
				}
				ImGui::SameLine();
			}
			const FLinearColor& FunctionTextColor = Frame.Source->Runner.IsValid() ? LuaStackTraceTextFunction : LuaStackTraceTextDeadScript;
			ImGui::TextColored(ToImVec4(FunctionTextColor), "%s() ", TCHAR_TO_UTF8(*Frame.Name));
			ImGui::SameLine();
			ImGui::TextColored(ToImVec4(LuaStackTraceTextScript), "%s:%i", TCHAR_TO_UTF8(*Frame.Source->Name), Frame.Line);
		}
		ImGui::PopID();
	}
	ImGui::PopID();
}

// 0x14461a510
void FLuauScriptLog::Draw()
{
	if (ImGui::IsKeyDown(ImGuiMod_Shift) && ImGui::IsKeyDown(ImGuiMod_Alt))
	{
		ImGui::Checkbox("Style Editor", &bShowStyleEditor);
	}
	DrawStyleEditor();
	bDrawing = true; // values logged while drawing (tostring / __render / Call) go to PendingEntries
	ImGui::InputText("Search", 256, GLogSearchText, 0, nullptr, nullptr); // A2ImGui 0x1445c56b0
	if (ImGui::Button("Clear"))
	{
		Entries.Empty();
	}
	ImGui::SameLine(0.0f, -1.0f);
	if (ImGui::Button("Open Log File"))
	{
		const FString Url = FString(TEXT("file://")) + FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectLogDir(), FString(TEXT("A2.log"))));
		FPlatformProcess::LaunchURL(*Url, nullptr, nullptr);
	}
	ImGui::SameLine(0.0f, -1.0f);
	if (ImGui::Button("Open Log Folder"))
	{
		const FString Url = FString(TEXT("file://")) + FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectLogDir()));
		FPlatformProcess::LaunchURL(*Url, nullptr, nullptr);
	}
	ImGui::SameLine(0.0f, -1.0f);
	if (ImGui::Button("Open Scripts Folder"))
	{
		const FString Folder = FPaths::Combine(FPaths::ProjectContentDir(), FString(TEXT("Scripts")), FString(TEXT("Cameras")), FString(TEXT("Behaviors")));
		const FString Url = FString(TEXT("file://")) + FPaths::ConvertRelativePathToFull(Folder);
		FPlatformProcess::LaunchURL(*Url, nullptr, nullptr);
	}
	ImGui::SameLine(0.0f, -1.0f);
	ImGui::Checkbox("Scroll To Bottom", &GLogScrollToBottom);

	ImGui::BeginHorizontal("Main", ImVec2(0.0f, 0.0f), -1.0f);
	ImGui::GetContentRegionAvail(); // shipping reads it and drops the result
	const bool bHasSelection = SelectedEntry >= 0 && SelectedEntry < Entries.Num();
	ImGui::BeginChild("LogText", bHasSelection ? ImVec2(-400.0f, 0.0f) : ImVec2(0.0f, 0.0f), 0, 0); // 400 px for the stack pane
	ImDrawList* DrawList = ImGui::GetWindowDrawList();
	DrawList->ChannelsSplit(2); // _Splitter (+0xA8): 0 = line backgrounds, 1 = text
	DrawList->ChannelsSetCurrent(1);
	const ImGuiStyle& Style = ImGui::GetStyle();
	int32 LineIndex = -1;
	for (FLuauScriptLogEntry& Entry : Entries)
	{
		if (GLogSearchText.Len() > 0
			&& !Entry.Source->Name.Contains(GLogSearchText, ESearchCase::IgnoreCase)
			&& !Entry.Text.Contains(GLogSearchText, ESearchCase::IgnoreCase))
		{
			continue;
		}
		ImGui::PushID(LineIndex++);
		if (ClipListItem(LineIndex)) // A2ImGui 0x1445c4400
		{
			ImGui::BeginHorizontal("LogLine", ImVec2(0.0f, 0.0f), -1.0f);
			const ImVec2 LineStart = ImGui::GetCursorScreenPos();
			if (ImGui::SmallButton("\xef\x83\x85")) // FontAwesome copy glyph
			{
				UE_LOG(LogTemp, Log, TEXT("Copied to clipboard: %s"), *Entry.Text);
				ImGui::SetClipboardText(TCHAR_TO_UTF8(*Entry.Text));
			}
			ImGui::TextColored(SourceColor(Entry.Source->Name, 0.5f), "[%s]:", TCHAR_TO_UTF8(*Entry.Source->Name));
			if (ImGui::IsItemClicked(0))
			{
				SelectedEntry = LineIndex;
			}
			if (ImGui::IsItemHovered(0) && ImGui::BeginTooltip())
			{
				DrawStackTrace(Entry, true);
				ImGui::EndTooltip();
			}
			if (Entry.Value.L != nullptr) // +0x48
			{
				ImGui::BeginVertical("ObjectHolder", ImVec2(0.0f, 0.0f), -1.0f);
				if (IsExpandable(Entry.Value))
				{
					const float CursorX = ImGui::GetCursorPosX();
					const bool bOpen = ImGui::TreeNode("");
					ImGui::SameLine(ImGui::GetTreeNodeToLabelSpacing() + CursorX, -1.0f);
					DrawValueInline(Entry.Value, false);
					if (bOpen)
					{
						DrawValueChildren(Entry.Value);
						ImGui::TreePop();
					}
				}
				ImGui::EndVertical();
			}
			else if (Entry.bIsNil)
			{
				ImGui::TextColored(ToImVec4(NilColor), "nil");
			}
			else if (Entry.Text.Len() > 0)
			{
				ImGui::TextColored(ToImVec4(LogLevelColors[(uint8)Entry.Severity]), "%s", TCHAR_TO_UTF8(*Entry.Text));
			}
			else if (Entry.Bool.IsSet())
			{
				ImGui::TextColored(ToImVec4(BoolColor), "%s", Entry.Bool.GetValue() ? "true" : "false");
			}
			else if (Entry.Number.IsSet())
			{
				ImGui::TextColored(ToImVec4(NumberColor), "%f", (double)Entry.Number.GetValue());
			}
			else
			{
				ImGui::TextColored(ToImVec4(NilColor), "[ unknown ]");
			}
			const ImVec2 LineEnd = ImGui::GetCursorScreenPos();
			ImGui::EndHorizontal();
			const ImVec2 NextLine = ImGui::GetCursorScreenPos();
			const ImVec2 Max(FMath::Max(NextLine.x, LineEnd.x), FMath::Max(NextLine.y, LineEnd.y) - Style.ItemSpacing.y);
			DrawList->ChannelsSetCurrent(0);
			DrawList->AddRectFilled(LineStart, Max, ImGui::ColorConvertFloat4ToU32(ToImVec4(LogBackgroundLevelColors[(uint8)Entry.Severity])), 0.0f, 0);
			DrawList->ChannelsSetCurrent(1);
		}
		ImGui::PopID();
	}
	DrawList->ChannelsMerge();
	AutoScrollToBottom(GLogScrollToBottom); // A2ImGui 0x1445c5cb0
	ImGui::EndChild();
	if (SelectedEntry >= 0 && SelectedEntry < Entries.Num())
	{
		ImGui::BeginChild("SelectedLog", ImVec2(0.0f, 0.0f), ImGuiChildFlags_Border, 0);
		if (ImGui::SmallButton("Close"))
		{
			SelectedEntry = -1;
		}
		ImGui::SeparatorText("Stack Trace");
		if (SelectedEntry != -1)
		{
			DrawStackTrace(Entries[SelectedEntry], false);
		}
		ImGui::EndChild();
	}
	ImGui::EndHorizontal();
	bDrawing = false;
	Entries.Append(MoveTemp(PendingEntries)); // relocated with memmove in shipping
	PendingEntries.Reset();
}
