#include "EditorUI.h"

#include "imgui.h"
#include "imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <map>

#include "ThirdParty/nlohmann/json.hpp"

namespace
{
	constexpr double DegToRad = 0.017453292519943295;
	using json = nlohmann::ordered_json;

	// std::string text fields (ImGuiInputTextFlags_CallbackResize)
	int ResizeCallback(ImGuiInputTextCallbackData* Data)
	{
		if (Data->EventFlag == ImGuiInputTextFlags_CallbackResize)
		{
			std::string* Text = static_cast<std::string*>(Data->UserData);
			Text->resize((size_t)Data->BufTextLen);
			Data->Buf = Text->data();
		}
		return 0;
	}
	bool InputTextStd(const char* Label, std::string* Text, ImGuiInputTextFlags Flags = 0)
	{
		return ImGui::InputText(Label, Text->data(), Text->capacity() + 1, Flags | ImGuiInputTextFlags_CallbackResize, ResizeCallback, Text);
	}
	bool InputTextMultilineStd(const char* Label, std::string* Text, const ImVec2& Size, ImGuiInputTextFlags Flags = 0)
	{
		return ImGui::InputTextMultiline(Label, Text->data(), Text->capacity() + 1, Size, Flags | ImGuiInputTextFlags_CallbackResize, ResizeCallback, Text);
	}

	// one JSON value as an editable tree row; returns true when a committed edit changed it (text / number fields commit on deactivation)
	bool EditJson(json& Node, const std::string& Label, int Depth = 0)
	{
		bool bChanged = false;
		ImGui::PushID(Label.c_str());
		if (Node.is_object() || Node.is_array())
		{
			const bool bOpen = ImGui::TreeNodeEx("##Node", Depth == 0 ? ImGuiTreeNodeFlags_DefaultOpen : 0, "%s %s", Label.c_str(), Node.is_array() ? "[ ]" : "{ }");
			if (bOpen)
			{
				std::string Erase;
				int EraseIndex = -1;
				int Index = 0;
				if (Node.is_object())
				{
					for (auto& Item : Node.items())
					{
						if (ImGui::SmallButton(("x##Del" + Item.key()).c_str())) Erase = Item.key();
						ImGui::SameLine();
						bChanged |= EditJson(Item.value(), Item.key(), Depth + 1);
					}
				}
				else
				{
					for (json& Element : Node)
					{
						if (ImGui::SmallButton(("x##Del" + std::to_string(Index)).c_str())) EraseIndex = Index;
						ImGui::SameLine();
						bChanged |= EditJson(Element, "[" + std::to_string(Index) + "]", Depth + 1);
						++Index;
					}
				}
				if (!Erase.empty()) { Node.erase(Erase); bChanged = true; }
				if (EraseIndex >= 0) { Node.erase((size_t)EraseIndex); bChanged = true; }
				// add a field / element: name (objects) + type
				static char NewKey[96] = {};
				static int NewType = 0;
				if (ImGui::SmallButton("+ Add"))
				{
					ImGui::OpenPopup("##AddField");
				}
				if (ImGui::BeginPopup("##AddField"))
				{
					if (Node.is_object())
					{
						ImGui::SetNextItemWidth(200.f);
						ImGui::InputTextWithHint("##Key", "name", NewKey, sizeof(NewKey));
					}
					static const char* Types[] = { "Bool", "Number", "String", "Object", "Array" };
					ImGui::SetNextItemWidth(200.f);
					ImGui::Combo("##Type", &NewType, Types, 5);
					if (ImGui::Button("Add") && (Node.is_array() || NewKey[0] != 0))
					{
						json Value = NewType == 0 ? json(false) : NewType == 1 ? json(0) : NewType == 2 ? json("") : NewType == 3 ? json::object() : json::array();
						if (Node.is_object()) Node[NewKey] = Value; else Node.push_back(Value);
						NewKey[0] = 0;
						bChanged = true;
						ImGui::CloseCurrentPopup();
					}
					ImGui::EndPopup();
				}
				ImGui::TreePop();
			}
		}
		else
		{
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(Label.c_str());
			ImGui::SameLine(std::max(ImGui::GetCursorPosX(), 220.f));
			ImGui::SetNextItemWidth(-FLT_MIN);
			if (Node.is_boolean())
			{
				bool Value = Node.get<bool>();
				if (ImGui::Checkbox("##Value", &Value)) { Node = Value; bChanged = true; }
			}
			else if (Node.is_number())
			{
				double Value = Node.get<double>();
				ImGui::InputDouble("##Value", &Value, 0.0, 0.0, "%.6g");
				if (ImGui::IsItemDeactivatedAfterEdit())
				{
					if (Node.is_number_integer() && Value == std::floor(Value)) Node = (int64_t)Value; else Node = Value;
					bChanged = true;
				}
			}
			else if (Node.is_string())
			{
				static std::map<ImGuiID, std::string> Editing; // the text being typed, per field
				const ImGuiID Id = ImGui::GetID("##Value");
				auto Found = Editing.find(Id);
				std::string& Text = Found != Editing.end() ? Found->second : (Editing[Id] = Node.get<std::string>());
				InputTextStd("##Value", &Text);
				if (ImGui::IsItemDeactivatedAfterEdit()) { Node = Text; bChanged = true; }
				if (!ImGui::IsItemActive()) Editing.erase(Id);
			}
			else
			{
				ImGui::TextDisabled("null");
			}
		}
		ImGui::PopID();
		return bChanged;
	}

	// palette sampled from the shipping editor screenshots
	const ImVec4 ColText(0.85f, 0.85f, 0.87f, 1.f);
	const ImVec4 ColTextDim(0.45f, 0.45f, 0.50f, 1.f);
	const ImVec4 ColWindow(0.075f, 0.075f, 0.085f, 1.f);
	const ImVec4 ColPanel(0.10f, 0.10f, 0.115f, 1.f);
	const ImVec4 ColFrame(0.15f, 0.15f, 0.17f, 1.f);
	const ImVec4 ColFrameHover(0.20f, 0.20f, 0.24f, 1.f);
	const ImVec4 ColButton(0.24f, 0.23f, 0.34f, 1.f);
	const ImVec4 ColButtonHover(0.34f, 0.32f, 0.50f, 1.f);
	const ImVec4 ColAccent(0.47f, 0.44f, 0.72f, 1.f);      // active toolbar mode / active tab
	const ImVec4 ColSelection(0.27f, 0.26f, 0.40f, 1.f);   // selected hierarchy rows
	const ImU32 ColLive = IM_COL32(222, 46, 56, 255);
	const ImU32 ColSelectedOutline = IM_COL32(255, 205, 40, 255);

	void Dot(ImDrawList* List, ImVec2 P, ImU32 Col) { List->AddRectFilled(P, ImVec2(P.x + 2, P.y + 2), Col); }

	// the drag grip at the left of every hierarchy row (2 x 3 dots)
	void DrawGrip(ImDrawList* List, ImVec2 Min, float Height)
	{
		const ImU32 Col = IM_COL32(95, 95, 110, 255);
		const float Y0 = Min.y + Height * 0.5f - 5.f;
		for (int Row = 0; Row < 3; ++Row)
		{
			Dot(List, ImVec2(Min.x + 4, Y0 + Row * 4.f), Col);
			Dot(List, ImVec2(Min.x + 8, Y0 + Row * 4.f), Col);
		}
	}

	void DrawFolderIcon(ImDrawList* List, ImVec2 P, ImU32 Col)
	{
		List->AddRectFilled(ImVec2(P.x, P.y + 2), ImVec2(P.x + 5, P.y + 4), Col, 1.f);
		List->AddRectFilled(ImVec2(P.x, P.y + 3), ImVec2(P.x + 12, P.y + 11), Col, 1.f);
	}

	void DrawLockIcon(ImDrawList* List, ImVec2 C, ImU32 Col)
	{
		List->AddRect(ImVec2(C.x - 3, C.y - 7), ImVec2(C.x + 3, C.y - 1), Col, 3.f, 0, 1.5f);
		List->AddRectFilled(ImVec2(C.x - 5, C.y - 2), ImVec2(C.x + 5, C.y + 5), Col, 1.f);
	}

	bool ToolButton(const char* Label, bool bActive)
	{
		if (bActive)
		{
			ImGui::PushStyleColor(ImGuiCol_Button, ColAccent);
		}
		const bool bPressed = ImGui::Button(Label);
		if (bActive)
		{
			ImGui::PopStyleColor();
		}
		return bPressed;
	}

	void RightLabel(const char* Text)
	{
		ImGui::SameLine();
		ImGui::TextUnformatted(Text);
	}

	double Snap(double Value, double Step) { return Step > 0.0 ? std::round(Value / Step) * Step : Value; }

	unsigned int ObjectColor(const EditorObject& Object)
	{
		const std::string& T = Object.PrefabType;
		if (T.find("Catwalk") != std::string::npos) return IM_COL32(214, 30, 176, 255);
		if (T.find("Boost") != std::string::npos) return IM_COL32(255, 176, 79, 255);
		if (T.rfind("aa_se_SM_", 0) == 0 || T.rfind("SM_", 0) == 0) return IM_COL32(150, 140, 200, 255);
		return IM_COL32(96, 208, 96, 255);
	}
}

A2EditorUI::A2EditorUI(IEditorModel& InModel)
	: Model(InModel)
{
}

void A2EditorUI::ApplyStyle()
{
	ImGuiStyle& Style = ImGui::GetStyle();
	Style.WindowRounding = 0.f;
	Style.ChildRounding = 0.f;
	Style.FrameRounding = 2.f;
	Style.GrabRounding = 2.f;
	Style.TabRounding = 2.f;
	Style.PopupRounding = 2.f;
	Style.ScrollbarRounding = 2.f;
	Style.WindowBorderSize = 1.f;
	Style.FrameBorderSize = 0.f;
	Style.WindowPadding = ImVec2(8, 6);
	Style.FramePadding = ImVec2(8, 4);
	Style.ItemSpacing = ImVec2(8, 6);
	Style.ItemInnerSpacing = ImVec2(6, 4);
	Style.IndentSpacing = 16.f;
	Style.TabBarBorderSize = 1.f;

	ImVec4* C = Style.Colors;
	C[ImGuiCol_Text] = ColText;
	C[ImGuiCol_TextDisabled] = ColTextDim;
	C[ImGuiCol_WindowBg] = ColWindow;
	C[ImGuiCol_ChildBg] = ImVec4(0, 0, 0, 0);
	C[ImGuiCol_PopupBg] = ImVec4(0.09f, 0.09f, 0.11f, 0.98f);
	C[ImGuiCol_Border] = ImVec4(0.20f, 0.20f, 0.24f, 1.f);
	C[ImGuiCol_FrameBg] = ColFrame;
	C[ImGuiCol_FrameBgHovered] = ColFrameHover;
	C[ImGuiCol_FrameBgActive] = ImVec4(0.24f, 0.23f, 0.32f, 1.f);
	C[ImGuiCol_TitleBg] = ColPanel;
	C[ImGuiCol_TitleBgActive] = ColPanel;
	C[ImGuiCol_TitleBgCollapsed] = ColPanel;
	C[ImGuiCol_MenuBarBg] = ImVec4(0.06f, 0.06f, 0.07f, 1.f);
	C[ImGuiCol_ScrollbarBg] = ImVec4(0.06f, 0.06f, 0.07f, 1.f);
	C[ImGuiCol_ScrollbarGrab] = ImVec4(0.24f, 0.24f, 0.28f, 1.f);
	C[ImGuiCol_CheckMark] = ImVec4(0.62f, 0.58f, 0.95f, 1.f);
	C[ImGuiCol_SliderGrab] = ColAccent;
	C[ImGuiCol_Button] = ColButton;
	C[ImGuiCol_ButtonHovered] = ColButtonHover;
	C[ImGuiCol_ButtonActive] = ColAccent;
	C[ImGuiCol_Header] = ColSelection;
	C[ImGuiCol_HeaderHovered] = ImVec4(0.22f, 0.21f, 0.32f, 1.f);
	C[ImGuiCol_HeaderActive] = ColAccent;
	C[ImGuiCol_Separator] = ImVec4(0.24f, 0.24f, 0.28f, 1.f);
	C[ImGuiCol_Tab] = ColPanel;
	C[ImGuiCol_TabHovered] = ColButtonHover;
	C[ImGuiCol_TabActive] = ImVec4(0.30f, 0.29f, 0.45f, 1.f);
	C[ImGuiCol_TabUnfocused] = ColPanel;
	C[ImGuiCol_TabUnfocusedActive] = ImVec4(0.24f, 0.23f, 0.36f, 1.f);
	C[ImGuiCol_DockingPreview] = ImVec4(0.47f, 0.44f, 0.72f, 0.5f);
	C[ImGuiCol_DockingEmptyBg] = ColWindow;
	C[ImGuiCol_TableHeaderBg] = ColPanel;
	C[ImGuiCol_TableBorderStrong] = ImVec4(0.22f, 0.22f, 0.26f, 1.f);
	C[ImGuiCol_TableBorderLight] = ImVec4(0.18f, 0.18f, 0.21f, 1.f);
	C[ImGuiCol_NavHighlight] = ColAccent;
}

