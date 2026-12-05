#include "UAkCheckBox.h"

// native thunk 0x145240800
FGuid UAkCheckBox::GetAkItemId() const
{
	// TODO: reconstruct from IDA
	return FGuid();
}

// native thunk 0x145240840
FString UAkCheckBox::GetAkProperty() const
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x1452408d0
ECheckBoxState UAkCheckBox::GetCheckedState() const
{
	// TODO: reconstruct from IDA
	return ECheckBoxState();
}

// native thunk 0x1452409f0
bool UAkCheckBox::IsChecked() const
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145240a20
bool UAkCheckBox::IsPressed() const
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x1452418b0
void UAkCheckBox::SetAkBoolProperty(const FString& ItemProperty)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241950
void UAkCheckBox::SetAkItemId(const FGuid& ItemId)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241a70
void UAkCheckBox::SetCheckedState(ECheckBoxState InCheckedState)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241e00
void UAkCheckBox::SetIsChecked(bool InIsChecked)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkCheckBox::Serialize(FArchive& Ar)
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
