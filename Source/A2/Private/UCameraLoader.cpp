// @reconstructed
// NOTE: Done: ctor 0x145455640, BeginPlay 0x14545b860 (script message hook lambda 0x145461fd0 -> 0x14544f310), TickComponent 0x145488910,
// NOTE:   EndPlay / OnComponentDestroyed, OnKeyPressed 0x145470050, SaveCameraConfig 0x145481960 (+ Lua table -> JSON 0x14546e9b0),
// NOTE:   ReloadCameras 0x145469700 (luau-lsp settings 0x14545fdf0, LoadCamerasFromDirectory 0x14546cf30, configs 0x145464890 / 0x14546b820,
// NOTE:   CreateCameraBundle 0x1454603e0 + JSON -> Lua 0x14546ae00, directory watchers 0x14472dd80), the watcher callbacks
// NOTE:   OnScriptDirectoryChanged 0x145471390 / OnConfigDirectoryChanged 0x14546f850 (config file load 0x145473740, directory
// NOTE:   suffix strip 0x14547c4f0), debug windows 0x14547d6c0 / 0x14547c5d0 / 0x14547e500 / 0x14547ea00 (Camera Logs) / 0x14547ea20.
#include "UCameraLoader.h"
#include "UA2GameUserSettings.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformProcess.h"
#include "Misc/Paths.h"
#include "lua.h"
#include "UImGuiManager.h"
#include "ULuauScriptRunner.h"
#include "LuauBinding.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Serialization/JsonReader.h"
#include "JsonObjectConverter.h"
#include "HAL/PlatformFileManager.h"
#include "ASpectatorCameraManagerPawn.h"
#include "USpectatorCamera.h"
#include "USpectatorManager.h"
#include "AVRPlayerController.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Pawn.h"
#include "imgui.h"

const char* GImGuiPath_GameplayReplay = "Gameplay/Replay (F6)";
const char* GImGuiPath_SpectatorCameras = "Spectator/Cameras (F2)";
const char* GImGuiPath_SpectatorCurrentCamera = "Spectator/Current Camera (F3)";
const char* GImGuiPath_SpectatorPostProcessing = "Spectator/Post Processing (F7)";
const char* GImGuiPath_SpectatorCameraLogs = "Spectator/Camera Logs (F4)";
const char* GImGuiPath_SpectatorSettings = "Spectator/Settings";


namespace
{
	void CallCameraScriptFunction(const FCameraLoaderEntry& Entry, const char* FunctionName, const TCHAR* Context, const float* DeltaTime);

	// The F2-F7 window keys of TickComponent 0x145488910: toggle the window while the debug windows are shown, else show them and open it.
	void ToggleDebugWindow(UImGuiManager* ImGuiManager, const char* Path)
	{
		if (ImGuiManager == nullptr)
		{
			return; // shipping passes the subsystem unchecked
		}
		if (UImGuiManager::IsShowingWindows()) // 0x149C078C0
		{
			ImGuiManager->ToggleWindow(Path, true); // 0x1445c3fc0
		}
		else
		{
			ImGuiManager->ToggleImGui();          // 0x1445c3e50
			ImGuiManager->OpenWindow(Path, true); // 0x1445c1040
		}
	}
}

UCameraLoader::UCameraLoader()
{
	UserCamerasDirectory = FPaths::Combine(FPlatformProcess::UserDir(), FString("Another-Axiom"), FString("A2"), FString("Cameras"));
	DevCamerasScriptDirectory = FPaths::Combine(FPaths::ProjectContentDir(), FString("Scripts"), FString("DevCameras"));
	CamerasScriptDirectory = FPaths::Combine(FPaths::ProjectContentDir(), FString("Scripts"), FString("Cameras"));
	CameraDirectories = { UserCamerasDirectory, CamerasScriptDirectory };
	CurrentKeybindRemappingCamera = FString("");
	bUnknown_0x160 = false;
	PrimaryComponentTick.bCanEverTick = true; // +0x42 |= 2
	PrimaryComponentTick.TickGroup = TG_PostPhysics; // +0x40 = 4
}

void UCameraLoader::BeginPlay()
{
	Super::BeginPlay();
	PlayerController = GetWorld()->GetFirstPlayerController();
	// scriptRunner +0xB0 (the runner's script message hook) = a lambda capturing this (instance vtable 0x14856dec8, Execute 0x145461fd0,
	// IsSafeToExecute always true) that forwards to 0x14544f310.
	if (scriptRunner != nullptr) // shipping dereferences it unchecked
	{
		scriptRunner->OnScriptMessage.BindLambda([this](uint8 Severity, FString Source, const FLuauBridgeRef& Value)
		{
			OnScriptMessage(Severity, MoveTemp(Source), Value);
		});
	}
	GameUserSettings = Cast<UA2GameUserSettings>(GEngine->GetGameUserSettings());
}

void UCameraLoader::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	DestroyLoadedCameras(); // inlined
	Super::EndPlay(EndPlayReason); // 0x143715a90
}

void UCameraLoader::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14372c3c0
	if (IsValid(PlayerController)) // +0xB8 (RF_MirroredGarbage check)
	{
		UImGuiManager* ImGuiManager = GetWorld()->GetSubsystem<UImGuiManager>(); // 0x1445be300 (looked up again per key in shipping)
		if (PlayerController->WasInputKeyJustPressed(EKeys::F5)) // 0x143d41400
		{
			ReloadCameras(); // 0x145469700
		}
		if (PlayerController->WasInputKeyJustPressed(EKeys::F2))
		{
			ToggleDebugWindow(ImGuiManager, GImGuiPath_SpectatorCameras);
		}
		if (PlayerController->WasInputKeyJustPressed(EKeys::F3))
		{
			ToggleDebugWindow(ImGuiManager, GImGuiPath_SpectatorCurrentCamera);
		}
		if (PlayerController->WasInputKeyJustPressed(EKeys::F4))
		{
			ToggleDebugWindow(ImGuiManager, GImGuiPath_SpectatorCameraLogs);
		}
		if (PlayerController->WasInputKeyJustPressed(EKeys::F6))
		{
			ToggleDebugWindow(ImGuiManager, GImGuiPath_GameplayReplay);
		}
		if (PlayerController->WasInputKeyJustPressed(EKeys::F7))
		{
			ToggleDebugWindow(ImGuiManager, GImGuiPath_SpectatorPostProcessing);
		}
	}
	UWorld* World = GetWorld();
	for (const FCameraLoaderEntry& Entry : LoadedCameras) // +0xA8
	{
		USpectatorCamera* Camera = Cast<USpectatorCamera>(Entry.Component);
		if (PlayerController != nullptr && PlayerController->WasInputKeyJustPressed(Entry.Binding.Key)) // +0xB8 (shipping does not re-check it here)
		{
			cameraManager->SetActiveCamera(Camera, Entry.Binding.Name, 0.5f, 0.5f, 0.5f, World); // 0x1454cbde0
		}
		// NOTE: shipping skips the script ticks while the VM's "Lua disabled" latch 0x149C07DB4 is set; that latch is file-static in
		// ULuauVM.cpp (Luau module, not owned), so it is not consulted here (a disabled VM fails the calls instead).
		bool bAlwaysTick = false;
		if (Entry.L != nullptr && Entry.EnvRef != -1 && lua_checkstack(Entry.L, 2))
		{
			const int Top = lua_gettop(Entry.L);
			lua_getref(Entry.L, Entry.EnvRef);
			lua_getfield(Entry.L, -1, "alwaysTick");
			bAlwaysTick = lua_type(Entry.L, -1) == LUA_TBOOLEAN && lua_toboolean(Entry.L, -1) != 0;
			lua_settop(Entry.L, Top);
		}
		if (bAlwaysTick || (Camera != nullptr && (Camera->isCameraActive || Camera->FollowerCount > 0))) // +0x1A8 / +0x1AC
		{
			CallCameraScriptFunction(Entry, "tick", TEXT("Native Tick"), &DeltaTime); // tick(DeltaTime)
		}
	}
}