std::vector<std::string> A2EditorUI::SelectedIds() const
{
	return std::vector<std::string>(Selection.begin(), Selection.end());
}

EditorObject* A2EditorUI::Primary()
{
	for (EditorObject& Object : Model.GetObjects())
	{
		if (Object.Id == LastClicked && Selection.count(Object.Id) != 0)
		{
			return &Object;
		}
	}
	for (EditorObject& Object : Model.GetObjects())
	{
		if (Selection.count(Object.Id) != 0)
		{
			return &Object;
		}
	}
	return nullptr;
}

void A2EditorUI::Draw(float DeltaTime)
{
	ImGuiIO& IO = ImGui::GetIO();
	if (!IO.WantTextInput)
	{
		if (IO.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Z)) Model.Undo();
		if (IO.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Y)) Model.Redo();
		if (IO.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_S)) { std::string E; if (!Model.Save(E)) Model.Log(E); }
		if (IO.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_D) && !Selection.empty())
		{
			const std::vector<std::string> NewIds = Model.DuplicateObjects(SelectedIds());
			Selection = std::set<std::string>(NewIds.begin(), NewIds.end());
		}
		if (ImGui::IsKeyPressed(ImGuiKey_Delete) && !Selection.empty() && !bLocked)
		{
			Model.DeleteObjects(SelectedIds());
			Selection.clear();
		}
	}
	DrawMenuBar();
	DrawDockSpace();
	DrawHierarchy();
	DrawGamemodes();
	DrawToolBar();
	DrawViewport(DeltaTime);
	DrawTransformWindow();
	DrawInspector();
	DrawScripts();
	DrawAssets();
	DrawHistory();
	DrawConsole();
	DrawScriptEditors();
	DrawPopups();
}

// ---------------------------------------------------------------- menu bar
void A2EditorUI::DrawMenuBar()
{
	if (!ImGui::BeginMainMenuBar())
	{
		return;
	}
	if (ImGui::BeginMenu("File"))
	{
		if (ImGui::MenuItem("Save", "Ctrl+S")) { std::string E; if (!Model.Save(E)) Model.Log(E); }
		if (ImGui::MenuItem("Reload")) { std::string E; const std::string P = Model.GetLevelPath(); if (!Model.Load(P, E)) Model.Log(E); Selection.clear(); }
		ImGui::Separator();
		if (ImGui::MenuItem("Exit")) bQuit = true;
		ImGui::EndMenu();
	}
	if (ImGui::BeginMenu("Edit"))
	{
		if (ImGui::MenuItem("Undo", "Ctrl+Z")) Model.Undo();
		if (ImGui::MenuItem("Redo", "Ctrl+Y")) Model.Redo();
		ImGui::Separator();
		if (ImGui::MenuItem("Duplicate", "Ctrl+D", false, !Selection.empty())) { const auto N = Model.DuplicateObjects(SelectedIds()); Selection = std::set<std::string>(N.begin(), N.end()); }
		if (ImGui::MenuItem("Delete", "Del", false, !Selection.empty())) { Model.DeleteObjects(SelectedIds()); Selection.clear(); }
		if (ImGui::MenuItem("Select All")) { for (const EditorObject& O : Model.GetObjects()) Selection.insert(O.Id); }
		ImGui::EndMenu();
	}
	if (ImGui::BeginMenu("Prefab"))
	{
		// a prefab of the editor = a template (LevelDefinitions/Presets): the selection saved as one, spawned as a folder of objects
		if (ImGui::MenuItem("Create Prefab From Selection", nullptr, false, !Selection.empty())) bOpenTemplatePopup = true;
		if (ImGui::MenuItem("Break Prefab", nullptr, false, !Selection.empty())) Model.SetFolder(SelectedIds(), std::string());
		if (ImGui::BeginMenu("Spawn Prefab"))
		{
			bool bAny = false;
			for (const EditorAsset& Asset : Model.GetAssets())
			{
				if (Asset.Category != "Templates") continue;
				bAny = true;
				if (ImGui::MenuItem(Asset.Name.c_str()))
				{
					const std::vector<std::string> Ids = Model.SpawnTemplate(Asset, CameraAheadLocal(1500.0));
					Selection = std::set<std::string>(Ids.begin(), Ids.end());
				}
			}
			if (!bAny) ImGui::MenuItem("(no templates)", nullptr, false, false);
			ImGui::EndMenu();
		}
		ImGui::EndMenu();
	}
	if (ImGui::BeginMenu("Tools"))
	{
		ImGui::MenuItem("Transform Window", nullptr, &bShowTransformWindow);
		ImGui::MenuItem("Snapping", nullptr, &bSnapping);
		ImGui::EndMenu();
	}
	if (ImGui::BeginMenu("Layout"))
	{
		if (ImGui::MenuItem("Reset Layout")) bLayoutBuilt = false;
		ImGui::Separator();
		// ProggyClean is a 13 px pixel font: only whole multiples stay sharp
		for (int Scale = 1; Scale <= 3; ++Scale)
		{
			char Label[32];
			snprintf(Label, sizeof(Label), "UI Scale %dx", Scale);
			if (ImGui::MenuItem(Label, nullptr, CurrentUiScale == Scale)) RequestedUiScale = Scale;
		}
		ImGui::EndMenu();
	}
	if (ImGui::BeginMenu("Help"))
	{
		ImGui::MenuItem("A2 Level Editor", nullptr, false, false);
		ImGui::Separator();
		ImGui::MenuItem("Fly: hold right mouse + WASD / QE, wheel = speed", nullptr, false, false);
		ImGui::MenuItem("Select: click (Ctrl = add), double-click a row = frame", nullptr, false, false);
		ImGui::MenuItem("Gizmo: W move, E rotate, R scale", nullptr, false, false);
		ImGui::MenuItem("Ctrl+S save, Ctrl+Z / Ctrl+Y undo / redo, Ctrl+D duplicate, Del delete", nullptr, false, false);
		ImGui::MenuItem("Assets: double-click or drag into the viewport to spawn", nullptr, false, false);
		ImGui::MenuItem("Console: type help", nullptr, false, false);
		ImGui::EndMenu();
	}
	if (ImGui::BeginMenu("Scripts"))
	{
		if (ImGui::MenuItem("Recompile All Scripts")) Model.RecompileAllScripts();
		if (ImGui::MenuItem("Recompile Selection", nullptr, false, !Selection.empty())) Model.RecompileScripts(SelectedIds());
		ImGui::Separator();
		if (ImGui::MenuItem("New Script...")) { bOpenNewScriptPopup = true; AddScriptTarget.clear(); }
		if (ImGui::BeginMenu("Open Script"))
		{
			const std::vector<std::string> Files = Model.ListScriptFiles();
			for (const std::string& File : Files) if (ImGui::MenuItem(File.c_str())) OpenScriptEditor(File);
			if (Files.empty()) ImGui::MenuItem("(no scripts)", nullptr, false, false);
			ImGui::EndMenu();
		}
		if (ImGui::MenuItem("Open Scripts Folder", nullptr, false, (bool)OpenExternalHook)) OpenExternalHook(Model.GetScriptsFolder());
		ImGui::EndMenu();
	}
	// level title: file icon + path
	ImGui::Dummy(ImVec2(4, 0));
	const ImVec2 IconPos = ImGui::GetCursorScreenPos();
	ImDrawList* List = ImGui::GetWindowDrawList();
	List->AddRectFilled(ImVec2(IconPos.x, IconPos.y + 3), ImVec2(IconPos.x + 8, IconPos.y + 13), IM_COL32(110, 110, 125, 255), 1.f);
	ImGui::Dummy(ImVec2(10, 0));
	ImGui::TextDisabled("%s", Model.GetLevelTitle().c_str());

	ImGui::EndMainMenuBar();
}

// ---------------------------------------------------------------- dock space and default layout
void A2EditorUI::BuildDefaultLayout(unsigned int DockspaceId)
{
	ImGui::DockBuilderRemoveNode(DockspaceId);
	ImGui::DockBuilderAddNode(DockspaceId, ImGuiDockNodeFlags_DockSpace);
	ImGui::DockBuilderSetNodeSize(DockspaceId, ImGui::GetMainViewport()->WorkSize);

	ImGuiID Main = DockspaceId;
	ImGuiID Bottom = ImGui::DockBuilderSplitNode(Main, ImGuiDir_Down, 0.20f, nullptr, &Main);
	ImGuiID Left = ImGui::DockBuilderSplitNode(Main, ImGuiDir_Left, 0.20f, nullptr, &Main);
	ImGuiID Right = ImGui::DockBuilderSplitNode(Main, ImGuiDir_Right, 0.245f, nullptr, &Main);
	const float ToolBarRatio = std::max(0.06f, (ImGui::GetFrameHeight() * 2.f + 16.f) / std::max(ImGui::GetMainViewport()->WorkSize.y * 0.8f, 1.f));
	ImGuiID Top = ImGui::DockBuilderSplitNode(Main, ImGuiDir_Up, ToolBarRatio, nullptr, &Main);

	ImGui::DockBuilderDockWindow("Hierarchy", Left);
	ImGui::DockBuilderDockWindow("Gamemodes", Left);
	ImGui::DockBuilderDockWindow("Tool Bar", Top);
	if (!bGameViewport)
	{
		ImGui::DockBuilderDockWindow("Viewport", Main); // in-game the central node stays empty (pass-through) and the viewport floats over it
	}
	ImGui::DockBuilderDockWindow("Inspector", Right);
	ImGui::DockBuilderDockWindow("Scripts", Right);
	ImGui::DockBuilderDockWindow("Assets", Bottom);
	ImGui::DockBuilderDockWindow("History Timeline", Bottom);
	ImGui::DockBuilderDockWindow("Console", Bottom);
	ImGui::DockBuilderFinish(DockspaceId);
}

void A2EditorUI::DrawDockSpace()
{
	const ImGuiViewport* Viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(Viewport->WorkPos);
	ImGui::SetNextWindowSize(Viewport->WorkSize);
	ImGui::SetNextWindowViewport(Viewport->ID);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
	const ImGuiWindowFlags Flags = ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize
		| ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
	ImGui::Begin("##EditorHost", nullptr, Flags | (bGameViewport ? ImGuiWindowFlags_NoBackground : 0));
	ImGui::PopStyleVar(2);
	const ImGuiID DockspaceId = ImGui::GetID("A2EditorDockSpace");
	DockspaceNodeId = DockspaceId;
	if (!bLayoutBuilt)
	{
		bLayoutBuilt = true;
		if (ImGui::DockBuilderGetNode(DockspaceId) == nullptr || ImGui::GetIO().IniFilename == nullptr || true)
		{
			BuildDefaultLayout(DockspaceId);
		}
	}
	ImGui::DockSpace(DockspaceId, ImVec2(0, 0), bGameViewport ? ImGuiDockNodeFlags_PassthruCentralNode : ImGuiDockNodeFlags_None);
	ImGui::End();
}

