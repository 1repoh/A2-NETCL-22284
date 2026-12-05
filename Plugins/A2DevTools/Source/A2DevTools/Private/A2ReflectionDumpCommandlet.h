#pragma once

#include "Commandlets/Commandlet.h"
#include "A2ReflectionDumpCommandlet.generated.h"

// Dumps the reflection of the running editor build so it can be diffed against the shipping binary.
// usage: UnrealEditor-Cmd.exe A2.uproject -run=A2ReflectionDump -out=C:/path/stock.json
UCLASS()
class UA2ReflectionDumpCommandlet : public UCommandlet
{
	GENERATED_BODY()
public:
	virtual int32 Main(const FString& Params) override;
};