void UCameraLoader::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	DestroyLoadedCameras(); // inlined
	ScriptDirectoryChanged.Unbind(); // +0xC0
	ConfigDirectoryChanged.Unbind(); // +0xD0
	Super::OnComponentDestroyed(bDestroyingHierarchy); // 0x14371f9d0
}

// native thunk 0x1453180a0
void UCameraLoader::OnKeyPressed(const FKey& Key)
{
	// 0x145470050: only while a camera is waiting for a new key (CurrentKeybindRemappingCamera +0x150 not empty).
	if (CurrentKeybindRemappingCamera.Len() <= 0)
	{
		return;
	}
	// Key details (0x1433fc630): the key must be in the keyboard menu category (global 0x1497CA9E8) and not AnyKey (0x1497C87B8).
	if (Key.GetMenuCategory() != EKeys::NAME_KeyboardCategory || Key == EKeys::AnyKey)
	{
		return;
	}
	FCameraLoaderEntry* Entry = LoadedCameras.FindByPredicate([this](const FCameraLoaderEntry& Candidate)
	{
		return Candidate.Binding.Name.Equals(CurrentKeybindRemappingCamera, ESearchCase::IgnoreCase); // +0x18 vs +0x150
	});
	if (Key != EKeys::Escape) // 0x1497C8950: Escape keeps the old key
	{
		Entry->Binding.Key = Key; // 0x1433fa2c0 (no null check on Entry in shipping)
	}
	CurrentKeybindRemappingCamera = FString(TEXT(""));
	SaveCameraConfig(Entry->Component, FString(""), false); // 0x145481960
}

// Inlined in EndPlay 0x145461e50 and OnComponentDestroyed 0x14546f6e0.
void UCameraLoader::DestroyLoadedCameras()
{
	for (FCameraLoaderEntry& Entry : LoadedCameras)
	{
		Entry.Component->GetOwner()->Destroy(false, true); // component +0x98 owner, 0x14354b6e0 (no null checks)
	}
	for (FCameraLoaderEntry& Entry : LoadedCameras)
	{
		if (Entry.EnvRef != -1)
		{
			lua_unref(Entry.L, Entry.EnvRef); // 0x144627af0
		}
	}
	LoadedCameras.Empty(); // element dtors (strings, keybinding 0x1453149c0), then ResizeAllocation 0x14390efd0
}

namespace
{
	// 0x1454657f0: env.metadata.defaultKeybind of a loaded camera script (a key name string), or an empty key.
	FKey GetCameraDefaultKeybind(const FCameraLoaderEntry& Entry)
	{
		lua_State* L = Entry.L; // +0x68 (ref +0x70)
		if (L == nullptr || Entry.EnvRef == -1)
		{
			return FKey();
		}
		FKey Result;
		const int Top = lua_gettop(L);
		lua_getref(L, Entry.EnvRef);
		if (lua_type(L, -1) == LUA_TTABLE)
		{
			lua_getfield(L, -1, "metadata");
			if (lua_type(L, -1) == LUA_TTABLE) // type 6
			{
				lua_getfield(L, -1, "defaultKeybind");
				if (lua_type(L, -1) == LUA_TSTRING) // type 5
				{
					Result = FKey(FName(UTF8_TO_TCHAR(lua_tostring(L, -1)))); // 0x14544ec40 -> FName 0x143139f60
				}
			}
		}
		lua_settop(L, Top);
		return Result;
	}

	// 0x14548af40: {"keybind" (omitted when it is the script's default), "script", "customData" (empty object when unset)} as pretty JSON.
	FString SerializeCameraConfig(const FCameraLoaderKeybinding& Config, bool bKeyIsDefault)
	{
		TSharedRef<FJsonObject> Object = MakeShared<FJsonObject>();
		if (!bKeyIsDefault)
		{
			Object->SetStringField(TEXT("keybind"), Config.Key.ToString()); // 0x1431e89b0
		}
		Object->SetStringField(TEXT("script"), Config.Script); // +0x28
		const TSharedPtr<FJsonObject> CustomData = (Config.CustomData.IsSet() && Config.CustomData.GetValue().IsValid())
			? Config.CustomData.GetValue() : MakeShared<FJsonObject>();
		Object->SetObjectField(TEXT("customData"), CustomData);
		FString Out;
		TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Out, 0); // 0x143172830
		FJsonSerializer::Serialize(Object, Writer, true);                           // 0x143180370
		return Out;
	}
}


namespace
{
	// Strict userdata tests of the A2.Vector / A2.Vector2 / A2.New_Quat value types (shipping compares the metatable with the registry
	// entries 0x14957c460 / 0x14957c4a0 / 0x14957c470; the reconstructed binding tags its value userdata instead).
	bool IsValueUserdata(lua_State* L, int Index, int Tag)
	{
		return lua_type(L, Index) == LUA_TUSERDATA && lua_userdatatag(L, Index) == Tag;
	}

	TSharedPtr<FJsonObject> LuaTableToJson(lua_State* L, int Index);

	// 0x14548c960: a Vector / Vector2 / Quat value as {x, y[, z[, w]]}, else null.
	TSharedPtr<FJsonObject> LuaValueTypeToJson(lua_State* L, int Index)
	{
		TSharedPtr<FJsonObject> Object;
		if (IsValueUserdata(L, Index, LuauBinding::TagVector))
		{
			FVector V;
			LuauBinding::ToVector(L, Index, V);
			Object = MakeShared<FJsonObject>();
			Object->SetNumberField(TEXT("x"), V.X);
			Object->SetNumberField(TEXT("y"), V.Y);
			Object->SetNumberField(TEXT("z"), V.Z);
		}
		else if (IsValueUserdata(L, Index, LuauBinding::TagVector2))
		{
			FVector2D V;
			LuauBinding::ToVector2(L, Index, V);
			Object = MakeShared<FJsonObject>();
			Object->SetNumberField(TEXT("x"), V.X);
			Object->SetNumberField(TEXT("y"), V.Y);
		}
		else if (IsValueUserdata(L, Index, LuauBinding::TagQuat))
		{
			FQuat Q;
			LuauBinding::ToQuat(L, Index, Q);
			Object = MakeShared<FJsonObject>();
			Object->SetNumberField(TEXT("x"), Q.X);
			Object->SetNumberField(TEXT("y"), Q.Y);
			Object->SetNumberField(TEXT("z"), Q.Z);
			Object->SetNumberField(TEXT("w"), Q.W);
		}
		return Object;
	}

	// 0x14546a7f0: an empty table, or one whose first key is a number (or not a string), is an array.
	bool IsLuaArray(lua_State* L, int Index)
	{
		bool bArray = true;
		const int Top = lua_gettop(L);
		if (lua_rawiter(L, Index, 0) >= 0)
		{
			if (!lua_isnumber(L, -2))
			{
				bArray = !lua_isstring(L, -2);
			}
		}
		lua_settop(L, Top);
		return bArray;
	}

