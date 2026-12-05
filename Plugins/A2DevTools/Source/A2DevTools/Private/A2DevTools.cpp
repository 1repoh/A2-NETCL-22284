#include "Modules/ModuleManager.h"
#include "Commandlets/Commandlet.h"
#include "UObject/UObjectIterator.h"
#include "UObject/UnrealType.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonWriter.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "A2ReflectionDumpCommandlet.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, A2DevTools);

int32 UA2ReflectionDumpCommandlet::Main(const FString& Params)
{
	FString Out;
	if (!FParse::Value(*Params, TEXT("out="), Out)) { Out = FPaths::ProjectSavedDir() / TEXT("stock_reflection.json"); }
	TSharedRef<FJsonObject> Root = MakeShared<FJsonObject>();
	auto Props = [](const UStruct* S)
	{
		TArray<TSharedPtr<FJsonValue>> A;
		for (TFieldIterator<FProperty> It(S, EFieldIteratorFlags::ExcludeSuper); It; ++It)
		{
			TSharedRef<FJsonObject> P = MakeShared<FJsonObject>();
			P->SetStringField(TEXT("name"), It->GetName());
			P->SetStringField(TEXT("type"), It->GetClass()->GetName());
			P->SetNumberField(TEXT("offset"), It->GetOffset_ForInternal());
			P->SetNumberField(TEXT("size"), It->GetSize());
			P->SetNumberField(TEXT("array_dim"), It->ArrayDim);
			P->SetStringField(TEXT("flags"), FString::Printf(TEXT("%llu"), (uint64)It->PropertyFlags));
			P->SetBoolField(TEXT("editor_only"), It->IsEditorOnlyProperty());
			A.Add(MakeShared<FJsonValueObject>(P));
		}
		return A;
	};
	auto Rec = [&](const UStruct* S, const TCHAR* Kind)
	{
		TSharedRef<FJsonObject> O = MakeShared<FJsonObject>();
		O->SetStringField(TEXT("kind"), Kind);
		O->SetStringField(TEXT("super"), S->GetSuperStruct() ? S->GetSuperStruct()->GetName() : FString());
		O->SetNumberField(TEXT("size"), S->GetPropertiesSize());
		O->SetArrayField(TEXT("properties"), Props(S));
		if (const UClass* C = Cast<UClass>(S))
		{
			TArray<TSharedPtr<FJsonValue>> F;
			for (TFieldIterator<UFunction> It(C, EFieldIteratorFlags::ExcludeSuper); It; ++It)
			{
				F.Add(MakeShared<FJsonValueString>(It->GetName()));
			}
			O->SetArrayField(TEXT("functions"), F);
		}
		Root->SetObjectField(S->GetPathName(), O);
	};
	int32 N = 0;
	for (TObjectIterator<UClass> It; It; ++It)
	{
		if (It->HasAnyClassFlags(CLASS_Native) && It->GetOutermost()->GetName().StartsWith(TEXT("/Script/"))) { Rec(*It, TEXT("class")); ++N; }
	}
	for (TObjectIterator<UScriptStruct> It; It; ++It)
	{
		if ((It->StructFlags & STRUCT_Native) && It->GetOutermost()->GetName().StartsWith(TEXT("/Script/"))) { Rec(*It, TEXT("struct")); ++N; }
	}
	for (TObjectIterator<UEnum> It; It; ++It)
	{
		if (!It->GetOutermost()->GetName().StartsWith(TEXT("/Script/"))) { continue; }
		TSharedRef<FJsonObject> O = MakeShared<FJsonObject>();
		O->SetStringField(TEXT("kind"), TEXT("enum"));
		TArray<TSharedPtr<FJsonValue>> E;
		for (int32 i = 0; i < It->NumEnums(); ++i)
		{
			E.Add(MakeShared<FJsonValueString>(FString::Printf(TEXT("%s=%lld"), *It->GetNameStringByIndex(i), It->GetValueByIndex(i))));
		}
		O->SetArrayField(TEXT("entries"), E);
		Root->SetObjectField(It->GetPathName(), O);
		++N;
	}
	FString Txt;
	TSharedRef<TJsonWriter<>> W = TJsonWriterFactory<>::Create(&Txt);
	FJsonSerializer::Serialize(Root, W);
	FFileHelper::SaveStringToFile(Txt, *Out);
	UE_LOG(LogTemp, Display, TEXT("A2ReflectionDump: %d types -> %s"), N, *Out);
	return 0;
}