// ---------------------------------------------------------------- hierarchy
void A2EditorUI::DrawHierarchy()
{
	if (!ImGui::Begin("Hierarchy"))
	{
		ImGui::End();
		return;
	}
	ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 70.f);
	ImGui::InputText("##HierarchySearch", HierarchySearch, sizeof(HierarchySearch));
	RightLabel("Search");

	std::vector<EditorObject>& Objects = Model.GetObjects();
	std::string Filter = HierarchySearch;
	std::transform(Filter.begin(), Filter.end(), Filter.begin(), ::tolower);
	auto Matches = [&Filter](const EditorObject& O)
	{
		if (Filter.empty()) return true;
		std::string Name = O.Name;
		std::transform(Name.begin(), Name.end(), Name.begin(), ::tolower);
		return Name.find(Filter) != std::string::npos;
	};

	// display order: folders (in first-seen order) then root objects; the visible order drives shift-range selection
	std::vector<std::string> Folders;
	for (const EditorObject& O : Objects)
	{
		if (!O.Folder.empty() && std::find(Folders.begin(), Folders.end(), O.Folder) == Folders.end())
		{
			Folders.push_back(O.Folder);
		}
	}
	std::vector<std::string> VisibleOrder;

	ImGui::BeginChild("##HierarchyList", ImVec2(0, 0), ImGuiChildFlags_None);
	ImDrawList* List = ImGui::GetWindowDrawList();
	auto Row = [&](EditorObject& O, float Indent)
	{
		VisibleOrder.push_back(O.Id);
		ImGui::PushID(O.Id.c_str());
		const ImVec2 RowMin = ImGui::GetCursorScreenPos();
		const bool bSelected = Selection.count(O.Id) != 0;
		ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 16.f + Indent);
		if (!O.bInteractable)
		{
			ImGui::PushStyleColor(ImGuiCol_Text, ColTextDim);
		}
		if (ImGui::Selectable(O.Name.c_str(), bSelected, ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_AllowDoubleClick))
		{
			const ImGuiIO& IO = ImGui::GetIO();
			if (IO.KeyShift && !LastClicked.empty())
			{
				// range over the current visible order
				auto From = std::find(VisibleOrder.begin(), VisibleOrder.end(), LastClicked);
				if (From != VisibleOrder.end())
				{
					for (auto It = From; It != VisibleOrder.end(); ++It) Selection.insert(*It);
				}
				else
				{
					Selection.insert(O.Id);
				}
			}
			else if (IO.KeyCtrl)
			{
				if (bSelected) Selection.erase(O.Id); else Selection.insert(O.Id);
				LastClicked = O.Id;
			}
			else
			{
				Selection = { O.Id };
				LastClicked = O.Id;
			}
			if (ImGui::IsMouseDoubleClicked(0))
			{
				// frame the object
				double OW[3]; Model.LocalToWorld(O.Position, OW); CamPos[0] = OW[0] - 1500.0 * std::cos(CamYaw * DegToRad);
				CamPos[1] = OW[1] - 1500.0 * std::sin(CamYaw * DegToRad);
				CamPos[2] = OW[2] + 900.0;
			}
		}
		if (!O.bInteractable)
		{
			ImGui::PopStyleColor();
		}
		if (ImGui::BeginDragDropSource())
		{
			ImGui::SetDragDropPayload("A2_OBJECT", O.Id.c_str(), O.Id.size() + 1);
			ImGui::TextUnformatted(O.Name.c_str());
			ImGui::EndDragDropSource();
		}
		DrawGrip(List, RowMin, ImGui::GetTextLineHeight());
		ImGui::PopID();
	};

	for (const std::string& Folder : Folders)
	{
		const ImVec2 P = ImGui::GetCursorScreenPos();
		ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 16.f);
		const bool bOpen = ImGui::TreeNodeEx(Folder.c_str(), ImGuiTreeNodeFlags_SpanAvailWidth, "     %s", Folder.c_str());
		DrawGrip(List, P, ImGui::GetTextLineHeight());
		DrawFolderIcon(List, ImVec2(P.x + 38.f, P.y + 2.f), IM_COL32(200, 160, 90, 255));
		if (bOpen)
		{
			for (EditorObject& O : Objects)
			{
				if (O.Folder == Folder && Matches(O)) Row(O, 12.f);
			}
			ImGui::TreePop();
		}
	}
	for (EditorObject& O : Objects)
	{
		if (O.Folder.empty() && Matches(O)) Row(O, 30.f);
	}
	if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(0) && !ImGui::IsAnyItemHovered())
	{
		Selection.clear();
	}
	ImGui::EndChild();
	ImGui::End();
}

void A2EditorUI::DrawGamemodes()
{
	if (!ImGui::Begin("Gamemodes"))
	{
		ImGui::End();
		return;
	}
	for (const std::string& Gamemode : Model.GetGamemodes())
	{
		const std::string Current = Model.GetCurrentGamemode();
		const bool bCurrent = Current.empty() ? Model.GetLevelPath().find(Gamemode) != std::string::npos : Current == Gamemode;
		if (ImGui::Selectable(Gamemode.c_str(), bCurrent))
		{
			Model.SelectGamemode(Gamemode);
			Selection.clear();
		}
	}
	ImGui::End();
}

// ---------------------------------------------------------------- tool bar
void A2EditorUI::DrawToolBar()
{
	if (!ImGui::Begin("Tool Bar"))
	{
		ImGui::End();
		return;
	}
	if (ToolButton("Snapping", bSnapping)) bSnapping = !bSnapping;
	ImGui::SameLine();
	if (ImGui::Button("..")) ImGui::OpenPopup("SnapSettings");
	if (ImGui::BeginPopup("SnapSettings"))
	{
		ImGui::SetNextItemWidth(120);
		ImGui::DragFloat("Position snap (cm)", &SnapPosition, 1.f, 1.f, 1000.f, "%.0f");
		ImGui::SetNextItemWidth(120);
		ImGui::DragFloat("Rotation snap (deg)", &SnapRotation, 0.5f, 1.f, 90.f, "%.1f");
		ImGui::EndPopup();
	}
	ImGui::SameLine(0, 16);
	if (ToolButton("Position", Mode == EGizmoMode::Position)) Mode = EGizmoMode::Position;
	ImGui::SameLine();
	if (ToolButton("Rotation", Mode == EGizmoMode::Rotation)) Mode = EGizmoMode::Rotation;
	ImGui::SameLine();
	if (ToolButton("Scale", Mode == EGizmoMode::Scale)) Mode = EGizmoMode::Scale;
	ImGui::SameLine();
	if (ToolButton("Bounds", Mode == EGizmoMode::Bounds)) Mode = EGizmoMode::Bounds;
	ImGui::SameLine(0, 24);
	if (ToolButton(bGlobal ? "Global" : "Local", false)) bGlobal = !bGlobal;
	ImGui::SameLine();
	ImGui::AlignTextToFramePadding();
	ImGui::Text("Speed: %f", FlySpeed);
	ImGui::SameLine(0, 30);
	if (ToolButton(Model.IsGamemodeRunning() ? "Stop Gamemode" : "Start Gamemode", Model.IsGamemodeRunning())) Model.StartGamemode();
	ImGui::SameLine();
	// chat bubble button
	const ImVec2 P = ImGui::GetCursorScreenPos();
	// TODO(mothership): the editor chat is the session chat of the Mothership backend (collaborative editing); offline there is no one to
	// talk to, so the button only reports that
	ImGui::BeginDisabled();
	ImGui::Button("   ##Chat");
	ImGui::EndDisabled();
	if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) ImGui::SetTooltip("Editor chat needs a Mothership session");
	ImDrawList* List = ImGui::GetWindowDrawList();
	List->AddRectFilled(ImVec2(P.x + 7, P.y + 5), ImVec2(P.x + 21, P.y + 14), IM_COL32(220, 220, 230, 255), 4.f);
	List->AddTriangleFilled(ImVec2(P.x + 10, P.y + 13), ImVec2(P.x + 14, P.y + 13), ImVec2(P.x + 9, P.y + 17), IM_COL32(220, 220, 230, 255));
	ImGui::End();
}

// ---------------------------------------------------------------- viewport
bool A2EditorUI::Project(const double World[3], ImVec2& Out) const
{
	if (ProjectHook)
	{
		return ProjectHook(World, Out.x, Out.y);
	}
	const double D[3] = { World[0] - CamPos[0], World[1] - CamPos[1], World[2] - CamPos[2] };
	const double X = D[0] * ViewMatrix[0][0] + D[1] * ViewMatrix[0][1] + D[2] * ViewMatrix[0][2]; // right
	const double Y = D[0] * ViewMatrix[1][0] + D[1] * ViewMatrix[1][1] + D[2] * ViewMatrix[1][2]; // up
	const double Z = D[0] * ViewMatrix[2][0] + D[1] * ViewMatrix[2][1] + D[2] * ViewMatrix[2][2]; // forward
	if (Z < 10.0)
	{
		return false;
	}
	const double Focal = ViewSize[0] * 0.5; // 90 degree horizontal fov
	Out.x = (float)(ViewMin[0] + ViewSize[0] * 0.5 + X / Z * Focal);
	Out.y = (float)(ViewMin[1] + ViewSize[1] * 0.5 - Y / Z * Focal);
	return true;
}

void A2EditorUI::DrawBox(ImDrawList* List, const EditorObject& Object, unsigned int Color, float Thickness)
{
	double Center[3], Extent[3];
	if (BoundsHook && BoundsHook(Object.Id, Center, Extent))
	{
		// the actor's world bounds (in-game)
		ImVec2 P[8];
		bool bAll = true;
		for (int I = 0; I < 8; ++I)
		{
			const double W[3] = { Center[0] + ((I & 1) ? Extent[0] : -Extent[0]), Center[1] + ((I & 2) ? Extent[1] : -Extent[1]), Center[2] + ((I & 4) ? Extent[2] : -Extent[2]) };
			bAll &= Project(W, P[I]);
		}
		static const int BoxEdges[12][2] = { {0,1},{1,3},{3,2},{2,0},{4,5},{5,7},{7,6},{6,4},{0,4},{1,5},{2,6},{3,7} };
		if (bAll)
		{
			for (const auto& E : BoxEdges) List->AddLine(P[E[0]], P[E[1]], Color, Thickness);
		}
		return;
	}
	if (bGameViewport)
	{
		return; // no placeholder slabs over the real game view
	}
	// a 400 x 400 x 40 cm slab per unit scale, rotated by yaw (Z) then pitch/roll approximated by yaw only
	const double HX = 200.0 * Object.Scale.X, HY = 200.0 * Object.Scale.Y, HZ = 20.0 * Object.Scale.Z;
	const double Yaw = Object.Rotation.Z * DegToRad;
	const double C = std::cos(Yaw), S = std::sin(Yaw);
	ImVec2 P[8];
	bool bVisible[8];
	for (int I = 0; I < 8; ++I)
	{
		const double LX = (I & 1) ? HX : -HX, LY = (I & 2) ? HY : -HY, LZ = (I & 4) ? HZ : -HZ;
		const double W[3] = { Object.Position.X + LX * C - LY * S, Object.Position.Y + LX * S + LY * C, Object.Position.Z + LZ };
		bVisible[I] = Project(W, P[I]);
	}
	static const int Edges[12][2] = { {0,1},{1,3},{3,2},{2,0},{4,5},{5,7},{7,6},{6,4},{0,4},{1,5},{2,6},{3,7} };
	if (bVisible[4] && bVisible[5] && bVisible[6] && bVisible[7])
	{
		const ImU32 Fill = (Color & 0x00FFFFFF) | 0x50000000;
		List->AddQuadFilled(P[4], P[5], P[7], P[6], Fill);
	}
	for (const auto& E : Edges)
	{
		if (bVisible[E[0]] && bVisible[E[1]])
		{
			List->AddLine(P[E[0]], P[E[1]], Color, Thickness);
		}
	}
}

void A2EditorUI::DrawGizmo(ImDrawList* List, const EditorObject& Object)
{
	double O[3]; Model.LocalToWorld(Object.Position, O);
	ImVec2 Center;
	if (!Project(O, Center))
	{
		return;
	}
	const ImU32 AxisCol[3] = { IM_COL32(235, 50, 50, 255), IM_COL32(120, 230, 60, 255), IM_COL32(60, 110, 255, 255) };
	const double Len = 350.0;
	if (Mode == EGizmoMode::Rotation)
	{
		for (int Axis = 0; Axis < 3; ++Axis)
		{
			ImVec2 Prev;
			bool bPrev = false;
			for (int Step = 0; Step <= 48; ++Step)
			{
				const double A = Step / 48.0 * 6.283185307;
				double W[3] = { O[0], O[1], O[2] };
				const int U = (Axis + 1) % 3, V = (Axis + 2) % 3;
				{ double DU[3], DV[3]; AxisDirection(Object, U, DU); AxisDirection(Object, V, DV); for (int K = 0; K < 3; ++K) W[K] += (DU[K] * std::cos(A) + DV[K] * std::sin(A)) * Len; }
				ImVec2 P;
				const bool bOk = Project(W, P);
				if (bOk && bPrev) List->AddLine(Prev, P, AxisCol[Axis], 4.f);
				Prev = P;
				bPrev = bOk;
			}
		}
		return;
	}
	for (int Axis = 0; Axis < 3; ++Axis)
	{
		double End[3] = { O[0], O[1], O[2] };
		{ double D[3]; AxisDirection(Object, Axis, D); for (int K = 0; K < 3; ++K) End[K] += D[K] * Len; }
		ImVec2 P;
		if (!Project(End, P)) continue;
		List->AddLine(Center, P, AxisCol[Axis], 3.f);
		if (Mode == EGizmoMode::Scale || Mode == EGizmoMode::Bounds)
		{
			List->AddRectFilled(ImVec2(P.x - 5, P.y - 5), ImVec2(P.x + 5, P.y + 5), AxisCol[Axis]);
		}
		else
		{
			List->AddCircleFilled(P, 6.f, AxisCol[Axis]);
		}
	}
}