	// 0x14546e110
	TArray<TSharedPtr<FJsonValue>> LuaArrayToJson(lua_State* L, int Index)
	{
		TArray<TSharedPtr<FJsonValue>> Values;
		Index = lua_absindex(L, Index);
		if (lua_type(L, Index) != LUA_TTABLE)
		{
			return Values;
		}
		for (int Iter = lua_rawiter(L, Index, 0); Iter >= 0; Iter = lua_rawiter(L, Index, Iter))
		{
			const int Value = lua_gettop(L);
			if (TSharedPtr<FJsonObject> Vector = LuaValueTypeToJson(L, Value))
			{
				Values.Add(MakeShared<FJsonValueObject>(Vector));
			}
			else if (lua_type(L, Value) == LUA_TTABLE)
			{
				if (IsLuaArray(L, Value))
				{
					Values.Add(MakeShared<FJsonValueArray>(LuaArrayToJson(L, Value)));
				}
				else
				{
					Values.Add(MakeShared<FJsonValueObject>(LuaTableToJson(L, Value)));
				}
			}
			else if (lua_type(L, Value) == LUA_TNUMBER)
			{
				Values.Add(MakeShared<FJsonValueNumber>(lua_tonumber(L, Value)));
			}
			else if (lua_type(L, Value) == LUA_TSTRING)
			{
				Values.Add(MakeShared<FJsonValueString>(UTF8_TO_TCHAR(lua_tostring(L, Value))));
			}
			else if (lua_type(L, Value) == LUA_TBOOLEAN)
			{
				Values.Add(MakeShared<FJsonValueBoolean>(lua_toboolean(L, Value) != 0));
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Failed to save config: Unsupported type in array")); // :970, record 0x14856d098
			}
			lua_pop(L, 2);
		}
		return Values;
	}

	// 0x14546e9b0: the script's config table as a JSON object (string keys; vectors / quats as {x,y,z,w} objects).
	TSharedPtr<FJsonObject> LuaTableToJson(lua_State* L, int Index)
	{
		TSharedPtr<FJsonObject> Object = MakeShared<FJsonObject>();
		Index = lua_absindex(L, Index);
		if (lua_type(L, Index) != LUA_TTABLE)
		{
			return Object;
		}
		for (int Iter = lua_rawiter(L, Index, 0); Iter >= 0; Iter = lua_rawiter(L, Index, Iter))
		{
			const int Value = lua_gettop(L);
			const FString Key = UTF8_TO_TCHAR(lua_tostring(L, Value - 1));
			if (TSharedPtr<FJsonObject> Vector = LuaValueTypeToJson(L, Value))
			{
				Object->SetObjectField(Key, Vector);
			}
			else if (lua_type(L, Value) == LUA_TTABLE)
			{
				if (IsLuaArray(L, Value))
				{
					Object->SetArrayField(Key, LuaArrayToJson(L, Value));
				}
				else
				{
					Object->SetObjectField(Key, LuaTableToJson(L, Value));
				}
			}
			else if (lua_type(L, Value) == LUA_TNUMBER)
			{
				Object->SetNumberField(Key, lua_tonumber(L, Value));
			}
			else if (lua_type(L, Value) == LUA_TSTRING)
			{
				Object->SetStringField(Key, UTF8_TO_TCHAR(lua_tostring(L, Value)));
			}
			else if (lua_type(L, Value) == LUA_TBOOLEAN)
			{
				Object->SetBoolField(Key, lua_toboolean(L, Value) != 0);
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Failed to save config: Unsupported type in object")); // :917, record 0x14856d008
			}
			lua_pop(L, 2);
		}
		return Object;
	}

	void PushJsonObject(lua_State* L, const TSharedPtr<FJsonObject>& Object);

	// 0x14546bc90
	void PushJsonValue(lua_State* L, const TSharedPtr<FJsonValue>& Value)
	{
		switch (Value->Type)
		{
		case EJson::String:
			lua_pushstring(L, TCHAR_TO_UTF8(*Value->AsString()));
			break;
		case EJson::Number:
			lua_pushnumber(L, Value->AsNumber()); // 0x14546f250
			break;
		case EJson::Boolean:
			lua_pushboolean(L, Value->AsBool());
			break;
		case EJson::Array:
		{
			lua_createtable(L, 0, 0);
			const TArray<TSharedPtr<FJsonValue>> Elements = Value->AsArray();
			for (int32 ElementIndex = 0; ElementIndex < Elements.Num(); ++ElementIndex)
			{
				PushJsonValue(L, Elements[ElementIndex]);
				lua_rawseti(L, -2, ElementIndex + 1);
			}
			break;
		}
		case EJson::Object:
			PushJsonObject(L, Value->AsObject());
			break;
		default:
			lua_pushnil(L);
			break;
		}
	}

	// 0x14546ae00: {x,y,z} -> Vector, {x,y} -> Vector2, {x,y,z,w} -> Quat (exact field counts), else a table of the converted fields.
	void PushJsonObject(lua_State* L, const TSharedPtr<FJsonObject>& Object)
	{
		const int32 NumFields = Object->Values.Num();
		if (NumFields == 3 && Object->HasField(TEXT("x")) && Object->HasField(TEXT("y")) && Object->HasField(TEXT("z")))
		{
			LuauBinding::PushVector(L, FVector(Object->GetNumberField(TEXT("x")), Object->GetNumberField(TEXT("y")), Object->GetNumberField(TEXT("z"))));
			return;
		}
		if (NumFields == 2 && Object->HasField(TEXT("x")) && Object->HasField(TEXT("y")))
		{
			LuauBinding::PushVector2(L, FVector2D(Object->GetNumberField(TEXT("x")), Object->GetNumberField(TEXT("y"))));
			return;
		}
		if (NumFields == 4 && Object->HasField(TEXT("x")) && Object->HasField(TEXT("y")) && Object->HasField(TEXT("z")) && Object->HasField(TEXT("w")))
		{
			LuauBinding::PushQuat(L, FQuat(Object->GetNumberField(TEXT("x")), Object->GetNumberField(TEXT("y")),
				Object->GetNumberField(TEXT("z")), Object->GetNumberField(TEXT("w"))));
			return;
		}
		lua_createtable(L, 0, 0);
		for (const TPair<FString, TSharedPtr<FJsonValue>>& Field : Object->Values)
		{
			PushJsonValue(L, Field.Value);
			lua_setfield(L, -2, TCHAR_TO_UTF8(*Field.Key));
		}
	}

	// 0x145473040: loads and parses a JSON file.
	bool LoadJsonFile(const FString& Path, TSharedPtr<FJsonObject>& OutObject)
	{
		FString Text;
		FFileHelper::LoadFileToString(Text, *Path);
		if (FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Text), OutObject))
		{
			return true;
		}
		UE_LOG(LogTemp, Warning, TEXT("Failed to read json object")); // :49, record 0x14856cd60
		return false;
	}

	// 0x145482630
	void SaveJsonFile(const FString& Path, const TSharedPtr<FJsonObject>& Object)
	{
		FString Out;
		TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Out, 0);
		FJsonSerializer::Serialize(Object.ToSharedRef(), Writer, true);
		FFileHelper::SaveStringToFile(Out, *Path, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0);
	}

	// 0x14546b820: a camera config JSON (FCameraInfo fields + "customData"); Name is the file's base name.
	TOptional<FCameraLoaderKeybinding> ParseCameraConfig(const FString& Json, const FString& Name)
	{
		TSharedPtr<FJsonObject> Object;
		if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json), Object) || !Object.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to read json object")); // :155, record 0x14856ce08
			return {};
		}
		FCameraInfo Info;
		FJsonObjectConverter::JsonObjectToUStruct(Object.ToSharedRef(), FCameraInfo::StaticStruct(), &Info, 0, 0); // 0x145312560 / 0x143fab1b0
		FCameraLoaderKeybinding Binding;
		Binding.Key = Info.keybind;
		Binding.Name = Name;
		Binding.Script = Info.script;
		const TSharedPtr<FJsonObject>* CustomData = nullptr;
		if (Object->TryGetObjectField(TEXT("customData"), CustomData))
		{
			Binding.CustomData = *CustomData;
		}
		const TSharedPtr<FJsonValue>* Keybind = Object->Values.Find(TEXT("keybind"));
		Binding.bUnknown50 = Keybind != nullptr && Keybind->IsValid() && (*Keybind)->Type == EJson::String;
		return Binding;
	}

	// Calls env[FunctionName] (when it is a function) under pcall. Shipping runs it in a coroutine ("Native Main" / "Native Tick",
	// 0x144601710 / 0x144601530) with an error closure (0x14544e3f0 / 0x14544e4e0) that reports to the script runner.
	void CallCameraScriptFunction(const FCameraLoaderEntry& Entry, const char* FunctionName, const TCHAR* Context, const float* DeltaTime)
	{
		lua_State* L = Entry.L;
		if (L == nullptr || Entry.EnvRef == -1 || !lua_checkstack(L, 3))
		{
			return;
		}
		const int Top = lua_gettop(L);
		lua_getref(L, Entry.EnvRef);
		lua_getfield(L, -1, FunctionName);
		if (lua_isfunction(L, -1))
		{
			int NumArgs = 0;
			if (DeltaTime != nullptr)
			{
				lua_pushnumber(L, *DeltaTime);
				NumArgs = 1;
			}
			LuauBinding::PCall(L, NumArgs, 0, Context);
		}
		lua_settop(L, Top);
	}
}

