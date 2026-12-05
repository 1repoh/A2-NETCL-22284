#include "UAkSlider.h"

// native thunk 0x145253d80
FGuid UAkSlider::GetAkSliderItemId() const
{
	// TODO: reconstruct from IDA
	return FGuid();
}

// native thunk 0x145253dc0
FString UAkSlider::GetAkSliderItemProperty() const
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x145254880
float UAkSlider::GetValue() const
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x145254a30
void UAkSlider::SetAkSliderItemId(const FGuid& ItemId)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145254ad0
void UAkSlider::SetAkSliderItemProperty(const FString& ItemProperty)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145255210
void UAkSlider::SetIndentHandle(bool InValue)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452552a0
void UAkSlider::SetLocked(bool InValue)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145255770
void UAkSlider::SetSliderBarColor(const FLinearColor& InValue)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145255800
void UAkSlider::SetSliderHandleColor(const FLinearColor& InValue)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145255890
void UAkSlider::SetStepSize(float InValue)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145255c00
void UAkSlider::SetValue(float InValue)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkSlider::Serialize(FArchive& Ar)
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