void A2EditorUI::DrawViewport(float DeltaTime)
{
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	ImGuiWindowFlags ViewportFlags = 0;
	if (bGameViewport)
	{
		// in-game: an undocked, borderless, transparent window covering the (empty, pass-through) central dock node, so the game shows
		// through; it stays behind the panels
		if (ImGuiDockNode* Central = ImGui::DockBuilderGetCentralNode(DockspaceNodeId))
		{
			ImGui::SetNextWindowPos(Central->Pos);
			ImGui::SetNextWindowSize(Central->Size);
		}
		ViewportFlags = ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoMove
			| ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
	}
	const bool bVisible = ImGui::Begin("Viewport", nullptr, ViewportFlags);
	ImGui::PopStyleVar();
	if (!bVisible)
	{
		ImGui::End();
		return;
	}
	const ImVec2 Min = ImGui::GetCursorScreenPos();
	const ImVec2 Size = ImGui::GetContentRegionAvail();
	ViewMin[0] = Min.x; ViewMin[1] = Min.y;
	ViewSize[0] = std::max(Size.x, 1.f); ViewSize[1] = std::max(Size.y, 1.f);

	std::vector<EditorObject>& Objects = Model.GetObjects();
	if (!bFramed && !Objects.empty())
	{
		// start above the level's centre
		double Sum[3] = {};
		for (const EditorObject& O : Objects) { Sum[0] += O.Position.X; Sum[1] += O.Position.Y; Sum[2] += O.Position.Z; }
		const double N = (double)Objects.size();
		CamPos[0] = Sum[0] / N - 4000.0; CamPos[1] = Sum[1] / N; CamPos[2] = Sum[2] / N + 3000.0;
		bFramed = true;
	}

	ImGui::InvisibleButton("##ViewportInput", ViewSize[0] > 0 ? Size : ImVec2(1, 1), ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
	const bool bHovered = ImGui::IsItemHovered();
	bViewportHovered = bHovered;
	ImGuiIO& IO = ImGui::GetIO();

	// fly camera: hold right mouse to look, WASD/QE to move, wheel = speed
	if (ImGui::IsItemActive() && ImGui::IsMouseDown(ImGuiMouseButton_Right))
	{
		CamYaw += IO.MouseDelta.x * 0.15;
		CamPitch = std::clamp(CamPitch - IO.MouseDelta.y * 0.15, -89.0, 89.0);
		const double CY = std::cos(CamYaw * DegToRad), SY = std::sin(CamYaw * DegToRad), CP = std::cos(CamPitch * DegToRad), SP = std::sin(CamPitch * DegToRad);
		const double Fwd[3] = { CP * CY, CP * SY, SP }, Right[3] = { -SY, CY, 0 };
		double Move[3] = {};
		auto Add = [&Move](const double* V, double K) { Move[0] += V[0] * K; Move[1] += V[1] * K; Move[2] += V[2] * K; };
		if (ImGui::IsKeyDown(ImGuiKey_W)) Add(Fwd, 1);
		if (ImGui::IsKeyDown(ImGuiKey_S)) Add(Fwd, -1);
		if (ImGui::IsKeyDown(ImGuiKey_D)) Add(Right, 1);
		if (ImGui::IsKeyDown(ImGuiKey_A)) Add(Right, -1);
		if (ImGui::IsKeyDown(ImGuiKey_E)) Move[2] += 1;
		if (ImGui::IsKeyDown(ImGuiKey_Q)) Move[2] -= 1;
		for (int I = 0; I < 3; ++I) CamPos[I] += Move[I] * FlySpeed * DeltaTime;
	}
	if (bHovered && IO.MouseWheel != 0.f)
	{
		FlySpeed = std::clamp(FlySpeed * (IO.MouseWheel > 0 ? 1.2f : 1.f / 1.2f), 50.f, 50000.f);
	}
	if (bHovered && !ImGui::IsMouseDown(ImGuiMouseButton_Right) && !IO.WantTextInput)
	{
		if (ImGui::IsKeyPressed(ImGuiKey_W)) Mode = EGizmoMode::Position;
		if (ImGui::IsKeyPressed(ImGuiKey_E)) Mode = EGizmoMode::Rotation;
		if (ImGui::IsKeyPressed(ImGuiKey_R)) Mode = EGizmoMode::Scale;
	}

	// view basis
	{
		const double CY = std::cos(CamYaw * DegToRad), SY = std::sin(CamYaw * DegToRad), CP = std::cos(CamPitch * DegToRad), SP = std::sin(CamPitch * DegToRad);
		const double Fwd[3] = { CP * CY, CP * SY, SP }, Right[3] = { -SY, CY, 0 }, Up[3] = { -SP * CY, -SP * SY, CP };
		for (int I = 0; I < 3; ++I) { ViewMatrix[0][I] = Right[I]; ViewMatrix[1][I] = Up[I]; ViewMatrix[2][I] = Fwd[I]; }
	}

	ImDrawList* List = ImGui::GetWindowDrawList();
	List->PushClipRect(Min, ImVec2(Min.x + Size.x, Min.y + Size.y), true);
	if (!bGameViewport) List->AddRectFilledMultiColor(Min, ImVec2(Min.x + Size.x, Min.y + Size.y), IM_COL32(28, 20, 46, 255), IM_COL32(28, 20, 46, 255), IM_COL32(70, 52, 104, 255), IM_COL32(70, 52, 104, 255));

	// ground grid under the level
	double GroundZ = 0.0;
	if (!Objects.empty())
	{
		GroundZ = Objects[0].Position.Z;
		for (const EditorObject& O : Objects) GroundZ = std::min(GroundZ, O.Position.Z);
		GroundZ -= 200.0;
	}
	const double Step = 1000.0;
	const double GX = std::floor(CamPos[0] / Step) * Step, GY = std::floor(CamPos[1] / Step) * Step;
	for (int I = -30; I <= 30 && !bGameViewport; ++I)
	{
		const double A0[3] = { GX + I * Step, GY - 30 * Step, GroundZ }, A1[3] = { GX + I * Step, GY + 30 * Step, GroundZ };
		const double B0[3] = { GX - 30 * Step, GY + I * Step, GroundZ }, B1[3] = { GX + 30 * Step, GY + I * Step, GroundZ };
		ImVec2 P0, P1;
		if (Project(A0, P0) && Project(A1, P1)) List->AddLine(P0, P1, IM_COL32(120, 100, 170, 60));
		if (Project(B0, P0) && Project(B1, P1)) List->AddLine(P0, P1, IM_COL32(120, 100, 170, 60));
	}

	// objects (far to near), labels for the hovered one
	std::vector<std::pair<double, EditorObject*>> Sorted;
	for (EditorObject& O : Objects)
	{
		double OW[3]; Model.LocalToWorld(O.Position, OW); const double D = (OW[0] - CamPos[0]) * ViewMatrix[2][0] + (OW[1] - CamPos[1]) * ViewMatrix[2][1] + (OW[2] - CamPos[2]) * ViewMatrix[2][2];
		Sorted.push_back({ D, &O });
	}
	std::sort(Sorted.begin(), Sorted.end(), [](const auto& A, const auto& B) { return A.first > B.first; });
	EditorObject* Hovered = nullptr;
	float BestDist = 18.f;
	for (const auto& Item : Sorted)
	{
		const EditorObject& O = *Item.second;
		const bool bSel = Selection.count(O.Id) != 0;
		if (!bGameViewport || bSel) DrawBox(List, O, bSel ? ColSelectedOutline : ObjectColor(O), bSel ? 2.5f : 1.2f);
		double C[3]; Model.LocalToWorld(O.Position, C);
		ImVec2 P;
		if (bHovered && Project(C, P))
		{
			const float Dist = std::hypot(P.x - IO.MousePos.x, P.y - IO.MousePos.y);
			if (Dist < BestDist) { BestDist = Dist; Hovered = Item.second; }
		}
	}
	if (Hovered != nullptr)
	{
		double C[3]; Model.LocalToWorld(Hovered->Position, C);
		ImVec2 P;
		if (Project(C, P)) List->AddText(ImVec2(P.x + 8, P.y - 16), IM_COL32_WHITE, Hovered->Name.c_str());
	}

	// gizmo + drag on the primary selection
	static int DragAxis = -1;
	static EditorVec3 DragStartPos, DragStartRot, DragStartScale; // the transform before the drag (the edit is diffed against it)
	EditorObject* GizmoSel = Primary();
	const bool bHostGizmo = GizmoPickHook && Mode != EGizmoMode::Bounds;
	if (GizmoHook)
	{
		FGizmoState State;
		State.bVisible = bHostGizmo && GizmoSel != nullptr;
		State.Mode = Mode;
		if (GizmoSel != nullptr)
		{
			Model.LocalToWorld(GizmoSel->Position, State.Origin);
			for (int Axis = 0; Axis < 3; ++Axis) AxisDirection(*GizmoSel, Axis, State.Axes[Axis]);
			if (State.bVisible)
			{
				State.ActiveAxis = DragAxis;
				State.HoveredAxis = DragAxis >= 0 ? DragAxis : (bHovered && !bLocked && !ImGui::IsMouseDown(ImGuiMouseButton_Right) ? GizmoPickHook(IO.MousePos.x, IO.MousePos.y) : -1);
			}
		}
		GizmoHook(State);
	}
	if (EditorObject* Sel = GizmoSel)
	{
		if (!bHostGizmo) DrawGizmo(List, *Sel);
		double O[3]; Model.LocalToWorld(Sel->Position, O);
		ImVec2 Center;
		if (Project(O, Center) && !bLocked)
		{
			if (DragAxis < 0 && bHostGizmo && ImGui::IsItemClicked(ImGuiMouseButton_Left))
			{
				const int Axis = GizmoPickHook(IO.MousePos.x, IO.MousePos.y);
				if (Axis >= 0 && Axis < 3) { DragAxis = Axis; DragStartPos = Sel->Position; DragStartRot = Sel->Rotation; DragStartScale = Sel->Scale; }
			}
			if (DragAxis < 0 && !bHostGizmo && ImGui::IsItemClicked(ImGuiMouseButton_Left))
			{
				for (int Axis = 0; Axis < 3; ++Axis)
				{
					double End[3] = { O[0], O[1], O[2] };
					{ double D[3]; AxisDirection(*Sel, Axis, D); for (int K = 0; K < 3; ++K) End[K] += D[K] * 350.0; }
					ImVec2 P;
					if (Project(End, P) && std::hypot(P.x - IO.MousePos.x, P.y - IO.MousePos.y) < 14.f) { DragAxis = Axis; DragStartPos = Sel->Position; DragStartRot = Sel->Rotation; DragStartScale = Sel->Scale; }
				}
			}
			if (DragAxis >= 0)
			{
				if (ImGui::IsMouseDown(ImGuiMouseButton_Left))
				{
					double End[3] = { O[0], O[1], O[2] };
					{ double D[3]; AxisDirection(*Sel, DragAxis, D); for (int K = 0; K < 3; ++K) End[K] += D[K] * 350.0; }
					ImVec2 P;
					if (Project(End, P))
					{
						const float AX = P.x - Center.x, AY = P.y - Center.y;
						const float Len2 = std::max(AX * AX + AY * AY, 1.f);
						const double Along = (IO.MouseDelta.x * AX + IO.MouseDelta.y * AY) / Len2; // in gizmo lengths
						EditorVec3 Pos = Sel->Position, Rot = Sel->Rotation, Scl = Sel->Scale;
						double* PosV[3] = { &Pos.X, &Pos.Y, &Pos.Z };
						double* RotV[3] = { &Rot.X, &Rot.Y, &Rot.Z };
						double* SclV[3] = { &Scl.X, &Scl.Y, &Scl.Z };
						if (Mode == EGizmoMode::Position) { double W[3], D[3]; Model.LocalToWorld(Pos, W); AxisDirection(*Sel, DragAxis, D); for (int K = 0; K < 3; ++K) W[K] += D[K] * Along * 350.0; Pos = Model.WorldToLocal(W); (void)PosV; }
						else if (Mode == EGizmoMode::Rotation) *RotV[DragAxis == 0 ? 2 : DragAxis == 1 ? 0 : 1] += IO.MouseDelta.x * 0.5; // ring X = roll, Y = pitch, Z = yaw ([Pitch, Yaw, Roll])
						else *SclV[DragAxis] = std::max(0.01, *SclV[DragAxis] + Along);
						Sel->Position = Pos; Sel->Rotation = Rot; Sel->Scale = Scl; // preview; committed on release
						Model.PreviewTransform(*Sel);
					}
				}
				else
				{
					EditorVec3 Pos = Sel->Position, Rot = Sel->Rotation;
					if (bSnapping)
					{
						Pos = { Snap(Pos.X, SnapPosition), Snap(Pos.Y, SnapPosition), Snap(Pos.Z, SnapPosition) };
						Rot = { Snap(Rot.X, SnapRotation), Snap(Rot.Y, SnapRotation), Snap(Rot.Z, SnapRotation) };
					}
					const EditorVec3 Scl = Sel->Scale;
					Sel->Position = DragStartPos; Sel->Rotation = DragStartRot; Sel->Scale = DragStartScale; // the edit is the whole drag
					Model.SetTransform(Sel->Id, Pos, Rot, Scl, Mode == EGizmoMode::Position ? "Move" : Mode == EGizmoMode::Rotation ? "Rotate" : "Scale");
					DragAxis = -1;
				}
			}
		}
	}
	if (DragAxis < 0 && ImGui::IsItemClicked(ImGuiMouseButton_Left))
	{
		if (Hovered != nullptr)
		{
			if (IO.KeyCtrl) { if (Selection.count(Hovered->Id)) Selection.erase(Hovered->Id); else Selection.insert(Hovered->Id); }
			else Selection = { Hovered->Id };
			LastClicked = Hovered->Id;
		}
		else if (PickHook)
		{
			// in-game: line trace under the cursor
			const std::string Picked = PickHook(IO.MousePos.x, IO.MousePos.y);
			if (!Picked.empty())
			{
				if (IO.KeyCtrl) { if (Selection.count(Picked)) Selection.erase(Picked); else Selection.insert(Picked); }
				else Selection = { Picked };
				LastClicked = Picked;
			}
			else if (!IO.KeyCtrl)
			{
				Selection.clear();
			}
		}
		else if (!IO.KeyCtrl)
		{
			Selection.clear();
		}
	}

	// asset drop: spawn in front of the camera
	if (ImGui::BeginDragDropTarget())
	{
		if (const ImGuiPayload* Payload = ImGui::AcceptDragDropPayload("A2_ASSET"))
		{
			const int Index = *(const int*)Payload->Data;
			const auto& Assets = Model.GetAssets();
			if (Index >= 0 && Index < (int)Assets.size())
			{
				const double Ahead[3] = { CamPos[0] + ViewMatrix[2][0] * 1000.0, CamPos[1] + ViewMatrix[2][1] * 1000.0, CamPos[2] + ViewMatrix[2][2] * 1000.0 }; const EditorVec3 Where = Model.WorldToLocal(Ahead);
				const std::string Id = UseAsset(Assets[Index], Where);
				if (!Id.empty()) { Selection = { Id }; LastClicked = Id; }
			}
		}
		ImGui::EndDragDropTarget();
	}
	List->PopClipRect();
	ImGui::End();
}

// the floating "Move Object" / "Rotate Object" / "Scale Object" window over the viewport
void A2EditorUI::DrawTransformWindow()
{
	EditorObject* Sel = Primary();
	if (!bShowTransformWindow || Sel == nullptr || Mode == EGizmoMode::Bounds)
	{
		return;
	}
	const char* Title = Mode == EGizmoMode::Position ? "Move Object" : Mode == EGizmoMode::Rotation ? "Rotate Object" : "Scale Object";
	ImGui::SetNextWindowPos(ImVec2(ViewMin[0] + 22.f, ViewMin[1] + ViewSize[1] - 400.f), ImGuiCond_Appearing);
	ImGui::SetNextWindowSize(ImVec2(290.f, 385.f), ImGuiCond_Appearing);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.05f, 0.06f, 0.97f));
	bool bOpen = true;
	char WindowId[64];
	snprintf(WindowId, sizeof(WindowId), "%s###TransformWindow", Title);
	if (ImGui::Begin(WindowId, &bOpen, ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoSavedSettings))
	{
		const char* Axes[3] = { Mode == EGizmoMode::Position ? "Move X" : Mode == EGizmoMode::Rotation ? "Rotate X" : "Scale X", "Y", "Z" };
		if (Mode == EGizmoMode::Position)
		{
			// offsets, applied when edited (then back to 0)
			static double Delta[3] = {};
			for (int Axis = 0; Axis < 3; ++Axis)
			{
				ImGui::SetNextItemWidth(180.f);
				ImGui::PushID(Axis);
				if (ImGui::InputDouble("##Move", &Delta[Axis], 0.0, 0.0, "%.3f", ImGuiInputTextFlags_EnterReturnsTrue))
				{
					for (const std::string& Id : SelectedIds())
					{
						for (EditorObject& O : Model.GetObjects())
						{
							if (O.Id != Id) continue;
							EditorVec3 P = O.Position;
							(&P.X)[Axis] += Delta[Axis];
							Model.SetTransform(O.Id, P, O.Rotation, O.Scale, "Move");
						}
					}
					Delta[Axis] = 0.0;
				}
				ImGui::PopID();
				RightLabel(Axes[Axis]);
			}
		}
		else
		{
			EditorVec3 Values = Mode == EGizmoMode::Rotation ? Sel->Rotation : Sel->Scale;
			for (int Axis = 0; Axis < 3; ++Axis)
			{
				ImGui::SetNextItemWidth(180.f);
				ImGui::PushID(Axis);
				double V = (&Values.X)[Axis];
				if (ImGui::InputDouble("##Value", &V, 0.0, 0.0, "%.3f", ImGuiInputTextFlags_EnterReturnsTrue))
				{
					(&Values.X)[Axis] = V;
					if (Mode == EGizmoMode::Rotation) Model.SetTransform(Sel->Id, Sel->Position, Values, Sel->Scale, "Rotate");
					else Model.SetTransform(Sel->Id, Sel->Position, Sel->Rotation, Values, "Scale");
				}
				ImGui::PopID();
				RightLabel(Axes[Axis]);
			}
			if (Mode == EGizmoMode::Rotation)
			{
				ImGui::Checkbox("Adjust Position", &bAdjustPosition);
			}
		}
	}
	ImGui::End();
	ImGui::PopStyleColor();
	if (!bOpen)
	{
		bShowTransformWindow = false;
	}
}