// 0x145481960
bool UCameraLoader::SaveCameraConfig(UActorComponent* Component, FString Suffix, bool bReadScriptConfig)
{
	FCameraLoaderEntry* Entry = LoadedCameras.FindByPredicate([Component](const FCameraLoaderEntry& Candidate)
	{
		return Candidate.Component == Component; // +0x78
	});
	if (Entry == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to save config: Could not find camera bundle")); // :987, record 0x14856d128
		return false;
	}
	if (Suffix.Equals(TEXT(""), ESearchCase::CaseSensitive)) // 0x142ff4540
	{
		JustSavedConfigs.Add(Entry->Binding.Name); // +0x100 (the config watcher skips the file it is about to see change)
	}
	if (Entry->Binding.Name.Equals(TEXT(""), ESearchCase::CaseSensitive))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to save config: Camera has no id")); // :998, record 0x14856d1b8
		return false;
	}

	FCameraLoaderKeybinding Config;
	Config.Name = Entry->Binding.Name;
	Config.Script = Entry->Binding.Script;
	if (Suffix.Len() <= 0 || Entry->Binding.Name.EndsWith(Suffix, ESearchCase::IgnoreCase)) // 0x142fc45e0
	{
		Config.Key = Entry->Binding.Key; // 0x1433fa2c0
	}
	if (bReadScriptConfig)
	{
		lua_State* L = Entry->L;
		const int Top = lua_gettop(L);
		lua_getref(L, Entry->EnvRef);
		lua_getfield(L, -1, "config");
		if (lua_type(L, -1) != LUA_TTABLE)
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to save config: Config is invalid")); // :1017, record 0x14856d230
			lua_settop(L, Top);
			return false;
		}
		TSharedPtr<FJsonObject> ScriptConfig = LuaTableToJson(L, -1); // 0x14546e9b0
		lua_settop(L, Top);
		if (!ScriptConfig.IsValid())
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to save config: Config is invalid")); // :1023, record 0x14856d2a8
			return false;
		}
		Entry->Binding.CustomData = ScriptConfig;
	}
	Config.CustomData = Entry->Binding.CustomData;
	const bool bKeyIsDefault = Entry->Binding.Key.GetFName() == GetCameraDefaultKeybind(*Entry).GetFName(); // 0x1454657f0
	const FString Json = SerializeCameraConfig(Config, bKeyIsDefault);
	if (!Suffix.Equals(TEXT(""), ESearchCase::CaseSensitive))
	{
		Suffix = FString(".") + Suffix;
	}
	const FString Path = FPaths::Combine(FPaths::Combine(Entry->ConfigPath, FString("Configs")), Config.Name + Suffix + FString(".json")); // 0x1454655b0
	FFileHelper::SaveStringToFile(Json, *Path, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0); // 0x1430f1a60
	UE_LOG(LogTemp, Warning, TEXT("Saved camera config to %s: %s"), *Path, *Json); // :1039, record 0x14856d2c8
	return true;
}


// 0x14545fdf0 (UserDir, ScriptsDir): keeps <UserDir>/Behaviors/.vscode/settings.json (copied from the scripts' one when missing) pointing
// at the project's luau-lsp definition / documentation files.
void UCameraLoader::SetupBehaviorsLuauLsp(FString UserDirectory, FString ScriptsDirectory)
{
	UserDirectory = FPaths::Combine(UserDirectory, FString("Behaviors"));
	ScriptsDirectory = FPaths::Combine(ScriptsDirectory, FString("Behaviors"));
	const FString SettingsName = FString(".vscode/settings.json");
	const FString UserSettings = FPaths::Combine(UserDirectory, SettingsName);
	const FString ScriptSettings = FPaths::Combine(ScriptsDirectory, SettingsName);
	if (!FPaths::FileExists(UserSettings)) // 0x1411067d0
	{
		const FString VscodeDirectory = FPaths::Combine(UserDirectory, FString(".vscode"));
		if (!IFileManager::Get().DirectoryExists(*VscodeDirectory)) // vtable +0x50
		{
			IFileManager::Get().MakeDirectory(*VscodeDirectory, true); // vtable +0x58
		}
		FPlatformFileManager::Get().GetPlatformFile().CopyFile(*UserSettings, *ScriptSettings); // vtable +0x1D8
	}
	TSharedPtr<FJsonObject> ScriptJson;
	TSharedPtr<FJsonObject> UserJson;
	if (!LoadJsonFile(ScriptSettings, ScriptJson) || !LoadJsonFile(UserSettings, UserJson))
	{
		return;
	}
	// 0x1454583d0: UserJson[Key] = the script settings' Key entries made absolute against the scripts' Behaviors directory.
	auto MergePaths = [&ScriptJson, &ScriptsDirectory, &UserJson](const FString& Key)
	{
		const TArray<TSharedPtr<FJsonValue>>* Entries = nullptr;
		if (ScriptJson->TryGetArrayField(Key, Entries))
		{
			TArray<TSharedPtr<FJsonValue>> Absolute;
			for (const TSharedPtr<FJsonValue>& Entry : *Entries)
			{
				Absolute.Add(MakeShared<FJsonValueString>(FPaths::ConvertRelativePathToFull(FPaths::Combine(ScriptsDirectory, Entry->AsString()))));
			}
			UserJson->SetArrayField(Key, Absolute);
		}
	};
	MergePaths(FString("luau-lsp.types.definitionFiles"));
	MergePaths(FString("luau-lsp.types.documentationFiles"));
	SaveJsonFile(UserSettings, UserJson); // 0x145482630
}

// 0x145464890: every parsable <ConfigDirectory>/*.json.
TArray<FCameraLoaderKeybinding> UCameraLoader::ReadCameraConfigs(const FString& ConfigDirectory)
{
	TArray<FCameraLoaderKeybinding> Configs;
	if (!FPaths::DirectoryExists(ConfigDirectory)) // 0x141104d20
	{
		return Configs;
	}
	TArray<FString> Files;
	IFileManager::Get().FindFiles(Files, *ConfigDirectory, TEXT("json")); // vtable +0x70
	for (const FString& File : Files)
	{
		const FString Path = FPaths::Combine(ConfigDirectory, File);
		FString Json;
		FFileHelper::LoadFileToString(Json, *Path); // 0x145473740
		TOptional<FCameraLoaderKeybinding> Config = ParseCameraConfig(Json, FPaths::GetBaseFilename(Path, true));
		if (Config.IsSet())
		{
			Configs.Add(MoveTemp(Config.GetValue()));
		}
	}
	return Configs;
}

