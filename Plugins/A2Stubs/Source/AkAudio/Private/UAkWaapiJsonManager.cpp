#include "UAkWaapiJsonManager.h"

// native thunk 0x1452539d0
FString UAkWaapiJsonManager::Conv_FAKWaapiJsonObjectToString(const FAKWaapiJsonObject& INAKWaapiJsonObject)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x145253af0
FText UAkWaapiJsonManager::Conv_FAKWaapiJsonObjectToText(const FAKWaapiJsonObject& INAKWaapiJsonObject)
{
	// TODO: reconstruct from IDA
	return FText();
}

// native thunk 0x145253e20
TArray<FAKWaapiJsonObject> UAkWaapiJsonManager::GetArrayField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return TArray<FAKWaapiJsonObject>();
}

// native thunk 0x145254070
bool UAkWaapiJsonManager::GetBoolField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x1452541d0
int32 UAkWaapiJsonManager::GetIntegerField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145254330
float UAkWaapiJsonManager::GetNumberField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x145254490
FAKWaapiJsonObject UAkWaapiJsonManager::GetObjectField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}

// native thunk 0x145254640
FString UAkWaapiJsonManager::GetStringField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x145254b70
FAKWaapiJsonObject UAkWaapiJsonManager::SetArrayObjectFields(const FAkWaapiFieldNames& FieldName, const TArray<FAKWaapiJsonObject>& FieldObjectValues, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}

// native thunk 0x145254de0
FAKWaapiJsonObject UAkWaapiJsonManager::SetArrayStringFields(const FAkWaapiFieldNames& FieldName, const TArray<FString>& FieldStringValues, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}

// native thunk 0x145255010
FAKWaapiJsonObject UAkWaapiJsonManager::SetBoolField(const FAkWaapiFieldNames& FieldName, bool FieldValue, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}

// native thunk 0x145255330
FAKWaapiJsonObject UAkWaapiJsonManager::SetNumberField(const FAkWaapiFieldNames& FieldName, float FieldValue, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}

// native thunk 0x145255520
FAKWaapiJsonObject UAkWaapiJsonManager::SetObjectField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& FieldValue, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}

// native thunk 0x145255910
FAKWaapiJsonObject UAkWaapiJsonManager::SetStringField(const FAkWaapiFieldNames& FieldName, const FString& FieldValue, const FAKWaapiJsonObject& target)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}


#include "UObject/LinkerLoad.h"
void UAkWaapiJsonManager::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