// ---------------------------------------------------------------- inspector
bool A2EditorUI::SectionHeader(const char* Label, bool& bOpen)
{
	ImGui::PushID(Label);
	const ImVec2 P = ImGui::GetCursorScreenPos();
	const float Width = ImGui::GetContentRegionAvail().x;
	if (ImGui::InvisibleButton("##Section", ImVec2(Width, ImGui::GetTextLineHeight() + 4)))
	{
		bOpen = !bOpen;
	}
	ImDrawList* List = ImGui::GetWindowDrawList();
	const ImU32 Col = ImGui::GetColorU32(ImGuiCol_Text);
	List->AddText(ImVec2(P.x + 2, P.y + 1), Col, bOpen ? "-" : "+");
	List->AddText(ImVec2(P.x + 16, P.y + 1), Col, Label);
	const float TextEnd = P.x + 16 + ImGui::CalcTextSize(Label).x + 8;
	const float LineY = P.y + ImGui::GetTextLineHeight() * 0.5f + 2;
	List->AddLine(ImVec2(TextEnd, LineY), ImVec2(P.x + Width, LineY), ImGui::GetColorU32(ImGuiCol_Separator), 1.f);
	ImGui::PopID();
	return bOpen;
}

void A2EditorUI::DrawVec3Row(const char* Label, const char* Format, int Field, const char* ResetLabel)
{
	std::vector<EditorObject*> Sel;
	for (EditorObject& O : Model.GetObjects()) if (Selection.count(O.Id)) Sel.push_back(&O);
	if (Sel.empty()) return;
	auto Get = [Field](EditorObject* O) -> EditorVec3& { return Field == 0 ? O->Position : Field == 1 ? O->Rotation : O->Scale; };
	const float FieldWidth = (ImGui::GetContentRegionAvail().x - 120.f) / 3.f - 6.f;
	ImGui::PushID(Label);
	for (int Axis = 0; Axis < 3; ++Axis)
	{
		ImGui::PushID(Axis);
		bool bSame = true;
		const double First = (&Get(Sel[0]).X)[Axis];
		for (EditorObject* O : Sel) bSame &= (&Get(O).X)[Axis] == First;
		ImGui::SetNextItemWidth(FieldWidth);
		bool bEdited = false;
		double Value = First;
		if (bSame)
		{
			bEdited = ImGui::InputDouble("##V", &Value, 0.0, 0.0, Format, ImGuiInputTextFlags_EnterReturnsTrue);
		}
		else
		{
			char Buffer[64] = {};
			if (ImGui::InputTextWithHint("##V", "Multiple Values", Buffer, sizeof(Buffer), ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CharsDecimal))
			{
				bEdited = true;
				Value = atof(Buffer);
			}
		}
		if (bEdited && !bLocked)
		{
			for (EditorObject* O : Sel)
			{
				EditorVec3 Pos = O->Position, Rot = O->Rotation, Scl = O->Scale;
				(&(Field == 0 ? Pos : Field == 1 ? Rot : Scl).X)[Axis] = Value;
				Model.SetTransform(O->Id, Pos, Rot, Scl, Field == 0 ? "Move" : Field == 1 ? "Rotate" : "Scale");
			}
		}
		ImGui::PopID();
		ImGui::SameLine(0, 6);
	}
	ImGui::TextUnformatted(Label);
	if (ResetLabel != nullptr)
	{
		ImGui::SameLine();
		if (ImGui::SmallButton(ResetLabel) && !bLocked)
		{
			for (EditorObject* O : Sel)
			{
				EditorVec3 Rot = O->Rotation, Scl = O->Scale;
				if (Field == 1) Rot = {};
				if (Field == 2) Scl = { 1, 1, 1 };
				Model.SetTransform(O->Id, O->Position, Rot, Scl, "Reset");
			}
		}
	}
	ImGui::PopID();
}

void A2EditorUI::DrawInspector()
{
	if (!ImGui::Begin("Inspector"))
	{
		ImGui::End();
		return;
	}
	// header: colour swatch + lock
	{
		const ImVec2 P = ImGui::GetCursorScreenPos();
		ImDrawList* List = ImGui::GetWindowDrawList();
		List->AddRectFilled(P, ImVec2(P.x + 20, P.y + 20), ImGui::GetColorU32(ImGuiCol_FrameBg), 2.f);
		ImGui::Dummy(ImVec2(20, 20));
		ImGui::SameLine();
		const ImVec2 L = ImGui::GetCursorScreenPos();
		if (ImGui::InvisibleButton("##Lock", ImVec2(20, 20))) bLocked = !bLocked;
		DrawLockIcon(List, ImVec2(L.x + 10, L.y + 12), bLocked ? IM_COL32(255, 205, 40, 255) : IM_COL32(210, 210, 220, 255));
	}

	std::vector<EditorObject*> Sel;
	for (EditorObject& O : Model.GetObjects()) if (Selection.count(O.Id)) Sel.push_back(&O);
	if (Sel.empty())
	{
		ImGui::TextDisabled("Nothing selected");
		ImGui::End();
		return;
	}
	const bool bMulti = Sel.size() > 1;
	EditorObject* O = Primary();
	if (bLocked) ImGui::BeginDisabled();

	if (SectionHeader("Transform", bSectionTransform))
	{
		DrawVec3Row("Position", "%.1f cm", 0, nullptr);
		DrawVec3Row("Rotation", "%.1f \xC2\xB0", 1, "Reset");
		DrawVec3Row("Scale", "%.1f", 2, "Reset");
		double World[3];
		Model.LocalToWorld(O->Position, World);
		ImGui::Text("LOD Position: X=%.3f Y=%.3f Z=%.3f", O->Position.X, O->Position.Y, O->Position.Z);
		ImGui::Text("Actor Position: X=%.3f Y=%.3f Z=%.3f", World[0], World[1], World[2]);
		if (!bMulti)
		{
			char Name[256];
			snprintf(Name, sizeof(Name), "%s", O->Name.c_str());
			ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 120.f);
			if (ImGui::InputText("##Name", Name, sizeof(Name), ImGuiInputTextFlags_EnterReturnsTrue)) Model.Rename(O->Id, Name);
			RightLabel("Name");
		}
		if (ToolButton("Disable Interactions", !O->bInteractable))
		{
			for (EditorObject* S : Sel) Model.SetInteractable(S->Id, !O->bInteractable);
		}
	}
	if (!bMulti)
	{
		if (SectionHeader("View", bSectionView))
		{
			if (ImGui::Button("Edit Scripts"))
			{
				for (const std::string& Script : O->Scripts) OpenScriptEditor(Script);
				if (O->Scripts.empty()) Model.Log(O->Name + " has no user scripts (User Scripts > Add Script)");
			}
			ImGui::SameLine();
			if (ImGui::Button("Recompile Scripts")) Model.RecompileScripts({ O->Id });
		}
		if (SectionHeader("User Scripts", bSectionScripts))
		{
			DrawUserScripts(*O);
		}
	}
	if (SectionHeader("Native Properties", bSectionNativeProps))
	{
		char PrefabType[256];
		snprintf(PrefabType, sizeof(PrefabType), "%s", bMulti ? "Multiple Values" : O->PrefabType.c_str());
		ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 120.f);
		ImGui::InputText("##PrefabType", PrefabType, sizeof(PrefabType), ImGuiInputTextFlags_ReadOnly);
		RightLabel("Prefab Type");
		bool bServerOnly = O->bServerOnly;
		if (ImGui::Checkbox("Server Only", &bServerOnly))
		{
			const std::vector<std::string> Ids = SelectedIds();
			for (const std::string& Id : Ids) Model.SetObjectData(Id, "serverOnly", bServerOnly ? "true" : "false", bServerOnly ? "Server only" : "Not server only");
		}
		if (bMulti)
		{
			ImGui::TextDisabled("Native properties of one object at a time");
		}
		else
		{
			DrawNativeProperties(*O);
		}
	}
	if (!bMulti)
	{
		if (SectionHeader("Prefab Components", bSectionPrefabComps))
		{
			const std::vector<std::string> Components = Model.GetNativeComponents(O->Id);
			if (Components.empty()) ImGui::TextDisabled(Model.IsLive() ? "No native components (or the prefab is not spawned)" : "Native components are listed in-game");
			for (const std::string& Component : Components) ImGui::BulletText("%s", Component.c_str());
		}
		ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.16f, 0.16f, 0.19f, 1.f));
		if (ImGui::CollapsingHeader("Server Data"))
		{
			DrawDataEditor(*O, "serverData", "Server Data");
		}
		if (ImGui::CollapsingHeader("Game Data"))
		{
			DrawDataEditor(*O, "gameData", "Game Data");
		}
		ImGui::PopStyleColor();
	}
	if (bLocked) ImGui::EndDisabled();

	ImGui::Spacing();
	const bool bCanEdit = !bLocked;
	if (!bCanEdit) ImGui::BeginDisabled();
	if (ImGui::Button("Delete Object")) { Model.DeleteObjects(SelectedIds()); Selection.clear(); }
	ImGui::SameLine();
	if (ImGui::Button("Duplicate Object")) { const auto N = Model.DuplicateObjects(SelectedIds()); Selection = std::set<std::string>(N.begin(), N.end()); }
	ImGui::SameLine();
	if (ImGui::Button("Reset To Default")) Model.ResetToDefault(SelectedIds());
	if (!bCanEdit) ImGui::EndDisabled();
	ImGui::End();
}