// 0x1454603e0 (UCameraLoader::CreateCameraBundle per RTTI). Loads the camera script with env.config = the binding's custom data (or {}),
// takes env.camera as the camera component and appends the loaded camera; or, given ExistingEntry, reloads that camera's script.
FCameraLoaderEntry* UCameraLoader::CreateCameraBundle(FCameraLoaderKeybinding& Binding, const FString& Directory, FCameraLoaderEntry* ExistingEntry)
{
	// PreLoad functor 0x145490520 (CreateCameraBundle::lambda_1)
	TSharedPtr<FJsonObject> CustomData = Binding.CustomData.IsSet() ? Binding.CustomData.GetValue() : TSharedPtr<FJsonObject>();
	const bool bHasCustomData = Binding.CustomData.IsSet();
	TFunction<void(ScriptInfo&)> PreLoad = [bHasCustomData, CustomData](ScriptInfo& Script)
	{
		lua_State* L = Script.Env.L;
		lua_getref(L, Script.Env.Ref);
		if (bHasCustomData && CustomData.IsValid())
		{
			PushJsonObject(L, CustomData); // 0x14546ae00
		}
		else
		{
			lua_createtable(L, 0, 0);
		}
		lua_setfield(L, -2, "config");
		lua_pop(L, 1);
	};
	if (ExistingEntry != nullptr)
	{
		// The entry's +0x58..+0x77 (ScriptName, L, EnvRef) is the ScriptInfo the runner reloads in place (0x1446108d0).
		ScriptInfo Script;
		Script.Name = ExistingEntry->ScriptName;
		Script.Env.L = ExistingEntry->L;
		Script.Env.Ref = ExistingEntry->EnvRef;
		// NOTE: as in LoadCamerasFromDirectory, the runner's FolderLocation is pointed at the camera's Behaviors directory (the
		// reload looks in the search directories first, see ULuauScriptRunner::ReloadScript).
		scriptRunner->FolderLocation = FPaths::Combine(Directory, FString("Behaviors")); // +0xE0
		scriptRunner->ReloadScript(Script, MoveTemp(PreLoad));
		Script.Env.Ref = -1; // the entry keeps its reference
		if (!Binding.bUnknown50)
		{
			Binding.Key = GetCameraDefaultKeybind(*ExistingEntry); // 0x1454657f0
		}
		if (&ExistingEntry->Binding != &Binding)
		{
			ExistingEntry->Binding = Binding; // key 0x1433fa2c0, Name, Script, CustomData, +0x50
		}
		return ExistingEntry;
	}
	ScriptInfo* Info = scriptRunner->LoadScript(Binding.Script, MoveTemp(PreLoad)); // 0x144611bb0
	if (Info == nullptr)
	{
		return nullptr;
	}
	lua_State* L = Info->Env.L;
	lua_getref(L, Info->Env.Ref);
	lua_getfield(L, -1, "camera");
	UActorComponent* Component = Cast<UActorComponent>(LuauBinding::ToObject(L, -1)); // 0x145450a20
	lua_pop(L, 1);
	const int32 EnvRef = lua_ref(L, -1); // the bundle's own reference to the environment
	lua_pop(L, 1);

	FCameraLoaderEntry& Entry = LoadedCameras.AddDefaulted_GetRef();
	Entry.ScriptName = Info->Name;
	Entry.L = L;
	Entry.EnvRef = EnvRef;
	Entry.Component = Component;
	Entry.ConfigPath = Directory;
	if (!Binding.bUnknown50) // no explicit keybind in the config: the script's metadata.defaultKeybind
	{
		Binding.Key = GetCameraDefaultKeybind(Entry); // 0x1454657f0
	}
	Entry.Binding = Binding;
	return &Entry;
}

// 0x14546cf30
void UCameraLoader::LoadCamerasFromDirectory(const FString& Directory)
{
	TArray<FCameraLoaderKeybinding> Configs = ReadCameraConfigs(FPaths::Combine(Directory, FString("Configs")));
	const FString BehaviorsDirectory = FPaths::Combine(Directory, FString("Behaviors"));
	scriptRunner->FolderLocation = BehaviorsDirectory; // +0xE0
	for (FCameraLoaderKeybinding& Config : Configs)
	{
		CreateCameraBundle(Config, Directory);
	}
	// Scripts without a config get a default one, saved right away.
	TArray<FString> Scripts;
	IFileManager::Get().FindFiles(Scripts, *BehaviorsDirectory, TEXT("luau")); // vtable +0x70
	TArray<FString> NewScripts;
	for (const FString& Script : Scripts)
	{
		const bool bLoaded = LoadedCameras.ContainsByPredicate([&Script](const FCameraLoaderEntry& Entry) // 0x145450830
		{
			return Entry.Binding.Script.Equals(Script, ESearchCase::IgnoreCase);
		});
		if (!bLoaded)
		{
			NewScripts.Add(Script);
		}
	}
	for (const FString& Script : NewScripts)
	{
		FCameraLoaderKeybinding Binding;
		Binding.Name = FPaths::GetBaseFilename(Script, true); // 0x141109ce0
		Binding.Script = Script;
		if (FCameraLoaderEntry* Entry = CreateCameraBundle(Binding, Directory))
		{
			SaveCameraConfig(Entry->Component, FString(""), false); // 0x145481960
		}
	}
}

// 0x145469700
void UCameraLoader::ReloadCameras()
{
	SetupBehaviorsLuauLsp(UserCamerasDirectory, CamerasScriptDirectory); // 0x14545fdf0 (+0x110, +0x130)
	for (FCameraLoaderEntry& Entry : LoadedCameras)
	{
		Entry.Component->GetOwner()->Destroy(false, true); // 0x1434fb6e0
	}
	ScriptDirectoryChanged.Unbind(); // +0xC0
	ConfigDirectoryChanged.Unbind(); // +0xD0
	for (FCameraLoaderEntry& Entry : LoadedCameras)
	{
		if (Entry.EnvRef != -1)
		{
			lua_unref(Entry.L, Entry.EnvRef);
		}
	}
	LoadedCameras.Empty(); // 0x145461c00
	ScriptDirectoryWatchers.Empty();
	ConfigDirectoryWatchers.Empty();
	scriptRunner->UnloadScripts(); // 0x144623390
	for (const FString& Directory : CameraDirectories) // +0x140
	{
		scriptRunner->AddSearchDirectory(FPaths::Combine(Directory, FString("Behaviors"))); // 0x1445ff8e0
	}
	for (const FString& Directory : CameraDirectories) // +0x140
	{
		LoadCamerasFromDirectory(Directory); // 0x14546cf30
	}
	UWorld* World = GetWorld();
	for (FCameraLoaderEntry& Entry : LoadedCameras)
	{
		CallCameraScriptFunction(Entry, "main", TEXT("Native Main"), nullptr);
		USpectatorCamera* Camera = Cast<USpectatorCamera>(Entry.Component);
		if (Camera != nullptr)
		{
			Camera->CameraLoader = this; // +0x250 (shipping stores unconditionally)
		}
		if (Entry.Binding.Name == GameUserSettings->DefaultCameraId) // +0x330 -> +0x168
		{
			UE_LOG(LogTemp, Warning, TEXT("cameraloader SWITCHING CAMERA TO cam @ %s called %s"),
				Camera ? *Camera->cameraPosition.ToString() : TEXT(""), *Entry.Binding.Name); // :485, record 0x14856cec8
			cameraManager->SetActiveCamera(Camera, Entry.Binding.Name, 0.5f, 0.5f, 0.5f, World); // 0x1454cbde0
		}
	}
	// +0xC0 / +0xD0 -> OnScriptDirectoryChanged 0x145471390 / OnConfigDirectoryChanged 0x14546f850 (bound only when unbound)
	if (!ScriptDirectoryChanged.IsBound())
	{
		ScriptDirectoryChanged.BindUObject(this, &UCameraLoader::OnScriptDirectoryChanged);
	}
	if (!ConfigDirectoryChanged.IsBound())
	{
		ConfigDirectoryChanged.BindUObject(this, &UCameraLoader::OnConfigDirectoryChanged);
	}
	for (const FString& Directory : CameraDirectories) // +0x140
	{
		UDirectoryWatcher* ScriptWatcher = NewObject<UDirectoryWatcher>(GetTransientPackage());
		ScriptWatcher->StartWatching(FPaths::Combine(Directory, FString("Behaviors")), ScriptDirectoryChanged); // 0x1454647f0, 0x14472dd80
		ScriptDirectoryWatchers.Add(ScriptWatcher);
		UDirectoryWatcher* ConfigWatcher = NewObject<UDirectoryWatcher>(GetTransientPackage());
		ConfigWatcher->StartWatching(FPaths::Combine(Directory, FString("Configs")), ConfigDirectoryChanged); // 0x1454655b0, 0x14472dd80
		ConfigDirectoryWatchers.Add(ConfigWatcher);
	}
	if (!bUnknown_0x160) // +0x160: the debug windows are registered once
	{
		RegisterDebugWindows();
	}
	bUnknown_0x160 = true;
}

