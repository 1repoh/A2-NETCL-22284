// @reconstructed
// NOTE: the built-in project path (0x1446e8190, file form) and its LevelDefinitions root (0x140ea2fa0). The cloud / versioned forms
// NOTE:   ("<kind>;<id>[;<version>]", parsed by 0x1446d5690) are served by the Mothership backend, which is not part of this build.
// NOTE: vtable sweep: Initialize (slot 88, 0x1446e0ed0: both project mapping files -> BakedProjectMapping / RuntimeProjectMapping and
// NOTE:   ProjectDataBySource), Deinitialize (slot 89, 0x1446d1280: SaveRuntimeProjectMapping 0x1446f68d0, async flag clearing 0x1446ff480).
#include "USandboxProjectManager.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "USandboxProjectDataBundle.h"
#include "USandboxProjectData.h"
#include "JsonObjectConverter.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformFileManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogSandboxProjects, Log, All);

// 0x140ea2fa0
FString USandboxProjectManager::GetLevelDefinitionsDir()
{
	return FPaths::Combine(FPaths::ProjectContentDir(), FString(), TEXT("LevelDefinitions"));
}

// 0x1446e8190
bool USandboxProjectManager::LoadLevelDefinition(const FString& Path, TSharedPtr<FJsonObject>& OutLevel, FString& OutProjectFolder) const
{
	const FString Root = GetLevelDefinitionsDir();
	FString Relative = Path;

	// "<version>;<source>;<kind>;<project id>;;<cloud version>" (parsed by 0x1446d5690): the project's local location comes from
	// ProjectMapping.json "locationsToProject"; projects that only exist in the cloud need the Mothership backend.
	if (Relative.Contains(TEXT(";")))
	{
		TArray<FString> Fields;
		Relative.ParseIntoArray(Fields, TEXT(";"), false);
		const FString ProjectId = Fields.IsValidIndex(3) ? Fields[3] : FString();
		FString MappingText;
		TSharedPtr<FJsonObject> Mapping;
		FString Location;
		if (FFileHelper::LoadFileToString(MappingText, *FPaths::Combine(Root, TEXT("ProjectMapping.json")))
			&& FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(MappingText), Mapping) && Mapping.IsValid())
		{
			const TSharedPtr<FJsonObject>* Locations = nullptr;
			if (Mapping->TryGetObjectField(TEXT("locationsToProject"), Locations))
			{
				for (const TPair<FString, TSharedPtr<FJsonValue>>& Pair : (*Locations)->Values)
				{
					if (Pair.Value->AsString().Equals(ProjectId, ESearchCase::IgnoreCase))
					{
						Location = Pair.Key;
						break;
					}
				}
			}
		}
		if (Location.IsEmpty())
		{
			UE_LOG(LogSandboxProjects, Warning, TEXT("Sandbox project %s is a cloud project (Mothership) with no local copy"), *ProjectId);
			return false;
		}
		Relative = Location;
	}

	for (const TCHAR* Suffix : { TEXT(".json"), TEXT(".a2project"), TEXT(".a2level") })
	{
		Relative.RemoveFromEnd(Suffix, ESearchCase::IgnoreCase);
	}
	Relative.RemoveFromStart(TEXT("/"));

	// a project folder (<name>, or the editor's "<name>_a2level"), else a single <name>.json level
	FString LevelFile;
	for (const FString& Folder : { FPaths::Combine(Root, Relative), FPaths::Combine(Root, Relative + TEXT("_a2level")) })
	{
		if (FPaths::FileExists(FPaths::Combine(Folder, TEXT("level.json"))))
		{
			LevelFile = FPaths::Combine(Folder, TEXT("level.json"));
			OutProjectFolder = Folder;
			break;
		}
	}
	if (LevelFile.IsEmpty())
	{
		LevelFile = FPaths::Combine(Root, Relative + TEXT(".json"));
		OutProjectFolder = FPaths::GetPath(LevelFile);
	}

	FString Text;
	if (!FFileHelper::LoadFileToString(Text, *LevelFile))
	{
		UE_LOG(LogSandboxProjects, Warning, TEXT("Sandbox project \"%s\" not found (%s)"), *Path, *LevelFile);
		return false;
	}
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Text);
	if (!FJsonSerializer::Deserialize(Reader, OutLevel) || !OutLevel.IsValid())
	{
		UE_LOG(LogSandboxProjects, Error, TEXT("Sandbox project \"%s\": %s is not valid JSON"), *Path, *LevelFile);
		return false;
	}
	return true;
}