void A2EditorUI::DrawScripts()
{
	if (!ImGui::Begin("Scripts"))
	{
		ImGui::End();
		return;
	}
	// every script file of the project (<project>/Scripts); the selection's scripts first, highlighted
	EditorObject* O = Primary();
	if (ImGui::Button("New Script")) { bOpenNewScriptPopup = true; AddScriptTarget.clear(); }
	ImGui::SameLine();
	if (ImGui::Button("Recompile All")) Model.RecompileAllScripts();
	if (OpenExternalHook)
	{
		ImGui::SameLine();
		if (ImGui::Button("Open Folder")) OpenExternalHook(Model.GetScriptsFolder());
	}
	ImGui::Separator();
	const std::vector<std::string> Files = Model.ListScriptFiles();
	if (Files.empty()) ImGui::TextDisabled("No scripts in %s", Model.GetScriptsFolder().c_str());
	for (const std::string& File : Files)
	{
		const bool bOnSelection = O != nullptr && std::find(O->Scripts.begin(), O->Scripts.end(), File) != O->Scripts.end();
		const size_t Users = ObjectsUsingScript(File).size();
		char Label[512];
		snprintf(Label, sizeof(Label), "%s%s  (%zu object%s)##%s", bOnSelection ? "> " : "", File.c_str(), Users, Users == 1 ? "" : "s", File.c_str());
		if (bOnSelection) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.f, 0.85f, 0.35f, 1.f));
		if (ImGui::Selectable(Label, false, ImGuiSelectableFlags_AllowDoubleClick)) OpenScriptEditor(File);
		if (bOnSelection) ImGui::PopStyleColor();
		if (ImGui::BeginPopupContextItem())
		{
			if (ImGui::MenuItem("Edit")) OpenScriptEditor(File);
			if (ImGui::MenuItem("Select objects using it"))
			{
				const std::vector<std::string> Ids = ObjectsUsingScript(File);
				Selection = std::set<std::string>(Ids.begin(), Ids.end());
			}
			if (ImGui::MenuItem("Recompile objects using it")) Model.RecompileScripts(ObjectsUsingScript(File));
			if (O != nullptr && !bOnSelection && ImGui::MenuItem("Add to the selected object"))
			{
				json Components = json::parse(O->ComponentsJson, nullptr, false);
				if (!Components.is_object()) Components = json::object();
				Components[File] = { { "script", File }, { "serverOnly", false }, { "props", json::object() } };
				Model.SetObjectData(O->Id, "components", Components.dump(), "Add script " + File + " to");
			}
			if (OpenExternalHook && ImGui::MenuItem("Open externally")) OpenExternalHook(Model.GetScriptsFolder() + "/" + File);
			ImGui::EndPopup();
		}
	}
	ImGui::End();
}

// ---------------------------------------------------------------- assets
void A2EditorUI::DrawAssets()
{
	if (!ImGui::Begin("Assets"))
	{
		ImGui::End();
		return;
	}
	const std::vector<EditorAsset>& Assets = Model.GetAssets();
	ImDrawList* List = ImGui::GetWindowDrawList();

	// left: folder tree
	ImGui::BeginChild("##AssetTree", ImVec2(260.f, 0), ImGuiChildFlags_None);
	{
		const ImVec2 P = ImGui::GetCursorScreenPos();
		const bool bRoot = ImGui::TreeNodeEx("##Root", ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_SpanAvailWidth, "    ");
		DrawFolderIcon(ImGui::GetWindowDrawList(), ImVec2(P.x + 22, P.y + 2), IM_COL32(230, 230, 235, 255));
		if (bRoot)
		{
			for (const char* Category : { "Prefabs", "Meshes", "Templates" })
			{
				const bool bLeaf = std::strcmp(Category, "Templates") == 0;
				const ImVec2 Q = ImGui::GetCursorScreenPos();
				const bool bOpen = ImGui::TreeNodeEx(Category, (bLeaf ? ImGuiTreeNodeFlags_Leaf : 0) | ImGuiTreeNodeFlags_SpanAvailWidth, "     %s", Category);
				DrawFolderIcon(ImGui::GetWindowDrawList(), ImVec2(Q.x + 22, Q.y + 2), IM_COL32(230, 230, 235, 255));
				if (ImGui::IsItemClicked()) AssetPath = { Category };
				if (bOpen)
				{
					// the UPrefabFolder tree below this category, any depth (e.g. Meshes > Golf > Tubes)
					std::function<void(const std::vector<std::string>&)> DrawFolder = [&](const std::vector<std::string>& Prefix)
					{
						std::vector<std::string> Subs;
						for (const EditorAsset& A : Assets)
						{
							if (A.Category != Category || A.Path.size() <= Prefix.size() || !std::equal(Prefix.begin(), Prefix.end(), A.Path.begin())) continue;
							const std::string& Sub = A.Path[Prefix.size()];
							if (std::find(Subs.begin(), Subs.end(), Sub) == Subs.end()) Subs.push_back(Sub);
						}
						std::sort(Subs.begin(), Subs.end());
						for (const std::string& Sub : Subs)
						{
							std::vector<std::string> Child = Prefix;
							Child.push_back(Sub);
							bool bHasChildren = false;
							for (const EditorAsset& A : Assets)
							{
								bHasChildren |= A.Category == Category && A.Path.size() > Child.size() && std::equal(Child.begin(), Child.end(), A.Path.begin());
							}
							const ImVec2 F = ImGui::GetCursorScreenPos();
							const bool bSubOpen = ImGui::TreeNodeEx(Sub.c_str(), (bHasChildren ? 0 : ImGuiTreeNodeFlags_Leaf) | ImGuiTreeNodeFlags_SpanAvailWidth, "     %s", Sub.c_str());
							DrawFolderIcon(ImGui::GetWindowDrawList(), ImVec2(F.x + 22, F.y + 2), IM_COL32(230, 230, 235, 255));
							if (ImGui::IsItemClicked())
							{
								AssetPath = { Category };
								AssetPath.insert(AssetPath.end(), Child.begin(), Child.end());
							}
							if (bSubOpen)
							{
								DrawFolder(Child);
								ImGui::TreePop();
							}
						}
					};
					DrawFolder({});
					ImGui::TreePop();
				}
			}
			ImGui::TreePop();
		}
	}
	ImGui::EndChild();
	ImGui::SameLine();

	// right: breadcrumb + search + grid
	ImGui::BeginChild("##AssetBrowser", ImVec2(0, 0), ImGuiChildFlags_None);
	if (ImGui::Button("<") && !AssetPath.empty()) AssetPath.pop_back();
	ImGui::SameLine();
	if (ImGui::Button("All")) AssetPath.clear();
	for (size_t I = 0; I < AssetPath.size(); ++I)
	{
		ImGui::SameLine(0, 4);
		ImGui::TextUnformatted(">");
		ImGui::SameLine(0, 4);
		ImGui::PushID((int)I);
		if (ImGui::Button(AssetPath[I].c_str())) AssetPath.resize(I + 1);
		ImGui::PopID();
	}
	ImGui::SameLine();
	ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 290.f);
	ImGui::InputText("##AssetSearch", AssetSearch, sizeof(AssetSearch));
	RightLabel("Search");
	ImGui::SameLine();
	if (ImGui::Button("Templates")) AssetPath = { "Templates" };
	ImGui::SameLine();
	ImGui::BeginDisabled(Selection.empty());
	if (ImGui::Button("Save As Template")) bOpenTemplatePopup = true;
	ImGui::EndDisabled();
	ImGui::SameLine();
	if (ImGui::Button("Reset")) { AssetSearch[0] = 0; AssetPath.clear(); }

	std::string Filter = AssetSearch;
	std::transform(Filter.begin(), Filter.end(), Filter.begin(), ::tolower);
	const float Tile = 96.f * CurrentUiScale, LabelH = 30.f * CurrentUiScale, Spacing = 8.f * CurrentUiScale;
	const int Columns = std::max(1, (int)((ImGui::GetContentRegionAvail().x + Spacing) / (Tile + Spacing)));
	int Column = 0;
	auto NextTile = [&]() { if (++Column < Columns) ImGui::SameLine(0, Spacing); else Column = 0; };

	// sub folders of the current path first (e.g. the "Ramp" folder inside Catwalk)
	std::vector<std::string> SubFolders;
	for (const EditorAsset& A : Assets)
	{
		if (AssetPath.empty() || A.Category != AssetPath[0] || A.Path.size() < AssetPath.size()) continue;
		bool bUnder = true;
		for (size_t I = 1; I < AssetPath.size(); ++I) bUnder &= A.Path[I - 1] == AssetPath[I];
		if (bUnder && A.Path.size() >= AssetPath.size() && std::find(SubFolders.begin(), SubFolders.end(), A.Path[AssetPath.size() - 1]) == SubFolders.end())
		{
			SubFolders.push_back(A.Path[AssetPath.size() - 1]);
		}
	}
	for (const std::string& Folder : SubFolders)
	{
		ImGui::BeginGroup();
		const ImVec2 P = ImGui::GetCursorScreenPos();
		if (ImGui::InvisibleButton(("##F" + Folder).c_str(), ImVec2(Tile, Tile))) AssetPath.push_back(Folder);
		List->AddRectFilled(P, ImVec2(P.x + Tile, P.y + Tile), IM_COL32(28, 28, 32, 255));
		List->AddRectFilled(ImVec2(P.x + 18, P.y + 26), ImVec2(P.x + 44, P.y + 34), IM_COL32(210, 170, 100, 255), 2.f);
		List->AddRectFilled(ImVec2(P.x + 18, P.y + 32), ImVec2(P.x + 78, P.y + 72), IM_COL32(222, 182, 110, 255), 3.f);
		ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + Tile);
		ImGui::TextUnformatted(Folder.c_str());
		ImGui::PopTextWrapPos();
		ImGui::EndGroup();
		NextTile();
	}
	for (int Index = 0; Index < (int)Assets.size(); ++Index)
	{
		const EditorAsset& A = Assets[Index];
		if (!AssetPath.empty())
		{
			if (A.Category != AssetPath[0] || A.Path.size() != AssetPath.size() - 1) continue;
			bool bHere = true;
			for (size_t I = 1; I < AssetPath.size(); ++I) bHere &= A.Path[I - 1] == AssetPath[I];
			if (!bHere) continue;
		}
		if (!Filter.empty())
		{
			std::string Name = A.Name;
			std::transform(Name.begin(), Name.end(), Name.begin(), ::tolower);
			if (Name.find(Filter) == std::string::npos) continue;
		}
		ImGui::PushID(Index);
		ImGui::BeginGroup();
		const ImVec2 P = ImGui::GetCursorScreenPos();
		const bool bClicked = ImGui::InvisibleButton("##Tile", ImVec2(Tile, Tile));
		const bool bHover = ImGui::IsItemHovered();
		if (bClicked && ImGui::IsMouseDoubleClicked(0))
		{
			const double Ahead[3] = { CamPos[0] + ViewMatrix[2][0] * 1000.0, CamPos[1] + ViewMatrix[2][1] * 1000.0, CamPos[2] + ViewMatrix[2][2] * 1000.0 }; const EditorVec3 Where = Model.WorldToLocal(Ahead);
			const std::string Id = UseAsset(A, Where);
			if (!Id.empty()) { Selection = { Id }; LastClicked = Id; }
		}
		if (ImGui::BeginDragDropSource())
		{
			ImGui::SetDragDropPayload("A2_ASSET", &Index, sizeof(Index));
			ImGui::TextUnformatted(A.Name.c_str());
			ImGui::EndDragDropSource();
		}
		// thumbnail: the prefab's autogenerated icon (A2/LevelEditor/AutogeneratedIcons), else a slab in the asset's tint
		List->AddRectFilled(P, ImVec2(P.x + Tile, P.y + Tile), bHover ? IM_COL32(40, 40, 48, 255) : IM_COL32(24, 24, 28, 255));
		void* Icon = IconLookup ? IconLookup(A.Name) : nullptr;
		if (Icon != nullptr)
		{
			List->AddImage((ImTextureID)Icon, ImVec2(P.x + 2, P.y + 2), ImVec2(P.x + Tile - 2, P.y + Tile - 2));
		}
		const ImU32 Tint = A.ThumbColor;
		if (Icon == nullptr)
		{
		const ImU32 Side = ((Tint & 0x00FEFEFE) >> 1) | 0xFF000000;
		const ImVec2 C(P.x + Tile * 0.5f, P.y + Tile * 0.52f);
		List->AddQuadFilled(ImVec2(C.x - 30, C.y - 4), ImVec2(C.x + 4, C.y - 18), ImVec2(C.x + 32, C.y - 6), ImVec2(C.x - 2, C.y + 8), Tint);
		List->AddQuadFilled(ImVec2(C.x - 30, C.y - 4), ImVec2(C.x - 2, C.y + 8), ImVec2(C.x - 2, C.y + 14), ImVec2(C.x - 30, C.y + 2), Side);
		List->AddQuadFilled(ImVec2(C.x - 2, C.y + 8), ImVec2(C.x + 32, C.y - 6), ImVec2(C.x + 32, C.y), ImVec2(C.x - 2, C.y + 14), Side);
		}
		// corner icon (the shipping thumbnails carry a small expand glyph)
		const ImVec2 K(P.x + Tile - 12, P.y + Tile - 12);
		List->AddLine(ImVec2(K.x - 4, K.y - 4), ImVec2(K.x + 4, K.y + 4), IM_COL32(230, 230, 235, 255), 1.5f);
		List->AddLine(ImVec2(K.x - 4, K.y + 4), ImVec2(K.x + 4, K.y - 4), IM_COL32(230, 230, 235, 255), 1.5f);
		List->AddLine(ImVec2(P.x, P.y + Tile + 1), ImVec2(P.x + Tile, P.y + Tile + 1), ImGui::GetColorU32(ColAccent), 2.f);
		ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + Tile);
		ImGui::TextUnformatted(A.Name.c_str());
		ImGui::PopTextWrapPos();
		ImGui::Dummy(ImVec2(Tile, std::max(0.f, LabelH - ImGui::GetItemRectSize().y)));
		ImGui::EndGroup();
		if (bHover) ImGui::SetTooltip("%s\n%s", A.Name.c_str(), A.AssetPath.empty() ? "(no prefab asset)" : A.AssetPath.c_str());
		ImGui::PopID();
		NextTile();
	}
	ImGui::EndChild();
	ImGui::End();
}

