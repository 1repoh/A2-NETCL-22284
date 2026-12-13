// @reconstructed
// NOTE: BeginPlay (slot 118, 0x1453deb90), EndPlay (slot 119, 0x1453e8640) and the image load helper 0x1453f1230.
// NOTE: The texture continuation (shipping: UNetVarImageLoaderCache 0x1453ef720 future + Then 0x1453d3a70, continuation holder vtable
// NOTE:   0x14855e318) is written with the cache's callback API; that it sets every ParameterNames entry as a texture parameter is INFERRED.
#include "ULiveNetvarImageLoader.h"
#include "UNetVarImageLoaderCache.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetworkedVariable.h"
#include "U_Interface_NetVarSystem.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Texture.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

// slot 118, 0x1453deb90: the base BeginPlay; then per mapping: every owner static mesh slot using Mapping.Material gets one shared dynamic
// material (created on the first match), and the string net var config.stationConfig.<NetVarName> (objects / leaf created when missing)
// is loaded now and on every change.
void ULiveNetvarImageLoader::BeginPlay()
{
	Super::BeginPlay();
	TArray<UStaticMeshComponent*> Meshes;
	GetOwner()->GetComponents<UStaticMeshComponent>(Meshes); // 0x142d91e00 / 0x142d92010
	for (const FImageLoaderMapping& Entry : Mappings) // +0xA8, stride 0x28
	{
		const FImageLoaderMapping Mapping = Entry;
		UMaterialInstanceDynamic* DynamicMaterial = nullptr;
		for (UStaticMeshComponent* Mesh : Meshes)
		{
			const int32 NumMaterials = Mesh->GetNumMaterials(); // vtable +0x7C0
			for (int32 Index = 0; Index < NumMaterials; ++Index)
			{
				if (Mesh->GetMaterial(Index) == Mapping.Material.Get()) // 0x143823820
				{
					if (DynamicMaterial != nullptr)
					{
						Mesh->SetMaterial(Index, DynamicMaterial); // vtable +0x668
					}
					else
					{
						DynamicMaterial = Mesh->CreateDynamicMaterialInstance(Index, nullptr, NAME_None); // vtable +0x688
					}
				}
			}
		}
		const FName Key(*Mapping.NetVarName);
		UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem; // world +0x1D8 game instance, +0x58
		static const FName NAME_Config(TEXT("config"));
		static const FName NAME_StationConfig(TEXT("stationConfig"));
		const FNetVarRef StationConfig = FNetVarRef::FindOrAddObject(NetVarSystem->GetRootRef(), NAME_Config, NAME_StationConfig);
		const FNetVarRef Leaf = FNetVarRef::FindOrAddLeaf<FNetworkedString>(StationConfig, Key); // 0x144640870
		const FNetworkedVariable* Node = (Leaf.Id.Local.PoolSelect == 0 ? Leaf.Id.StoreData->Records0 : Leaf.Id.StoreData->Records1).GetData()[Leaf.Id.Local.Index]->Node;
		LoadImage(DynamicMaterial, static_cast<const FNetworkedString*>(Node)->Value, Mapping);
		// 0x1453cfb50 (ref) + 0x1453d11e0 (value subscription, listener = this)
		TWeakObjectPtr<ULiveNetvarImageLoader> WeakThis(this);
		NetVarSystem->SubscriptionManager->SubscribeValue<FNetworkedString, FString>(Leaf, this, GNetVarTypeId_String,
			[WeakThis, DynamicMaterial, Mapping](const FString& URL)
			{
				if (ULiveNetvarImageLoader* Self = WeakThis.Get())
				{
					Self->LoadImage(DynamicMaterial, URL, Mapping);
				}
			});
	}
}

// slot 119, 0x1453e8640: the base EndPlay (0x143715a90), then every NetVars subscription of this component is dropped (0x14467be90).
void ULiveNetvarImageLoader::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (GetWorld() != nullptr)
	{
		if (UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem)
		{
			NetVarSystem->SubscriptionRegistry->UnregisterAll(this);
		}
	}
}

// 0x1453f1230
void ULiveNetvarImageLoader::LoadImage(UMaterialInstanceDynamic* Material, const FString& URL, const FImageLoaderMapping& Mapping)
{
	if (URL.Len() < 1 || Material == nullptr) // shipping: the string's TArray Num (with terminator) must exceed 1
	{
		return;
	}
	UNetVarImageLoaderCache* Cache = GetWorld()->GetSubsystem<UNetVarImageLoaderCache>(); // world +0x838
	if (Cache == nullptr)
	{
		return;
	}
	TWeakObjectPtr<UMaterialInstanceDynamic> WeakMaterial(Material);
	const TArray<FString> ParameterNames = Mapping.ParameterNames;
	Cache->RequestTexture(URL, [WeakMaterial, ParameterNames](UTexture* Texture)
	{
		UMaterialInstanceDynamic* Target = WeakMaterial.Get();
		if (Target == nullptr || Texture == nullptr)
		{
			return;
		}
		for (const FString& Parameter : ParameterNames)
		{
			Target->SetTextureParameterValue(FName(*Parameter), Texture);
		}
	});
}