namespace
{
	// 0x14547c4f0: Directory without its trailing "/<Suffix>" (empty when Directory does not end with Suffix).
	FString DirectoryWithoutSuffix(FString Directory, FString Suffix)
	{
		if (!Directory.EndsWith(Suffix, ESearchCase::IgnoreCase))
		{
			return FString();
		}
		return Directory.Left(FMath::Max(0, Directory.Len() - (Suffix.Len() + 1)));
	}

	// 0x145473740: a camera config file (named after the file's base name), unset when unreadable or invalid.
	TOptional<FCameraLoaderKeybinding> LoadCameraConfig(const FString& Path)
	{
		FString Json;
		FFileHelper::LoadFileToString(Json, *Path);
		return ParseCameraConfig(Json, FPaths::GetBaseFilename(Path, true));
	}

	// The element destructor of LoadedCameras (strings, keybinding, and the environment reference).
	void ReleaseCameraEnvironment(FCameraLoaderEntry& Entry)
	{
		if (Entry.EnvRef != -1)
		{
			lua_unref(Entry.L, Entry.EnvRef); // 0x144627af0
			Entry.EnvRef = -1;
		}
	}
}

// 0x145471390
void UCameraLoader::OnScriptDirectoryChanged(FFileChangedInfo Info)
{
	const FString ScriptName = FPaths::GetCleanFilename(Info.FileName); // 0x143169f40
	scriptRunner->InvalidateScript(ScriptName); // +0x350, 0x144619a30
	if (Info.Action == EFileChangeAction::Deleted)
	{
		for (FCameraLoaderEntry& Entry : LoadedCameras)
		{
			if (Entry.ScriptName.Equals(ScriptName, ESearchCase::IgnoreCase)) // +0x58
			{
				if (cameraManager->activeCamera.Get() == Entry.Component) // +0x348 -> +0x4E0
				{
					cameraManager->activeCamera = nullptr;
				}
				Entry.Component->GetOwner()->Destroy(false, true); // 0x1434fb6e0
			}
		}
		// 0x145451940: drop every camera of the script
		LoadedCameras.RemoveAll([&ScriptName](FCameraLoaderEntry& Entry)
		{
			if (!Entry.ScriptName.Equals(ScriptName, ESearchCase::IgnoreCase))
			{
				return false;
			}
			ReleaseCameraEnvironment(Entry);
			return true;
		});
		return;
	}
	bool bReloaded = false;
	for (FCameraLoaderEntry& Entry : LoadedCameras)
	{
		if (!Entry.ScriptName.Equals(ScriptName, ESearchCase::IgnoreCase))
		{
			continue;
		}
		bReloaded = true;
		const FString ConfigPath = Entry.ConfigPath; // +0x80
		CreateCameraBundle(Entry.Binding, ConfigPath, &Entry); // 0x1454603e0 (reload)
		if (cameraManager->ActiveCameraName.Equals(Entry.Binding.Name, ESearchCase::IgnoreCase)) // +0x328 vs +0x18
		{
			cameraManager->SetActiveCamera(Cast<USpectatorCamera>(Entry.Component), Entry.Binding.Name, 0.5f, 0.5f, 0.5f, GetWorld()); // 0x1454cbde0
		}
	}
	if (bReloaded)
	{
		return;
	}
	// A new script: a default binding, saved right away (as LoadCamerasFromDirectory does for scripts without a config).
	FCameraLoaderKeybinding Binding;
	Binding.Name = FPaths::GetBaseFilename(Info.FileName, true); // 0x143169ce0
	Binding.Script = ScriptName;
	const FString Directory = DirectoryWithoutSuffix(Info.Directory, FString("Behaviors")); // 0x14547c4f0
	// NOTE: as in LoadCamerasFromDirectory, LoadScript resolves the script against FolderLocation (shipping: the search directories).
	scriptRunner->FolderLocation = FPaths::Combine(Directory, FString("Behaviors"));
	if (FCameraLoaderEntry* Entry = CreateCameraBundle(Binding, Directory, nullptr))
	{
		SaveCameraConfig(Entry->Component, FString(""), false); // 0x145481960
	}
}

// 0x14546f850
void UCameraLoader::OnConfigDirectoryChanged(FFileChangedInfo Info)
{
	const FString Name = FPaths::GetBaseFilename(Info.FileName, true); // 0x143169ce0
	// SaveCameraConfig's own writes are announced in JustSavedConfigs (+0x100): skipped once
	if (JustSavedConfigs.Contains(Name))
	{
		JustSavedConfigs.Remove(Name); // 0x140fbcd50
		return;
	}
	if (Info.Action == EFileChangeAction::Deleted)
	{
		const int32 Index = LoadedCameras.IndexOfByPredicate([&Name](const FCameraLoaderEntry& Entry)
		{
			return Entry.Binding.Name.Equals(Name, ESearchCase::IgnoreCase); // +0x18
		});
		if (Index != INDEX_NONE)
		{
			FCameraLoaderEntry& Entry = LoadedCameras[Index];
			Entry.Component->GetOwner()->Destroy(false, true); // 0x1434fb6e0
			ReleaseCameraEnvironment(Entry);
			LoadedCameras.RemoveAt(Index);
		}
		return;
	}
	bool bFound = false;
	for (FCameraLoaderEntry& Entry : LoadedCameras)
	{
		if (!Entry.Binding.Name.Equals(Name, ESearchCase::IgnoreCase))
		{
			continue;
		}
		bFound = true;
		const FString ConfigPath = Entry.ConfigPath; // +0x80
		const FString Path = FPaths::Combine(FPaths::Combine(ConfigPath, FString("Configs")), Name + FString(".json"));
		TOptional<FCameraLoaderKeybinding> Config = LoadCameraConfig(Path); // 0x145473740
		if (!Config.IsSet())
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to reload json for %s"), *Name); // CameraLoader.cpp:620
			return;
		}
		CreateCameraBundle(Config.GetValue(), ConfigPath, &Entry); // 0x1454603e0 (reload)
		if (cameraManager->ActiveCameraName.Equals(Entry.Binding.Name, ESearchCase::IgnoreCase)) // +0x328 vs +0x18
		{
			cameraManager->SetActiveCamera(Cast<USpectatorCamera>(Entry.Component), Entry.Binding.Name, 0.5f, 0.5f, 0.5f, GetWorld()); // 0x1454cbde0
		}
	}
	if (bFound)
	{
		return;
	}
	// A new config: its camera is loaded (not saved again).
	TOptional<FCameraLoaderKeybinding> Config = LoadCameraConfig(FPaths::Combine(Info.Directory, Info.FileName)); // 0x145473740
	if (Config.IsSet())
	{
		const FString Directory = DirectoryWithoutSuffix(Info.Directory, FString("Configs")); // 0x14547c4f0
		scriptRunner->FolderLocation = FPaths::Combine(Directory, FString("Behaviors")); // NOTE: see OnScriptDirectoryChanged
		CreateCameraBundle(Config.GetValue(), Directory, nullptr);
	}
}