// ---------------------------------------------------------------- history / console
void A2EditorUI::DrawHistory()
{
	if (!ImGui::Begin("History Timeline"))
	{
		ImGui::End();
		return;
	}
	if (ImGui::Button("Undo")) Model.Undo();
	ImGui::SameLine();
	if (ImGui::Button("Redo")) Model.Redo();
	ImGui::Separator();
	const auto& History = Model.GetHistory();
	for (int I = 0; I < (int)History.size(); ++I)
	{
		const time_t T = (time_t)History[I].Time;
		char Stamp[16];
		std::tm Local{};
		localtime_s(&Local, &T);
		strftime(Stamp, sizeof(Stamp), "%H:%M:%S", &Local);
		char Label[512];
		snprintf(Label, sizeof(Label), "%s  %s##H%d", Stamp, History[I].Description.c_str(), I);
		const bool bFuture = I > Model.GetHistoryCursor();
		if (bFuture) ImGui::PushStyleColor(ImGuiCol_Text, ColTextDim);
		if (ImGui::Selectable(Label, I == Model.GetHistoryCursor())) Model.JumpToHistory(I);
		if (bFuture) ImGui::PopStyleColor();
	}
	ImGui::End();
}

void A2EditorUI::DrawConsole()
{
	if (!ImGui::Begin("Console"))
	{
		ImGui::End();
		return;
	}
	const float InputHeight = ImGui::GetFrameHeightWithSpacing();
	ImGui::BeginChild("##ConsoleLog", ImVec2(0, -InputHeight), ImGuiChildFlags_None);
	for (const std::string& Line : Model.GetLog()) ImGui::TextUnformatted(Line.c_str());
	if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) ImGui::SetScrollHereY(1.f);
	ImGui::EndChild();
	ImGui::SetNextItemWidth(-FLT_MIN);
	if (ImGui::InputTextWithHint("##ConsoleInput", "command (type help)", ConsoleInput, sizeof(ConsoleInput), ImGuiInputTextFlags_EnterReturnsTrue))
	{
		RunConsoleCommand(ConsoleInput);
		ConsoleInput[0] = 0;
		ImGui::SetKeyboardFocusHere(-1);
	}
	ImGui::End();
}

std::string A2EditorUI::UseAsset(const EditorAsset& Asset, const EditorVec3& Where)
{
	if (Asset.Category == "Templates")
	{
		const std::vector<std::string> Ids = Model.SpawnTemplate(Asset, Where);
		Selection = std::set<std::string>(Ids.begin(), Ids.end());
		return std::string();
	}
	return Model.SpawnAsset(Asset, Where);
}

// ---------------------------------------------------------------- helpers: camera, axes
EditorVec3 A2EditorUI::CameraAheadLocal(double Distance) const
{
	const double Ahead[3] = { CamPos[0] + ViewMatrix[2][0] * Distance, CamPos[1] + ViewMatrix[2][1] * Distance, CamPos[2] + ViewMatrix[2][2] * Distance };
	return Model.WorldToLocal(Ahead);
}

void A2EditorUI::AxisDirection(const EditorObject& Object, int Axis, double Out[3]) const
{
	// local axis in the parent frame: the columns of the UE rotation matrix of [Pitch, Yaw, Roll] (FRotationMatrix); global: unit axes
	double Local[3] = { Axis == 0 ? 1.0 : 0.0, Axis == 1 ? 1.0 : 0.0, Axis == 2 ? 1.0 : 0.0 };
	if (!bGlobal)
	{
		const double SP = std::sin(Object.Rotation.X * DegToRad), CP = std::cos(Object.Rotation.X * DegToRad);
		const double SY = std::sin(Object.Rotation.Y * DegToRad), CY = std::cos(Object.Rotation.Y * DegToRad);
		const double SR = std::sin(Object.Rotation.Z * DegToRad), CR = std::cos(Object.Rotation.Z * DegToRad);
		if (Axis == 0) { Local[0] = CP * CY; Local[1] = CP * SY; Local[2] = SP; }
		else if (Axis == 1) { Local[0] = SR * SP * CY - CR * SY; Local[1] = SR * SP * SY + CR * CY; Local[2] = -SR * CP; }
		else { Local[0] = -(CR * SP * CY + SR * SY); Local[1] = CY * SR - CR * SP * SY; Local[2] = CR * CP; }
	}
	// through the parent (slot) transform: the difference of two transformed points, normalised
	double A[3], B[3];
	Model.LocalToWorld(Object.Position, A);
	const EditorVec3 Tip{ Object.Position.X + Local[0] * 100.0, Object.Position.Y + Local[1] * 100.0, Object.Position.Z + Local[2] * 100.0 };
	Model.LocalToWorld(Tip, B);
	if (bGlobal)
	{
		Out[0] = Local[0]; Out[1] = Local[1]; Out[2] = Local[2];
		return;
	}
	const double D[3] = { B[0] - A[0], B[1] - A[1], B[2] - A[2] };
	const double Len = std::sqrt(D[0] * D[0] + D[1] * D[1] + D[2] * D[2]);
	for (int K = 0; K < 3; ++K) Out[K] = Len > 1e-6 ? D[K] / Len : Local[K];
}

std::vector<std::string> A2EditorUI::ObjectsUsingScript(const std::string& File)
{
	std::vector<std::string> Ids;
	for (const EditorObject& Object : Model.GetObjects())
	{
		if (std::find(Object.Scripts.begin(), Object.Scripts.end(), File) != Object.Scripts.end()) Ids.push_back(Object.Id);
	}
	return Ids;
}

// ---------------------------------------------------------------- user scripts (the object's "components")
void A2EditorUI::DrawUserScripts(EditorObject& Object)
{
	json Components = json::parse(Object.ComponentsJson, nullptr, false);
	if (!Components.is_object()) Components = json::object();
	bool bChanged = false;
	std::string Remove;
	if (Components.empty())
	{
		ImGui::AlignTextToFramePadding();
		ImGui::TextDisabled("You do not have any user scripts on this object");
		ImGui::SameLine();
		if (ImGui::Button("Add one?")) { AddScriptTarget = Object.Id; bOpenNewScriptPopup = true; }
		return;
	}
	for (auto& Item : Components.items())
	{
		json& Component = Item.value();
		if (!Component.is_object()) continue;
		const std::string Script = Component.value("script", Item.key());
		ImGui::PushID(Item.key().c_str());
		const bool bOpen = ImGui::TreeNodeEx("##Script", ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_AllowOverlap, "%s", Script.c_str());
		ImGui::SameLine(std::max(ImGui::GetCursorPosX(), ImGui::GetContentRegionMax().x - 250.f));
		bool bServerOnly = Component.value("serverOnly", false);
		if (ImGui::Checkbox("Server only", &bServerOnly)) { Component["serverOnly"] = bServerOnly; bChanged = true; }
		ImGui::SameLine();
		if (ImGui::SmallButton("Edit")) OpenScriptEditor(Script);
		ImGui::SameLine();
		if (ImGui::SmallButton("Remove")) Remove = Item.key();
		if (bOpen)
		{
			// props: the script's configured values ({name: {key, _value}} as in level files, or plain values)
			if (!Component.contains("props") || !Component["props"].is_object()) Component["props"] = json::object();
			bChanged |= EditJson(Component["props"], "props");
			ImGui::TreePop();
		}
		ImGui::PopID();
	}
	if (!Remove.empty()) { Components.erase(Remove); bChanged = true; }
	if (ImGui::Button("Add Script")) { AddScriptTarget = Object.Id; bOpenNewScriptPopup = true; }
	ImGui::SameLine();
	if (ImGui::Button("Recompile")) Model.RecompileScripts({ Object.Id });
	// external definitions: script globals bound to other prefabs' native components ({name, idx, _type, target})
	json References = json::parse(Object.ReferencesJson, nullptr, false);
	if (!References.is_object()) References = json::object();
	if (ImGui::TreeNode("External Definitions"))
	{
		if (EditJson(References, "references")) Model.SetObjectData(Object.Id, "references", References.dump(), "Edit external definitions of");
		ImGui::TreePop();
	}
	if (bChanged) Model.SetObjectData(Object.Id, "components", Components.dump(), Remove.empty() ? "Edit scripts of" : "Remove script " + Remove + " from");
}

// ---------------------------------------------------------------- native properties ("default__*" server data of the native components)
void A2EditorUI::DrawNativeProperties(EditorObject& Object)
{
	json ServerData = json::parse(Object.ServerDataJson, nullptr, false);
	if (!ServerData.is_object()) ServerData = json::object();
	std::vector<std::string> Names = Model.GetNativeProperties(Object.Id);
	for (const auto& Item : ServerData.items())
	{
		if (Item.key().rfind("default__", 0) == 0 && std::find(Names.begin(), Names.end(), Item.key()) == Names.end()) Names.push_back(Item.key());
	}
	std::sort(Names.begin(), Names.end());
	if (Names.empty())
	{
		ImGui::TextDisabled("No native properties");
		return;
	}
	bool bChanged = false;
	if (ImGui::BeginTable("##NativeProps", 2, ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingStretchProp))
	{
		ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthFixed, 220.f);
		ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);
		for (const std::string& Name : Names)
		{
			ImGui::PushID(Name.c_str());
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(Name.c_str() + (Name.rfind("default__", 0) == 0 ? 9 : 0));
			ImGui::TableSetColumnIndex(1);
			if (ServerData.contains(Name))
			{
				json& Value = ServerData[Name];
				if (Value.is_object() || Value.is_array())
				{
					bChanged |= EditJson(Value, "value", 1);
				}
				else
				{
					bChanged |= EditJson(Value, "value", 1);
				}
				ImGui::SameLine();
				if (ImGui::SmallButton("Reset")) { ServerData.erase(Name); bChanged = true; ImGui::PopID(); break; }
			}
			else
			{
				// not set by the level: the component's own default; set it as a typed value
				ImGui::TextDisabled("(component default)");
				ImGui::SameLine();
				if (ImGui::SmallButton("Bool")) { ServerData[Name] = false; bChanged = true; }
				ImGui::SameLine();
				if (ImGui::SmallButton("Number")) { ServerData[Name] = 0; bChanged = true; }
				ImGui::SameLine();
				if (ImGui::SmallButton("String")) { ServerData[Name] = ""; bChanged = true; }
			}
			ImGui::PopID();
		}
		ImGui::EndTable();
	}
	if (bChanged) Model.SetObjectData(Object.Id, "serverData", ServerData.dump(), "Edit native properties of");
}