// 0x149C09E20 (static init 0x140ea30f0)
const FString& USandboxProjectManager::GetProjectMappingLocation()
{
	static const FString Location = FPaths::Combine(FPaths::ProjectContentDir(), FString("LevelDefinitions"), FString("ProjectMapping.json"));
	return Location;
}

// 0x149C09E40 (static init 0x140ea3380); FPlatformProcess::UserDir is the Documents known folder (0x1411641e0)
const FString& USandboxProjectManager::GetRuntimeProjectMappingLocation()
{
	static const FString Location = FPaths::Combine(FString(FPlatformProcess::UserDir()), FString("Another-Axiom"), FString("A2"), FString("SandboxProjects"), FString("ProjectMapping.json"));
	return Location;
}

// Adds one ProjectDataBySource entry per cached settings entry whose project is registered (inlined twice in Initialize).
static void SandboxRegisterMappedProjects(USandboxProjectManager* Manager, const FProjectMapping& Mapping, EProjectSource DataSource)
{
	for (const TPair<FGuid, FProjectDataInstance>& Cached : Mapping.Cached_ProjectSettings) // mapping +0xF0, pair stride 0x70
	{
		const EProjectType* Type = Mapping.RegisteredProjects.Find(Cached.Key); // mapping +0x00
		if (Type == nullptr)
		{
			continue;
		}
		FProjectSource Source;
		Source.ProjectLinkVersion = 1; // 0x1495801b8
		Source.ProjectID = Cached.Key;
		Source.DataSource = DataSource;
		Source.Type = *Type;
		Source.SaveTime = Cached.Value.SaveTime;
		Manager->ProjectDataBySource.Add(Source, Cached.Value); // +0x418, 0x1446af480
	}
}

// slot 88, 0x1446e0ed0
void USandboxProjectManager::Initialize(FSubsystemCollectionBase& Collection)
{
	WeakThis = this; // +0x50 (0x14138bc80)
	LoadContext = MakeShared<FSandboxProjectLoadContext>(); // +0x468 (0x1446b3fc0)
	LoadContext->Manager = WeakThis;

	IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile(); // 0x141015720, FileExists = vslot +0x78
	const FString& BakedLocation = GetProjectMappingLocation();
	if (!PlatformFile.FileExists(*BakedLocation))
	{
		UE_LOG(LogTemp, Fatal, TEXT("Project Mapping failed file not located, SandboxFileSystem::ProjectMappingLocation = \"%s\""), *BakedLocation); // 0x14804e058
		return;
	}
	FString Contents(TEXT(""));
	if (!FFileHelper::LoadFileToString(Contents, *BakedLocation)) // 0x1410e81f0
	{
		UE_LOG(LogTemp, Fatal, TEXT("Project Mapping file failed to load, SandboxFileSystem::ProjectMappingLocation = \"%s\""), *BakedLocation); // 0x14804e198
		return;
	}
	{
		FProjectMapping Mapping; // ctor 0x143681e40, dtor 0x1446aa730
		if (!FJsonObjectConverter::JsonObjectStringToUStruct(Contents, &Mapping, 0, 0)) // 0x1446b3910
		{
			UE_LOG(LogTemp, Fatal, TEXT("Project Mapping failed to parse, SandboxFileSystem::ProjectMappingLocation = \"%s\""), *BakedLocation); // 0x14804e270
		}
		BakedProjectMapping = Mapping; // +0x58 (0x1446c38f0)
		SandboxRegisterMappedProjects(this, BakedProjectMapping, EProjectSource::BakedFile);
	}

	const FString& RuntimeLocation = GetRuntimeProjectMappingLocation();
	if (!PlatformFile.FileExists(*RuntimeLocation))
	{
		UE_LOG(LogTemp, Warning, TEXT("Project Mapping failed file not located, SandboxFileSystem::RuntimeProjectMappingLocation = \"%s\""), *RuntimeLocation); // 0x14804e338
		return;
	}
	FString RuntimeContents(TEXT(""));
	if (!FFileHelper::LoadFileToString(RuntimeContents, *RuntimeLocation))
	{
		UE_LOG(LogTemp, Warning, TEXT("Project Mapping file failed to load, SandboxFileSystem::RuntimeProjectMappingLocation = \"%s\""), *RuntimeLocation); // 0x14804e428
		return;
	}
	FProjectMapping RuntimeMapping;
	if (!FJsonObjectConverter::JsonObjectStringToUStruct(RuntimeContents, &RuntimeMapping, 0, 0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Project Mapping failed to parse, SandboxFileSystem::RuntimeProjectMappingLocation = \"%s\""), *RuntimeLocation); // 0x14804e510
	}
	RuntimeProjectMapping = RuntimeMapping; // +0x1E8
	SandboxRegisterMappedProjects(this, RuntimeProjectMapping, EProjectSource::LiveFile);
}