// 0x14544f310 (through the BeginPlay lambda 0x145461fd0)
void UCameraLoader::OnScriptMessage(uint8 Severity, FString Source, const FLuauBridgeRef& Value)
{
	const FLuauBridgeRef Copy = Value.Duplicate(); // 0x1445e62c0, released (lua_unref) on return
	FLuauScriptLogSource* LogSource = ScriptLog.FindOrAddSource(scriptRunner, MoveTemp(Source)); // +0x168, 0x144609a40
	ScriptLog.AddValue(LogSource, Severity, Copy); // 0x144614390
}

// 0x14547ea00
void UCameraLoader::DrawCameraLogsWindow()
{
	ScriptLog.Draw(); // +0x168, 0x14461a510
}

// Registered once by ReloadCameras 0x145469700 (functions 0x14547e9f0 / 0x14547c5d0 / 0x14547ea10 / 0x14547ea00 / 0x14547ea20).
void UCameraLoader::RegisterDebugWindows()
{
	UImGuiManager* ImGuiManager = GetWorld()->GetSubsystem<UImGuiManager>(); // 0x1445be300
	if (ImGuiManager == nullptr)
	{
		return; // shipping passes the subsystem unchecked
	}
	ImGuiManager->RegisterWindow(GImGuiPath_SpectatorCameras, this, FSimpleDelegate::CreateUObject(this, &UCameraLoader::DrawCamerasWindow), FImGuiWindowInstanceNameDelegate()); // 0x1454515a0
	ImGuiManager->RegisterWindow(GImGuiPath_SpectatorCurrentCamera, this, FSimpleDelegate::CreateUObject(this, &UCameraLoader::DrawCurrentCameraWindow), FImGuiWindowInstanceNameDelegate());
	ImGuiManager->RegisterWindow(GImGuiPath_SpectatorPostProcessing, this, FSimpleDelegate::CreateUObject(this, &UCameraLoader::DrawPostProcessingWindow), FImGuiWindowInstanceNameDelegate());
	ImGuiManager->RegisterWindow(GImGuiPath_SpectatorCameraLogs, this, FSimpleDelegate::CreateUObject(this, &UCameraLoader::DrawCameraLogsWindow), FImGuiWindowInstanceNameDelegate()); // 0x14547ea00
	ImGuiManager->RegisterWindow(GImGuiPath_SpectatorSettings, this, FSimpleDelegate::CreateUObject(this, &UCameraLoader::DrawSettingsWindow), FImGuiWindowInstanceNameDelegate());
}

// 0x14547d6c0 (thunk 0x14547e9f0): "Spectator/Cameras (F2)".
void UCameraLoader::DrawCamerasWindow()
{
	if (ImGui::Button("Reload All"))
	{
		ReloadCameras(); // 0x145469700
	}
	if (ImGui::BeginCombo("Select default camera", TCHAR_TO_UTF8(*GameUserSettings->DefaultCameraId), 0)) // 0x144432ec0
	{
		for (const FCameraLoaderEntry& Entry : LoadedCameras)
		{
			if (ImGui::Selectable(TCHAR_TO_UTF8(*Entry.Binding.Name), false, 0, ImVec2(0.0f, 0.0f)))
			{
				GameUserSettings->DefaultCameraId = Entry.Binding.Name; // +0x168
				GameUserSettings->SaveConfig(CPF_Config, nullptr, GConfig, true); // 0x1433382d0
			}
		}
		ImGui::EndCombo(); // 0x14448d880
	}
	UWorld* World = GetWorld();
	ASpectatorCameraManagerPawn* Pawn = Cast<ASpectatorCameraManagerPawn>(World->GetFirstPlayerController()->GetPawn()); // +0x2D8
	FString CurrentName = FString("None");
	for (const FCameraLoaderEntry& Entry : LoadedCameras)
	{
		if (Pawn != nullptr && Entry.Component == Pawn->activeCamera) // shipping reads Pawn +0x4E0 unchecked
		{
			CurrentName = Entry.Binding.Name;
			break;
		}
	}
	if (ImGui::BeginCombo("Select current camera", TCHAR_TO_UTF8(*CurrentName), 0))
	{
		for (const FCameraLoaderEntry& Entry : LoadedCameras)
		{
			if (ImGui::Selectable(TCHAR_TO_UTF8(*Entry.Binding.Name), false, 0, ImVec2(0.0f, 0.0f)))
			{
				cameraManager->SetActiveCamera(Cast<USpectatorCamera>(Entry.Component), Entry.Binding.Name, 0.0f, 0.0f, 0.0f, World); // 0x1454cbde0
			}
		}
		ImGui::EndCombo();
	}
	if (ImGui::BeginTable("Cameras", 4, 0x27C0, ImVec2(0.0f, 0.0f), 0.0f)) // flags: dword 0x1495df920
	{
		ImGui::TableSetupColumn("Switch to", 0, 0.0f, 0);
		ImGui::TableSetupColumn("Camera ID", 0, 0.0f, 0);
		ImGui::TableSetupColumn("Keybinds", 0, 0.0f, 0);
		ImGui::TableSetupColumn("Edit", 0, 0.0f, 0);
		ImGui::TableHeadersRow(); // 0x14457e100
		for (FCameraLoaderEntry& Entry : LoadedCameras)
		{
			ImGui::PushID(TCHAR_TO_UTF8(*Entry.Binding.Name)); // 0x1445110f0
			ImGui::TableNextRow(0, 0.0f); // 0x14457f620
			ImGui::TableNextColumn();
			if (ImGui::SmallButton("Activate")) // 0x144569350
			{
				cameraManager->SetActiveCamera(Cast<USpectatorCamera>(Entry.Component), Entry.Binding.Name, 0.0f, 0.0f, 0.0f, World);
			}
			ImGui::TableNextColumn();
			ImGui::Text("%s", TCHAR_TO_UTF8(*Entry.Binding.Name));
			ImGui::TableNextColumn();
			const bool bRemapping = CurrentKeybindRemappingCamera == Entry.Binding.Name; // +0x150, case-insensitive
			const FString KeyLabel = bRemapping ? FString("...") : Entry.Binding.Key.ToString(); // 0x1411e89b0
			if (ImGui::SmallButton(TCHAR_TO_UTF8(*KeyLabel)))
			{
				CurrentKeybindRemappingCamera = bRemapping ? FString(TEXT("")) : Entry.Binding.Name; // OnKeyPressed picks the next key
			}
			if (Entry.Binding.Key.IsValid()) // 0x1413c2bb0
			{
				ImGui::SameLine();
				if (ImGui::Selectable("\xef\x80\x8d", false, 0, ImVec2(0.0f, 0.0f))) // 0x147fd596c: Font Awesome "xmark" (U+F00D)
				{
					if (bRemapping)
					{
						CurrentKeybindRemappingCamera = FString(TEXT(""));
					}
					Entry.Binding.Key = FKey();
					SaveCameraConfig(Entry.Component, FString(""), false); // 0x145481960
				}
			}
			ImGui::TableNextColumn();
			if (ImGui::SmallButton("Edit Config"))
			{
				const FString Path = FPaths::Combine(FPaths::Combine(Entry.ConfigPath, FString("Configs")), Entry.Binding.Name + FString(".json"));
				const FString Url = FString("file://") + FPaths::ConvertRelativePathToFull(Path);
				UE_LOG(LogTemp, Warning, TEXT("Opening %s"), *Url); // :99, record 0x14856cc08
				FPlatformProcess::LaunchURL(*Url, nullptr, nullptr); // 0x14115c360
			}
			ImGui::SameLine();
			if (ImGui::SmallButton("Edit Script"))
			{
				const FString Path = FPaths::Combine(FPaths::Combine(Entry.ConfigPath, FString("Behaviors")), Entry.ScriptName);
				const FString Url = FString("file://") + FPaths::ConvertRelativePathToFull(Path);
				UE_LOG(LogTemp, Warning, TEXT("Opening %s"), *Url); // :106, record 0x14856cc88
				FPlatformProcess::LaunchURL(*Url, nullptr, nullptr);
			}
			ImGui::PopID();
		}
		ImGui::EndTable();
	}
}

