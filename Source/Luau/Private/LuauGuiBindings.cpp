// @reconstructed
// ULuauVM::BindEngineTypes (0x1445f7ae0): the Luau "Gui" namespace (Dear ImGui widgets for script debug UIs) and the "Icon"
// namespace (990 FontAwesome glyph getters). Each shipping Gui closure carries the VM as upvalue, warns when the VM's
// +0x620 flag is clear (ULuauVM::bUnknown620) and returns the widget's new value (e.g. checkbox 0x1445ddd30 returns the bool,
// sliderFloat 0x1445e1620 returns the float, button 0x1445ddb00 returns "pressed"). Calls are no-ops while no ImGui context
// is current. rangeSlider / timeline / keyframeRow / graphEditor are A2 custom widgets; here they use the closest stock widgets
// (DragFloatRange2, SliderFloat, a text row and PlotLines).
#include "ULuauVM.h"
#include "LuauBinding.h"
#include "imgui.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
#include "lualib.h"
THIRD_PARTY_INCLUDES_END

#include "LuauIconGlyphs.inl"

namespace
{
	bool HasGui()
	{
		return ImGui::GetCurrentContext() != nullptr;
	}

	const char* Label(lua_State* L, int Index = 1)
	{
		const char* Text = lua_tostring(L, Index);
		return Text != nullptr ? Text : "";
	}

	float Number(lua_State* L, int Index, float Default = 0.f)
	{
		return lua_isnumber(L, Index) ? float(lua_tonumber(L, Index)) : Default;
	}

	int ReadFloats(lua_State* L, int Index, float* Out, int Count)
	{
		FVector V;
		FLinearColor C;
		if (Count <= 3 && LuauBinding::ToVector(L, Index, V))
		{
			for (int I = 0; I < Count; ++I) Out[I] = float(V[I]);
			return 1;
		}
		if (Count == 4 && LuauBinding::ToLinearColor(L, Index, C))
		{
			Out[0] = C.R; Out[1] = C.G; Out[2] = C.B; Out[3] = C.A;
			return 2;
		}
		if (lua_istable(L, Index))
		{
			for (int I = 0; I < Count; ++I)
			{
				lua_rawgeti(L, Index, I + 1);
				Out[I] = Number(L, -1);
				lua_pop(L, 1);
			}
		}
		return 0;
	}

	void PushFloats(lua_State* L, const float* Values, int Count, int Kind)
	{
		if (Kind == 1)
		{
			if (Count == 2) LuauBinding::PushVector2(L, FVector2D(Values[0], Values[1]));
			else LuauBinding::PushVector(L, FVector(Values[0], Values[1], Count > 2 ? Values[2] : 0.f));
			return;
		}
		if (Kind == 2)
		{
			LuauBinding::PushLinearColor(L, FLinearColor(Values[0], Values[1], Values[2], Values[3]));
			return;
		}
		lua_createtable(L, Count, 0);
		for (int I = 0; I < Count; ++I)
		{
			lua_pushnumber(L, Values[I]);
			lua_rawseti(L, -2, I + 1);
		}
	}

	int Text(lua_State* L) { if (HasGui()) ImGui::TextUnformatted(Label(L)); return 0; }
	int SeparatorText(lua_State* L) { if (HasGui()) ImGui::SeparatorText(Label(L)); return 0; }
	int SameLine(lua_State* L) { if (HasGui()) ImGui::SameLine(Number(L, 1), Number(L, 2, -1.f)); return 0; }