// 0x1446f68d0. Shipping gates the write on the BAKED mapping file existing, then writes the runtime mapping to the runtime location.
void USandboxProjectManager::SaveRuntimeProjectMapping()
{
	GetWorld(); // 0x143f835a0, result unused in shipping
	const FString& BakedLocation = GetProjectMappingLocation();
	if (!FPlatformFileManager::Get().GetPlatformFile().FileExists(*BakedLocation))
	{
		UE_LOG(LogTemp, Error, TEXT("Save: Project Mapping failed file not located, SandboxFileSystem::ProjectMappingLocation = \"%s\""), *BakedLocation); // 0x14804e5e8
		return;
	}
	FString Json;
	const FString Path = GetRuntimeProjectMappingLocation();
	if (!FJsonObjectConverter::UStructToJsonObjectString(FProjectMapping::StaticStruct(), &RuntimeProjectMapping, Json, 0, 0, 0, nullptr, true)) // 0x141fac1b0
	{
		UE_LOG(LogTemp, Fatal, TEXT("Project Mapping failed to parse, SandboxFileSystem::ProjectMappingLocation = \"%s\""), *BakedLocation); // 0x14804e6d0
	}
	FFileHelper::SaveStringToFile(Json, *Path, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0); // 0x1410f1a60
}

// 0x1446ff480. The flag mask is ~(global 0x1494c76ac) & (Async | AsyncLoading) in shipping; ClearInternalFlags is the same atomic clear.
void USandboxProjectManager::ClearBundleAsyncFlags(USandboxProjectDataBundle* Bundle)
{
	if (Bundle->ProjectData != nullptr) // +0x30
	{
		Bundle->ProjectData->ClearInternalFlags(EInternalObjectFlags::Async | EInternalObjectFlags::AsyncLoading);
	}
	Bundle->ClearInternalFlags(EInternalObjectFlags::Async | EInternalObjectFlags::AsyncLoading);
	for (USandboxProjectDataBundle* SubProject : Bundle->SubProjects) // +0x40
	{
		ClearBundleAsyncFlags(SubProject);
	}
}

// slot 89, 0x1446d1280
void USandboxProjectManager::Deinitialize()
{
	SaveRuntimeProjectMapping(); // 0x1446f68d0
	for (UObject* Object : AsyncCreatedObjects) // +0x4D0
	{
		if (USandboxProjectDataBundle* Bundle = Cast<USandboxProjectDataBundle>(Object))
		{
			ClearBundleAsyncFlags(Bundle);
		}
		else
		{
			Object->ClearInternalFlags(EInternalObjectFlags::Async | EInternalObjectFlags::AsyncLoading);
		}
	}
}