// ---------------------------------------------------------------- server / game data: tree + raw JSON
void A2EditorUI::DrawDataEditor(EditorObject& Object, const char* Field, const char* Title)
{
	const std::string& Text = std::strcmp(Field, "serverData") == 0 ? Object.ServerDataJson : Object.GameDataJson;
	const std::string Key = Object.Id + ":" + Field;
	ImGui::PushID(Field);
	if (RawEditKey == Key)
	{
		InputTextMultilineStd("##Raw", &RawEditText, ImVec2(-FLT_MIN, ImGui::GetTextLineHeight() * 16));
		const json Parsed = json::parse(RawEditText, nullptr, false);
		const bool bValid = !Parsed.is_discarded() && Parsed.is_object();
		ImGui::BeginDisabled(!bValid);
		if (ImGui::Button("Apply")) { Model.SetObjectData(Object.Id, Field, RawEditText, std::string("Edit ") + Title + " of"); RawEditKey.clear(); }
		ImGui::EndDisabled();
		ImGui::SameLine();
		if (ImGui::Button("Cancel")) RawEditKey.clear();
		if (!bValid) { ImGui::SameLine(); ImGui::TextColored(ImVec4(1.f, 0.4f, 0.4f, 1.f), "not a JSON object"); }
	}
	else
	{
		json Data = json::parse(Text, nullptr, false);
		if (!Data.is_object()) Data = json::object();
		if (EditJson(Data, Title)) Model.SetObjectData(Object.Id, Field, Data.dump(), std::string("Edit ") + Title + " of");
		if (ImGui::SmallButton("Edit as JSON")) { RawEditKey = Key; RawEditText = Text; }
	}
	ImGui::PopID();
}

// ---------------------------------------------------------------- script editor windows
void A2EditorUI::OpenScriptEditor(const std::string& File)
{
	for (FOpenScript& Open : OpenScripts)
	{
		if (Open.File == File)
		{
			Open.bOpen = true;
			ImGui::SetWindowFocus(("Script: " + File).c_str());
			return;
		}
	}
	FOpenScript Open;
	Open.File = File;
	if (!Model.ReadScript(File, Open.Text))
	{
		Model.Log("Cannot read script " + File + " (" + Model.GetScriptsFolder() + ")");
		return;
	}
	OpenScripts.push_back(std::move(Open));
}

void A2EditorUI::DrawScriptEditors()
{
	for (FOpenScript& Open : OpenScripts)
	{
		const std::string Title = "Script: " + Open.File + (Open.bDirty ? " *" : "") + "###Script:" + Open.File;
		ImGui::SetNextWindowSize(ImVec2(760.f, 560.f), ImGuiCond_FirstUseEver);
		if (!ImGui::Begin(Title.c_str(), &Open.bOpen, ImGuiWindowFlags_MenuBar))
		{
			ImGui::End();
			continue;
		}
		bool bSave = false, bRecompile = false;
		if (ImGui::BeginMenuBar())
		{
			if (ImGui::MenuItem("Save", "Ctrl+S")) bSave = true;
			if (ImGui::MenuItem("Save & Recompile")) { bSave = true; bRecompile = true; }
			if (ImGui::MenuItem("Reload From Disk"))
			{
				std::string Text;
				if (Model.ReadScript(Open.File, Text)) { Open.Text = Text; Open.bDirty = false; }
			}
			if (OpenExternalHook && ImGui::MenuItem("Open Externally")) OpenExternalHook(Model.GetScriptsFolder() + "/" + Open.File);
			const size_t Users = ObjectsUsingScript(Open.File).size();
			ImGui::TextDisabled("used by %zu object%s", Users, Users == 1 ? "" : "s");
			ImGui::EndMenuBar();
		}
		if (ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows) && ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_S)) bSave = true;
		if (InputTextMultilineStd("##Source", &Open.Text, ImVec2(-FLT_MIN, -FLT_MIN), ImGuiInputTextFlags_AllowTabInput)) Open.bDirty = true;
		if (bSave && Model.WriteScript(Open.File, Open.Text)) Open.bDirty = false;
		if (bRecompile) Model.RecompileScripts(ObjectsUsingScript(Open.File));
		ImGui::End();
	}
	OpenScripts.erase(std::remove_if(OpenScripts.begin(), OpenScripts.end(), [](const FOpenScript& S) { return !S.bOpen; }), OpenScripts.end());
}

// ---------------------------------------------------------------- popups: new / add script, create template
void A2EditorUI::DrawPopups()
{
	if (bOpenNewScriptPopup) { ImGui::OpenPopup("Add Script"); bOpenNewScriptPopup = false; }
	if (bOpenTemplatePopup) { ImGui::OpenPopup("Create Prefab"); bOpenTemplatePopup = false; }

	if (ImGui::BeginPopupModal("Add Script", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		EditorObject* Target = nullptr;
		for (EditorObject& Object : Model.GetObjects()) if (Object.Id == AddScriptTarget) Target = &Object;
		ImGui::Text(Target != nullptr ? "Add a script to %s" : "New script in %s", Target != nullptr ? Target->Name.c_str() : Model.GetScriptsFolder().c_str());
		ImGui::Separator();
		// an existing file of the project, or a new one
		const std::vector<std::string> Files = Model.ListScriptFiles();
		if (Target != nullptr && !Files.empty())
		{
			ImGui::TextUnformatted("Existing script:");
			ImGui::BeginChild("##Files", ImVec2(420.f, 160.f), ImGuiChildFlags_Border);
			for (const std::string& File : Files)
			{
				if (ImGui::Selectable(File.c_str(), File == NewScriptName)) snprintf(NewScriptName, sizeof(NewScriptName), "%s", File.c_str());
			}
			ImGui::EndChild();
		}
		ImGui::SetNextItemWidth(420.f);
		ImGui::InputTextWithHint("##Name", "file name, e.g. myScript.luau", NewScriptName, sizeof(NewScriptName));
		if (Target != nullptr) ImGui::Checkbox("Server only", &bNewScriptServerOnly);
		std::string File = NewScriptName;
		if (!File.empty() && File.find('.') == std::string::npos) File += ".luau";
		const bool bValid = !File.empty() && File.find_first_of("\\:*?\"<>|") == std::string::npos;
		ImGui::BeginDisabled(!bValid);
		if (ImGui::Button(Target != nullptr ? "Add" : "Create"))
		{
			std::string Existing;
			if (!Model.ReadScript(File, Existing))
			{
				Model.WriteScript(File, "-- " + File + "\n-- User script. BeginPlay runs when the gamemode starts; \"props\" holds the values set in the editor.\n\nfunction BeginPlay()\nend\n");
			}
			if (Target != nullptr)
			{
				json Components = json::parse(Target->ComponentsJson, nullptr, false);
				if (!Components.is_object()) Components = json::object();
				Components[File] = { { "script", File }, { "serverOnly", bNewScriptServerOnly }, { "props", json::object() } };
				Model.SetObjectData(Target->Id, "components", Components.dump(), "Add script " + File + " to");
			}
			OpenScriptEditor(File);
			NewScriptName[0] = 0;
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndDisabled();
		ImGui::SameLine();
		if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
		ImGui::EndPopup();
	}

	if (ImGui::BeginPopupModal("Create Prefab", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::Text("Save the %zu selected object(s) as a prefab template (LevelDefinitions/Presets)", Selection.size());
		ImGui::SetNextItemWidth(360.f);
		ImGui::InputTextWithHint("##TemplateName", "name", TemplateName, sizeof(TemplateName));
		ImGui::BeginDisabled(TemplateName[0] == 0);
		if (ImGui::Button("Create"))
		{
			std::string Error;
			if (!Model.CreateTemplate(SelectedIds(), TemplateName, Error)) Model.Log(Error);
			else Model.SetFolder(SelectedIds(), TemplateName); // the source objects become the prefab's first instance
			TemplateName[0] = 0;
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndDisabled();
		ImGui::SameLine();
		if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
		ImGui::EndPopup();
	}
}

// ---------------------------------------------------------------- console
void A2EditorUI::RunConsoleCommand(const std::string& Line)
{
	Model.Log("> " + Line);
	const size_t Space = Line.find(' ');
	const std::string Command = Line.substr(0, Space);
	const std::string Arg = Space == std::string::npos ? std::string() : Line.substr(Space + 1);
	auto FindByName = [this](const std::string& Name) -> EditorObject*
	{
		for (EditorObject& Object : Model.GetObjects()) if (Object.Name == Name || Object.Id == Name) return &Object;
		return nullptr;
	};
	if (Command == "help")
	{
		Model.Log("save | reload | undo | redo | select <name|all|none> | delete | duplicate | goto <name> | spawn <prefab id> | template <name>");
		Model.Log("recompile [all] | script <file> | gamemode <name> | start | stop | list [filter] | prefabs [filter]");
	}
	else if (Command == "save") { std::string E; if (!Model.Save(E)) Model.Log(E); }
	else if (Command == "reload") { std::string E; const std::string P = Model.GetLevelPath(); if (!Model.Load(P, E)) Model.Log(E); Selection.clear(); }
	else if (Command == "undo") Model.Undo();
	else if (Command == "redo") Model.Redo();
	else if (Command == "select" && Arg == "all") { for (const EditorObject& O : Model.GetObjects()) Selection.insert(O.Id); }
	else if ((Command == "select" && Arg == "none") || Line == "clear selection") Selection.clear();
	else if (Command == "select")
	{
		if (EditorObject* O = FindByName(Arg)) { Selection = { O->Id }; LastClicked = O->Id; } else Model.Log("no object " + Arg);
	}
	else if (Command == "delete") { Model.DeleteObjects(SelectedIds()); Selection.clear(); }
	else if (Command == "duplicate") { const auto N = Model.DuplicateObjects(SelectedIds()); Selection = std::set<std::string>(N.begin(), N.end()); }
	else if (Command == "goto")
	{
		EditorObject* O = Arg.empty() ? Primary() : FindByName(Arg);
		if (O != nullptr)
		{
			double W[3];
			Model.LocalToWorld(O->Position, W);
			CamPos[0] = W[0] - 1500.0 * std::cos(CamYaw * DegToRad);
			CamPos[1] = W[1] - 1500.0 * std::sin(CamYaw * DegToRad);
			CamPos[2] = W[2] + 900.0;
			Selection = { O->Id };
			LastClicked = O->Id;
		}
		else Model.Log("no object " + Arg);
	}
	else if (Command == "spawn" || Command == "template")
	{
		const char* Category = Command == "spawn" ? "Prefabs" : "Templates";
		const EditorAsset* Found = nullptr;
		for (const EditorAsset& A : Model.GetAssets()) if ((A.Category == Category || (Command == "spawn" && A.Category == "Meshes")) && A.Name == Arg) Found = &A;
		if (Found == nullptr) Model.Log(std::string("no ") + (Command == "spawn" ? "prefab " : "template ") + Arg);
		else
		{
			const std::string Id = UseAsset(*Found, CameraAheadLocal(1000.0));
			if (!Id.empty()) { Selection = { Id }; LastClicked = Id; }
		}
	}
	else if (Command == "recompile") { if (Arg == "all") Model.RecompileAllScripts(); else Model.RecompileScripts(SelectedIds()); }
	else if (Command == "script") OpenScriptEditor(Arg);
	else if (Command == "gamemode")
	{
		bool bFound = false;
		for (const std::string& G : Model.GetGamemodes()) if (!bFound && G.find(Arg) != std::string::npos) { Model.SelectGamemode(G); Selection.clear(); bFound = true; }
		if (!bFound) Model.Log("no gamemode matching " + Arg);
	}
	else if (Command == "start") { if (!Model.IsGamemodeRunning()) Model.StartGamemode(); }
	else if (Command == "stop") { if (Model.IsGamemodeRunning()) Model.StartGamemode(); }
	else if (Command == "list")
	{
		int Count = 0;
		for (const EditorObject& O : Model.GetObjects())
		{
			if (!Arg.empty() && O.Name.find(Arg) == std::string::npos && O.PrefabType.find(Arg) == std::string::npos) continue;
			Model.Log("  " + O.Name + " [" + O.PrefabType + "] " + O.Id);
			if (++Count >= 200) { Model.Log("  ..."); break; }
		}
	}
	else if (Command == "prefabs")
	{
		int Count = 0;
		for (const EditorAsset& A : Model.GetAssets())
		{
			if (A.Category == "Templates" || (!Arg.empty() && A.Name.find(Arg) == std::string::npos)) continue;
			Model.Log("  " + A.Name);
			if (++Count >= 300) { Model.Log("  ..."); break; }
		}
	}
	else if (!Line.empty()) Model.Log("unknown command (help)");
}
