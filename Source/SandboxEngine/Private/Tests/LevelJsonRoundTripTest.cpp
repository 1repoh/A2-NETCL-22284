// Dev-only (not in shipping): level.json -> net var nodes (decoders) -> JSON (encoders, NetVarWriteJsonFile 0x144677a40) round trip over
// every Content/LevelDefinitions/*/level.json. Number nodes are floats, so numbers compare with a float tolerance.
// Run: -ExecCmds="Automation RunTests SandboxEngine.LevelJsonRoundTrip;Quit"
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "NetVarJsonEncoder.h"

#if WITH_DEV_AUTOMATION_TESTS

namespace
{
	bool SameJson(const TSharedPtr<FJsonValue>& A, const TSharedPtr<FJsonValue>& B, const FString& Path, FString& OutDiff)
	{
		if (!A.IsValid() || !B.IsValid())
		{
			if (A.IsValid() != B.IsValid()) { OutDiff = Path + TEXT(": missing"); return false; }
			return true;
		}
		if (A->Type == EJson::Number && B->Type == EJson::Number)
		{
			const double X = A->AsNumber(), Y = B->AsNumber();
			if (FMath::Abs(X - Y) > 1e-4 * FMath::Max(1.0, FMath::Abs(X))) { OutDiff = FString::Printf(TEXT("%s: %f vs %f"), *Path, X, Y); return false; }
			return true;
		}
		if (A->Type != B->Type) { OutDiff = FString::Printf(TEXT("%s: json type %d vs %d"), *Path, (int32)A->Type, (int32)B->Type); return false; }
		switch (A->Type)
		{
		case EJson::String: if (A->AsString() != B->AsString()) { OutDiff = Path + TEXT(": '") + A->AsString() + TEXT("' vs '") + B->AsString() + TEXT("'"); return false; } return true;
		case EJson::Boolean: if (A->AsBool() != B->AsBool()) { OutDiff = Path + TEXT(": bool"); return false; } return true;
		case EJson::Array:
		{
			const TArray<TSharedPtr<FJsonValue>>& EA = A->AsArray();
			const TArray<TSharedPtr<FJsonValue>>& EB = B->AsArray();
			if (EA.Num() != EB.Num()) { OutDiff = FString::Printf(TEXT("%s: array %d vs %d"), *Path, EA.Num(), EB.Num()); return false; }
			for (int32 I = 0; I < EA.Num(); ++I) { if (!SameJson(EA[I], EB[I], FString::Printf(TEXT("%s[%d]"), *Path, I), OutDiff)) return false; }
			return true;
		}
		case EJson::Object:
		{
			const TSharedPtr<FJsonObject> OA = A->AsObject(), OB = B->AsObject();
			for (const auto& Pair : OA->Values)
			{
				if (!SameJson(Pair.Value, OB->TryGetField(Pair.Key), Path + TEXT(".") + Pair.Key, OutDiff)) return false;
			}
			for (const auto& Pair : OB->Values)
			{
				if (!OA->HasField(Pair.Key)) { OutDiff = Path + TEXT(".") + Pair.Key + TEXT(": extra"); return false; }
			}
			return true;
		}
		default: return true;
		}
	}

	TSharedPtr<FJsonValue> ReadJson(const FString& File)
	{
		FString Text;
		TSharedPtr<FJsonValue> Value;
		if (FFileHelper::LoadFileToString(Text, *File))
		{
			FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Text), Value);
		}
		return Value;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSandboxLevelJsonRoundTripTest, "SandboxEngine.LevelJsonRoundTrip",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FSandboxLevelJsonRoundTripTest::RunTest(const FString& Parameters)
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::Combine(FPaths::ProjectContentDir(), TEXT("LevelDefinitions")), TEXT("level.json"), true, false);
	const FString OutDir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("LevelJsonRoundTrip"));
	int32 Passed = 0;
	for (const FString& File : Files)
	{
		bool bOk = false;
		FString Message;
		FNetVarNodePtr Root = NetVarLoadJsonRootObject(File, bOk, Message, FString());
		if (!bOk || !Root.IsValid())
		{
			AddError(FString::Printf(TEXT("%s: load failed: %s"), *File, *Message));
			continue;
		}
		const FString OutFile = FPaths::Combine(OutDir, FPaths::GetCleanFilename(FPaths::GetPath(File)) + TEXT(".json"));
		if (!NetVarWriteJsonFile(OutFile, Root.Get()))
		{
			AddError(File + TEXT(": write failed"));
			continue;
		}
		FString Diff;
		if (!SameJson(ReadJson(File), ReadJson(OutFile), TEXT("$"), Diff))
		{
			AddError(FString::Printf(TEXT("%s: %s"), *File, *Diff));
			continue;
		}
		++Passed;
	}
	AddInfo(FString::Printf(TEXT("level.json round trip: %d / %d identical"), Passed, Files.Num()));
	return true;
}

#endif