	int SliderInt(lua_State* L)
	{
		int Value = int(Number(L, 2));
		if (HasGui()) ImGui::SliderInt(Label(L), &Value, int(Number(L, 3)), int(Number(L, 4, 100.f)));
		lua_pushnumber(L, Value);
		return 1;
	}
	int SliderFloat(lua_State* L)
	{
		float Value = Number(L, 2);
		if (HasGui()) ImGui::SliderFloat(Label(L), &Value, Number(L, 3), Number(L, 4, 1.f), "%.3f");
		lua_pushnumber(L, Value);
		return 1;
	}
	template <int N>
	int SliderFloatN(lua_State* L)
	{
		float Values[4] = {};
		const int Kind = ReadFloats(L, 2, Values, N);
		if (HasGui())
		{
			const float Min = Number(L, 3), Max = Number(L, 4, 1.f);
			if (N == 2) ImGui::SliderFloat2(Label(L), Values, Min, Max);
			else if (N == 3) ImGui::SliderFloat3(Label(L), Values, Min, Max);
			else ImGui::SliderFloat4(Label(L), Values, Min, Max);
		}
		PushFloats(L, Values, N, Kind);
		return 1;
	}
	int DragInt(lua_State* L)
	{
		int Value = int(Number(L, 2));
		if (HasGui()) ImGui::DragInt(Label(L), &Value, Number(L, 3, 1.f), int(Number(L, 4)), int(Number(L, 5)));
		lua_pushnumber(L, Value);
		return 1;
	}
	int DragFloat(lua_State* L)
	{
		float Value = Number(L, 2);
		if (HasGui()) ImGui::DragFloat(Label(L), &Value, Number(L, 3, 1.f), Number(L, 4), Number(L, 5), "%.3f");
		lua_pushnumber(L, Value);
		return 1;
	}
	template <int N>
	int DragFloatN(lua_State* L)
	{
		float Values[4] = {};
		const int Kind = ReadFloats(L, 2, Values, N);
		if (HasGui())
		{
			const float Speed = Number(L, 3, 1.f), Min = Number(L, 4), Max = Number(L, 5);
			if (N == 2) ImGui::DragFloat2(Label(L), Values, Speed, Min, Max);
			else if (N == 3) ImGui::DragFloat3(Label(L), Values, Speed, Min, Max);
			else ImGui::DragFloat4(Label(L), Values, Speed, Min, Max);
		}
		PushFloats(L, Values, N, Kind);
		return 1;
	}
	ImVec2 Size(lua_State* L, int Index)
	{
		FVector2D V;
		return LuauBinding::ToVector2(L, Index, V) ? ImVec2(float(V.X), float(V.Y)) : ImVec2(0, 0);
	}
	int VSliderInt(lua_State* L)
	{
		int Value = int(Number(L, 3));
		if (HasGui()) ImGui::VSliderInt(Label(L), Size(L, 2), &Value, int(Number(L, 4)), int(Number(L, 5, 100.f)));
		lua_pushnumber(L, Value);
		return 1;
	}
	int VSliderFloat(lua_State* L)
	{
		float Value = Number(L, 3);
		if (HasGui()) ImGui::VSliderFloat(Label(L), Size(L, 2), &Value, Number(L, 4), Number(L, 5, 1.f));
		lua_pushnumber(L, Value);
		return 1;
	}
	int Button(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::Button(Label(L), Size(L, 2))); return 1; }
	int SmallButton(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::SmallButton(Label(L))); return 1; }
	int Checkbox(lua_State* L)
	{
		bool Value = lua_toboolean(L, 2) != 0;
		if (HasGui()) ImGui::Checkbox(Label(L), &Value);
		lua_pushboolean(L, Value);
		return 1;
	}
	int CollapsingHeader(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::CollapsingHeader(Label(L))); return 1; }
	int TreeNode(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::TreeNode(Label(L))); return 1; }
	int TreePop(lua_State* L) { if (HasGui()) ImGui::TreePop(); return 0; }
	int Indent(lua_State* L) { if (HasGui()) ImGui::Indent(Number(L, 1)); return 0; }
	int Unindent(lua_State* L) { if (HasGui()) ImGui::Unindent(Number(L, 1)); return 0; }
	int Spacing(lua_State* L) { if (HasGui()) ImGui::Spacing(); return 0; }
	int BeginDisabled(lua_State* L) { if (HasGui()) ImGui::BeginDisabled(lua_isnone(L, 1) || lua_toboolean(L, 1) != 0); return 0; }
	int EndDisabled(lua_State* L) { if (HasGui()) ImGui::EndDisabled(); return 0; }
	int PushId(lua_State* L) { if (HasGui()) ImGui::PushID(Label(L)); return 0; }
	int PopId(lua_State* L) { if (HasGui()) ImGui::PopID(); return 0; }
	int InputText(lua_State* L)
	{
		char Buffer[1024];
		FCStringAnsi::Strncpy(Buffer, Label(L, 2), sizeof(Buffer));
		if (HasGui()) ImGui::InputText(Label(L), Buffer, sizeof(Buffer));
		lua_pushstring(L, Buffer);
		return 1;
	}
	int Separator(lua_State* L) { if (HasGui()) ImGui::Separator(); return 0; }
	int NewLine(lua_State* L) { if (HasGui()) ImGui::NewLine(); return 0; }
	int BeginCombo(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::BeginCombo(Label(L), Label(L, 2))); return 1; }
	int EndCombo(lua_State* L) { if (HasGui()) ImGui::EndCombo(); return 0; }
	int IsItemHovered(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::IsItemHovered()); return 1; }
	int Selectable(lua_State* L)
	{
		bool Selected = lua_toboolean(L, 2) != 0;
		const bool bClicked = HasGui() && ImGui::Selectable(Label(L), &Selected);
		lua_pushboolean(L, bClicked);
		return 1;
	}
	int SetItemDefaultFocus(lua_State* L) { if (HasGui()) ImGui::SetItemDefaultFocus(); return 0; }
	int BeginTooltip(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::BeginTooltip()); return 1; }
	int EndTooltip(lua_State* L) { if (HasGui()) ImGui::EndTooltip(); return 0; }
	int SetItemTooltip(lua_State* L) { if (HasGui()) ImGui::SetItemTooltip("%s", Label(L)); return 0; }
	int BeginHorizontal(lua_State* L) { if (HasGui()) ImGui::BeginHorizontal(Label(L)); return 0; }
	int EndHorizontal(lua_State* L) { if (HasGui()) ImGui::EndHorizontal(); return 0; }
	int BeginVertical(lua_State* L) { if (HasGui()) ImGui::BeginVertical(Label(L)); return 0; }
	int EndVertical(lua_State* L) { if (HasGui()) ImGui::EndVertical(); return 0; }
	int BeginListBox(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::BeginListBox(Label(L), Size(L, 2))); return 1; }
	int EndListBox(lua_State* L) { if (HasGui()) ImGui::EndListBox(); return 0; }
	int IsItemActive(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::IsItemActive()); return 1; }
	int IsItemActivated(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::IsItemActivated()); return 1; }
	int IsItemDeactivated(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::IsItemDeactivated()); return 1; }
	int BeginTable(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::BeginTable(Label(L), FMath::Max(1, int(Number(L, 2, 1.f))))); return 1; }
	int EndTable(lua_State* L) { if (HasGui()) ImGui::EndTable(); return 0; }
	int TableNextRow(lua_State* L) { if (HasGui()) ImGui::TableNextRow(); return 0; }
	int TableNextColumn(lua_State* L) { lua_pushboolean(L, HasGui() && ImGui::TableNextColumn()); return 1; }
	int TableSetupColumn(lua_State* L) { if (HasGui()) ImGui::TableSetupColumn(Label(L)); return 0; }
	int TableHeadersRow(lua_State* L) { if (HasGui()) ImGui::TableHeadersRow(); return 0; }
	int RangeSlider(lua_State* L)
	{
		float Low = Number(L, 2), High = Number(L, 3, 1.f);
		if (HasGui()) ImGui::DragFloatRange2(Label(L), &Low, &High, 0.01f, Number(L, 4), Number(L, 5, 1.f));
		lua_pushnumber(L, Low);
		lua_pushnumber(L, High);
		return 2;
	}
	int Timeline(lua_State* L)
	{
		float Time = Number(L, 2);
		if (HasGui()) ImGui::SliderFloat(Label(L), &Time, 0.f, Number(L, 3, 1.f), "%.2f s");
		lua_pushnumber(L, Time);
		return 1;
	}
	int KeyframeRow(lua_State* L)
	{
		if (HasGui())
		{
			FString Keys;
			if (lua_istable(L, 2))
			{
				for (int I = 1, N = lua_objlen(L, 2); I <= N; ++I)
				{
					lua_rawgeti(L, 2, I);
					Keys += FString::Printf(TEXT("%s%.2f"), Keys.IsEmpty() ? TEXT("") : TEXT(", "), Number(L, -1));
					lua_pop(L, 1);
				}
			}
			ImGui::Text("%s: %s", Label(L), TCHAR_TO_UTF8(*Keys));
		}
		lua_pushvalue(L, 2);
		return 1;
	}
	int GraphEditor(lua_State* L)
	{
		if (HasGui() && lua_istable(L, 2))
		{
			TArray<float> Values;
			for (int I = 1, N = lua_objlen(L, 2); I <= N; ++I)
			{
				lua_rawgeti(L, 2, I);
				FVector2D Point;
				Values.Add(LuauBinding::ToVector2(L, -1, Point) ? float(Point.Y) : Number(L, -1));
				lua_pop(L, 1);
			}
			ImGui::PlotLines(Label(L), Values.GetData(), Values.Num(), 0, nullptr, FLT_MAX, FLT_MAX, Size(L, 3));
		}
		lua_pushvalue(L, 2);
		return 1;
	}
}

