// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "USandboxCloud.generated.h"


// shipping size 0xB0
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxCloud : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	USandboxCloud(); // ctor 0x1446a30b0
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1446e0a10 (no Super call)
	virtual void Deinitialize() override;                                   // slot 89, 0x1446d1270 = jmp 0x1446f6670 (no Super call)

	// Sandbox engine service (AWS) credentials. Shipping +0x78 / +0x88 / +0x98 (set flag +0xA8). Names from the ini keys.
	FString KeyID;
	FString SecretKey;
	TOptional<FString> SessionKey;
};
