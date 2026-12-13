// @reconstructed
// NOTE: Done (mc helper #25). Every own function is real; nothing is left open.
// NOTE:   Default ctor 0x144641b10 (the ictor passes only the object to AActor::AActor() 0x1434ee930): bReplicates (+0x63 bit 3),
// NOTE:   PrimaryActorTick.bCanEverTick (+0x3A bit 1), bAlwaysRelevant (+0x60 bit 3); UniqueIdentifier = NAME_None (+0x298 qword 0). priority
// NOTE:   (+0x2A0) is NOT written by shipping's ctor (the generated `= 0` initializer is a UPROPERTY line, left as is per rule 2; same zeroed result).
// NOTE:   GetLifetimeReplicatedProps (slot 62, 0x144666550): Super, then ONLY DOREPLIFETIME(priority) (GetReplicatedProperty 0x142f0dd90 +
// NOTE:   RegisterReplicatedLifetimeProperty 0x144013a00 with default params). UniqueIdentifier is Replicated in reflection but shipping never
// NOTE:   registers it (no DISABLE_REPLICATED_PROPERTY call either); kept that way.
// NOTE:   BeginPlay (slot 114, 0x144656560): Super::BeginPlay (0x1434f65a0), then a tail call to AActor::GetWorld 0x143509ab0 whose result is
// NOTE:   discarded (the remnant of an expression whose other parts were optimized out; reconstructed as a bare GetWorld() call).
// NOTE:   Slot 84 ValidateGeneratedRepEnums 0x14467c840 is UHT-generated (FName statics "UniqueIdentifier"/"priority"); slot 0 dtor 0x144650480
// NOTE:   is compiler-generated. Bytes +0x2A4..+0x2B0 are untouched by every own function (Unknown2A4 pad).
#include "ANetVarsWorldInstance.h"
#include "Net/UnrealNetwork.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ANetVarsWorldInstance, UniqueIdentifier) == 0x298, "ANetVarsWorldInstance::UniqueIdentifier +0x298");
static_assert(STRUCT_OFFSET(ANetVarsWorldInstance, priority) == 0x2A0, "ANetVarsWorldInstance::priority +0x2A0");
static_assert(sizeof(ANetVarsWorldInstance) == 0x2B0, "ANetVarsWorldInstance shipping size 0x2B0");
#endif

// 0x144641b10 (ictor; the ctor is inlined into it)
ANetVarsWorldInstance::ANetVarsWorldInstance()
{
	bReplicates = true;                   // or byte [+0x63], 8
	PrimaryActorTick.bCanEverTick = true; // or byte [+0x3A], 2
	bAlwaysRelevant = true;               // or byte [+0x60], 8
}

// slot 62, 0x144666550
void ANetVarsWorldInstance::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps); // 0x143507d10
	DOREPLIFETIME(ANetVarsWorldInstance, priority);
}

// slot 114, 0x144656560
void ANetVarsWorldInstance::BeginPlay()
{
	Super::BeginPlay(); // 0x1434f65a0
	GetWorld();         // tail jmp 0x143509ab0, result unused in shipping
}