// 0x1445f7ae0
void ULuauVM::BindEngineTypes()
{
	static const luaL_Reg GuiFunctions[] = {
		{"text", Text}, {"separatorText", SeparatorText}, {"sameLine", SameLine}, {"sliderInt", SliderInt}, {"sliderFloat", SliderFloat},
		{"sliderFloat2", SliderFloatN<2>}, {"sliderFloat3", SliderFloatN<3>}, {"sliderFloat4", SliderFloatN<4>}, {"dragInt", DragInt},
		{"dragFloat", DragFloat}, {"dragFloat2", DragFloatN<2>}, {"dragFloat3", DragFloatN<3>}, {"dragFloat4", DragFloatN<4>},
		{"vSliderInt", VSliderInt}, {"vSliderFloat", VSliderFloat}, {"button", Button}, {"smallButton", SmallButton},
		{"checkbox", Checkbox}, {"collapsingHeader", CollapsingHeader}, {"treeNode", TreeNode}, {"treePop", TreePop},
		{"indent", Indent}, {"unindent", Unindent}, {"spacing", Spacing}, {"beginDisabled", BeginDisabled},
		{"endDisabled", EndDisabled}, {"pushId", PushId}, {"popId", PopId}, {"inputText", InputText}, {"separator", Separator},
		{"newLine", NewLine}, {"beginCombo", BeginCombo}, {"endCombo", EndCombo}, {"isItemHovered", IsItemHovered},
		{"selectable", Selectable}, {"setItemDefaultFocus", SetItemDefaultFocus}, {"beginTooltip", BeginTooltip},
		{"endTooltip", EndTooltip}, {"setItemTooltip", SetItemTooltip}, {"beginHorizontal", BeginHorizontal},
		{"endHorizontal", EndHorizontal}, {"beginVertical", BeginVertical}, {"endVertical", EndVertical},
		{"beginListBox", BeginListBox}, {"endListBox", EndListBox}, {"isItemActive", IsItemActive},
		{"isItemActivated", IsItemActivated}, {"isItemDeactivated", IsItemDeactivated}, {"beginTable", BeginTable},
		{"endTable", EndTable}, {"tableNextRow", TableNextRow}, {"tableNextColumn", TableNextColumn},
		{"tableSetupColumn", TableSetupColumn}, {"tableHeadersRow", TableHeadersRow}, {"rangeSlider", RangeSlider},
		{"timeline", Timeline}, {"keyframeRow", KeyframeRow}, {"graphEditor", GraphEditor}, {nullptr, nullptr},
	};

	lua_State* State = L;
	lua_getglobal(State, "_G");
	lua_createtable(State, 0, int(UE_ARRAY_COUNT(GuiFunctions)));
	for (const luaL_Reg* Reg = GuiFunctions; Reg->name != nullptr; ++Reg)
	{
		lua_pushcfunction(State, Reg->func, Reg->name);
		lua_setfield(State, -2, Reg->name);
	}
	lua_setfield(State, -2, "Gui");

	lua_createtable(State, 0, int(UE_ARRAY_COUNT(GLuauIconGlyphs)));
	for (const FLuauIconGlyph& Glyph : GLuauIconGlyphs)
	{
		lua_pushstring(State, Glyph.Utf8);
		lua_setfield(State, -2, Glyph.Name);
	}
	lua_setfield(State, -2, "Icon");
	lua_pop(State, 1);
}
