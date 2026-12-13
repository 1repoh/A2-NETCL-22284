// A2 level editor UI (Dear ImGui 1.90.6 docking). Panels and layout drafted 1:1 from screenshots of the shipping editor:
// menu bar (File Edit Prefab Tools Layout Help Scripts + level title), Hierarchy / Gamemodes, Tool Bar, Viewport (with the
// floating Move Object / Rotate Object windows), Inspector / Scripts, Assets / History Timeline / Console.
#pragma once

#include "EditorModel.h"
#include <set>
#include <functional>
#include <string>

struct ImDrawList;
struct ImVec2;

class A2EditorUI
{
public:
	explicit A2EditorUI(IEditorModel& InModel);

	static void ApplyStyle();
	void Draw(float DeltaTime);
	bool WantsQuit() const { return bQuit; }

	// host hooks: prefab icon lookup (null = none) and the UI scale request (applied by the host between frames)
	std::function<void*(const std::string&)> IconLookup;
	int RequestedUiScale = 0;
	int CurrentUiScale = 1;

	// in-game host hooks (A2 AALevelEditor): the game renders the viewport (transparent panel), projects and picks through the player
	// camera, and the UI camera (CamPos / CamYaw / CamPitch, fly controls) drives the editor pawn.
	bool bGameViewport = false;
	std::function<bool(const double World[3], float& OutX, float& OutY)> ProjectHook;
	std::function<bool(const std::string& Id, double OutCenter[3], double OutExtent[3])> BoundsHook; // world AABB of the object's actor
	std::function<std::string(float X, float Y)> PickHook;              // object id under the screen point ("" = none)
	void GetCamera(double OutPos[3], double& OutYaw, double& OutPitch) const { for (int I = 0; I < 3; ++I) OutPos[I] = CamPos[I]; OutYaw = CamYaw; OutPitch = CamPitch; }
	void SetCamera(const double Pos[3], double Yaw, double Pitch) { for (int I = 0; I < 3; ++I) CamPos[I] = Pos[I]; CamYaw = Yaw; CamPitch = Pitch; bFramed = true; }
	const std::set<std::string>& GetSelection() const { return Selection; }
	bool IsViewportHovered() const { return bViewportHovered; }
	// host hook: open a file / folder in the OS default application (script files: the external editor)
	std::function<void(const std::string& Path)> OpenExternalHook;
	// host-rendered gizmo (in-game: the game's own LocationGizmo / RotationGizmo / ScaleGizmo actors). When GizmoPickHook is set the UI
	// stops drawing its line gizmo for those modes, asks the host which axis is under the cursor and reports the gizmo state every frame;
	// the drag math is unchanged.
	struct FGizmoState
	{
		bool bVisible = false;
		EGizmoMode Mode = EGizmoMode::Position;
		double Origin[3] = {};
		double Axes[3][3] = {};   // world directions of the X / Y / Z handles
		int HoveredAxis = -1;
		int ActiveAxis = -1;      // being dragged
	};
	std::function<void(const FGizmoState&)> GizmoHook;
	std::function<int(float X, float Y)> GizmoPickHook;                // axis (0..2) under the screen point, -1 = none

private:
	void DrawMenuBar();
	void DrawDockSpace();
	void BuildDefaultLayout(unsigned int DockspaceId);
	void DrawHierarchy();
	void DrawGamemodes();
	void DrawToolBar();
	void DrawViewport(float DeltaTime);
	void DrawTransformWindow();
	void DrawInspector();
	void DrawScripts();
	void DrawAssets();
	void DrawHistory();
	void DrawConsole();
	void DrawScriptEditors();
	void DrawPopups();
	void DrawUserScripts(EditorObject& Object);
	void DrawNativeProperties(EditorObject& Object);
	void DrawDataEditor(EditorObject& Object, const char* Field, const char* Title);
	void OpenScriptEditor(const std::string& File);
	void RunConsoleCommand(const std::string& Command);
	std::vector<std::string> ObjectsUsingScript(const std::string& File);
	// world direction of a gizmo axis (Global: world X / Y / Z; Local: the object's rotated axis, through the parent transform)
	void AxisDirection(const EditorObject& Object, int Axis, double Out[3]) const;
	EditorVec3 CameraAheadLocal(double Distance) const;

	// inspector helpers
	bool SectionHeader(const char* Label, bool& bOpen);
	void DrawVec3Row(const char* Label, const char* Format, int Field, const char* ResetLabel);

	// viewport helpers
	bool Project(const double World[3], ImVec2& Out) const;
	void DrawBox(ImDrawList* List, const EditorObject& Object, unsigned int Color, float Thickness);
	void DrawGizmo(ImDrawList* List, const EditorObject& Object);

	// an asset tile double-clicked / dropped: prefabs spawn (returns the new id), materials apply to the selection ("")
	std::string UseAsset(const EditorAsset& Asset, const EditorVec3& Where);
	std::vector<std::string> SelectedIds() const;
	EditorObject* Primary();

	IEditorModel& Model;
	std::set<std::string> Selection;
	std::string LastClicked;
	EGizmoMode Mode = EGizmoMode::Position;
	bool bSnapping = true;
	float SnapPosition = 50.f;
	float SnapRotation = 15.f;
	bool bGlobal = true;
	float FlySpeed = 2828.388127f;
	bool bLocked = false;
	bool bShowTransformWindow = true;
	bool bAdjustPosition = true;
	bool bLayoutBuilt = false;
	bool bQuit = false;
	char HierarchySearch[128] = {};
	char AssetSearch[128] = {};
	char ConsoleInput[256] = {};
	std::vector<std::string> AssetPath; // breadcrumb: first element = category
	bool bSectionTransform = true, bSectionView = true, bSectionScripts = true, bSectionNativeProps = true, bSectionNativeComps = true, bSectionPrefabComps = true;

	// fly camera (UE axes: X forward, Y right, Z up; cm)
	double CamPos[3] = { -2500.0, 0.0, 1800.0 };
	double CamYaw = 0.0, CamPitch = -30.0;
	float ViewMin[2] = {}, ViewSize[2] = { 1, 1 };
	double ViewMatrix[3][3] = {};
	bool bFramed = false;
	bool bViewportHovered = false;
	unsigned int DockspaceNodeId = 0;

	// script editor windows
	struct FOpenScript { std::string File; std::string Text; bool bDirty = false; bool bOpen = true; };
	std::vector<FOpenScript> OpenScripts;
	// popups (opened from menus / buttons, drawn once per frame at the root)
	bool bOpenTemplatePopup = false;
	bool bOpenNewScriptPopup = false;
	std::string AddScriptTarget;      // object id of the "Add Script" popup
	char TemplateName[128] = {};
	char NewScriptName[128] = {};
	bool bNewScriptServerOnly = false;
	// raw JSON text editors of the inspector (object id + field -> text being edited)
	std::string RawEditKey;
	std::string RawEditText;
};