// 0x14547c5d0: "Spectator/Current Camera (F3)": the active cameras' env.onGui under a "CameraGUI" ID scope.
void UCameraLoader::DrawCurrentCameraWindow()
{
	for (const FCameraLoaderEntry& Entry : LoadedCameras)
	{
		const USpectatorCamera* Camera = Cast<USpectatorCamera>(Entry.Component);
		if (Camera == nullptr || !Camera->isCameraActive) // +0x1A8 (shipping reads it unchecked)
		{
			continue;
		}
		ImGui::SeparatorText(TCHAR_TO_UTF8(*Entry.Binding.Name)); // 0x1445281c0
		ImGui::PushID("CameraGUI");
		// shipping: env.onGui, when a function, through the script runner's error-reporting call 0x144613a00 (named after ScriptName)
		CallCameraScriptFunction(Entry, "onGui", TEXT("onGui"), nullptr);
		ImGui::PopID();
	}
}

// 0x14547e500 (thunk 0x14547ea10; `this` is the empty proxy at UCameraLoader +0x329): the local vrCamera's spectator post-process values.
void UCameraLoader::DrawPostProcessingWindow()
{
	AVRPlayerController* VRController = Cast<AVRPlayerController>(GetWorld()->GetFirstPlayerController()); // 0x14403b600
	UCameraComponent* Camera = VRController ? VRController->vrCamera.Get() : nullptr; // 0x145510d70 (+0x890)
	if (Camera == nullptr)
	{
		ImGui::TextUnformatted("Error getting PlayerController");
		return;
	}
	FPostProcessSettings Settings = Camera->PostProcessSettings; // copy (0x1408bff90)
	if (ImGui::SliderFloat("Bloom Intensity", &Settings.BloomIntensity, 0.0f, 10.0f, "%.3f", 0))
	{
		Camera->PostProcessSettings.BloomIntensity = Settings.BloomIntensity;
	}
	if (ImGui::IsItemHovered())
	{
		ImGui::SetTooltip("Multiplier for all bloom contributions");
	}
	if (ImGui::SliderFloat("Bloom Threshold", &Settings.BloomThreshold, -1.0f, 100.0f, "%.3f", 0))
	{
		Camera->PostProcessSettings.BloomThreshold = Settings.BloomThreshold;
	}
	if (ImGui::IsItemHovered())
	{
		ImGui::SetTooltip("Minimum brightness the bloom starts having effect");
	}
	if (ImGui::SliderFloat("Depth of Field Fstop", &Settings.DepthOfFieldFstop, 0.0f, 22.0f, "f/%.1f", 0))
	{
		Camera->PostProcessSettings.DepthOfFieldFstop = Settings.DepthOfFieldFstop;
	}
	if (ImGui::IsItemHovered())
	{
		ImGui::SetTooltip("Defines the opening of the camera lens, Aperture is 1/ fstop, typical lens go down to f/ 1.2 (large opening), larger numbers reduce the DOF effect");
	}
	if (ImGui::DragFloat("Depth of Field Focal Distance", &Settings.DepthOfFieldFocalDistance, 1.0f, 0.0f, 10000000.0f, "%.1f cm", 0))
	{
		Camera->PostProcessSettings.DepthOfFieldFocalDistance = Settings.DepthOfFieldFocalDistance;
	}
	if (ImGui::IsItemHovered())
	{
		ImGui::SetTooltip("Distance in which the Depth of Field effect should be sharp, in unreal units (cm)");
	}
	if (ImGui::SliderFloat("Depth of Field Sensor Width", &Settings.DepthOfFieldSensorWidth, 0.0f, 200.0f, "%f mm", 0))
	{
		Camera->PostProcessSettings.DepthOfFieldSensorWidth = Settings.DepthOfFieldSensorWidth;
	}
	if (ImGui::IsItemHovered())
	{
		ImGui::SetTooltip("Width of the camera sensor to assume, in mm.");
	}
	if (ImGui::SliderFloat("Chromatic Aberration Intensity", &Settings.SceneFringeIntensity, 0.0f, 2.0f, "%.3f", 0))
	{
		Camera->PostProcessSettings.SceneFringeIntensity = Settings.SceneFringeIntensity;
	}
	if (ImGui::IsItemHovered())
	{
		ImGui::SetTooltip("In percent, Scene chromatic aberration / color fringe (camera imperfection) to simulate an artifact that happens in real-world lens, mostly visible in the image corners.");
	}
	if (ImGui::SliderFloat("Motion Blur Amount", &Settings.MotionBlurAmount, 0.0f, 1.0f, "%.3f", 0))
	{
		Camera->PostProcessSettings.MotionBlurAmount = Settings.MotionBlurAmount;
	}
	if (ImGui::IsItemHovered())
	{
		ImGui::SetTooltip("Strength of motion blur, 0:off");
	}
	if (ImGui::SliderFloat("Vignette Intensity", &Settings.VignetteIntensity, 0.0f, 1.0f, "%.3f", 0))
	{
		Camera->PostProcessSettings.VignetteIntensity = Settings.VignetteIntensity;
	}
	if (ImGui::SliderFloat("Exposure Bias", &Settings.AutoExposureBias, -6.0f, 6.0f, "%.3f", 0))
	{
		Camera->PostProcessSettings.AutoExposureBias = Settings.AutoExposureBias;
	}
	if (ImGui::IsItemHovered())
	{
		ImGui::SetTooltip("Logarithmic adjustment for the exposure. 0: no adjustment, -1:2x darker, -2:4x darker, 1:2x brighter, 2:4x brighter, ...");
	}
	if (ImGui::Button("\xef\x83\xa2 Reset")) // U+F0E2 (Font Awesome "rotate-left")
	{
		if (USpectatorManager* SpectatorManager = GetWorld()->GetSubsystem<USpectatorManager>()) // 0x145450cc0
		{
			SpectatorManager->RestoreSpectatorPostProcessSettings(); // 0x1454c0dc0
		}
	}
}

// 0x14547ea20: "Spectator/Settings".
void UCameraLoader::DrawSettingsWindow()
{
	if (GameUserSettings == nullptr) // +0x330
	{
		ImGui::TextUnformatted("ERROR: GameUserSettings not found");
		return;
	}
	bool bFullscreen = GameUserSettings->GetFullscreenMode() == EWindowMode::Fullscreen; // 0x14391e0c0
	ImGui::Checkbox("Fullscreen", &bFullscreen);
	if (bFullscreen != (GameUserSettings->GetFullscreenMode() == EWindowMode::Fullscreen))
	{
		GameUserSettings->SetFullscreenMode(bFullscreen ? EWindowMode::Fullscreen : EWindowMode::Windowed);
	}
	bool bEnableLods = GameUserSettings->EnableLods; // +0x160
	ImGui::Checkbox("Enable LODs", &bEnableLods);
	if (bEnableLods != GameUserSettings->EnableLods)
	{
		GameUserSettings->EnableLods = bEnableLods;
		SetSpectatorCodeLODs(GetWorld(), GameUserSettings->EnableLods); // 0x1454c6750
	}
	bool bEnableVoip = GameUserSettings->EnableVoip; // +0x161
	ImGui::Checkbox("Enable VOIP", &bEnableVoip);
	if (bEnableVoip != GameUserSettings->EnableVoip)
	{
		GameUserSettings->EnableVoip = bEnableVoip;
		// TODO(vivox 0x1454339d0): GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>() -> VivoxCore IClient SetMuted(!EnableVoip).
	}
}
