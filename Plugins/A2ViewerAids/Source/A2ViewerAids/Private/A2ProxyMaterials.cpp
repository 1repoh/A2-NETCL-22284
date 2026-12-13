// A2 proxy materials (editor only, hand-written).
//
// The cooked UMaterials have no expression graph, and their inline shader maps were built by the A2 engine
// fork (FShader frozen layout +16 bytes, plus fork-only VF/lightmap types). The stock editor rejects them
// (LogMemoryImage "Mismatch size") and renders the default material. Here we rebuild an *approximate*
// expression graph in memory on each cooked base material:
//  - one parameter expression for every parameter the cooked material exposes (same names and types, the
//    cooked defaults), so every cooked MaterialInstanceConstant keeps working with its real overrides;
//  - name-based wiring to BaseColor/Normal/Roughness/Metallic/Emissive/Opacity (ORM-style packed masks);
//  - blend mode, shading model, two-sidedness and domain are the cooked values, left untouched.
// Then the material and its instances are recompiled by the stock shader compiler. This is a visual
// approximation, not the original material logic.
//
// Console: a2.ProxyMaterials [all|<substring>]   (runs automatically when a map is opened; a2.ProxyMaterials.Auto 0 disables)
#include "CoreMinimal.h"
#include "HAL/IConsoleManager.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstance.h"
#include "Materials/MaterialInstanceConstant.h"
#include "Materials/MaterialExpressionScalarParameter.h"
#include "Materials/MaterialExpressionVectorParameter.h"
#include "Materials/MaterialExpressionTextureSampleParameter2D.h"
#include "Materials/MaterialExpressionTextureSampleParameterCube.h"
#include "Materials/MaterialExpressionTextureSampleParameter2DArray.h"
#include "Materials/MaterialExpressionStaticBoolParameter.h"
#include "Materials/MaterialExpressionMultiply.h"
#include "Materials/MaterialExpressionConstant.h"
#include "Materials/MaterialExpressionVertexColor.h"
#include "Materials/MaterialExpressionCameraVectorWS.h"
#include "Materials/MaterialExpressionStaticSwitchParameter.h"
#include "Materials/MaterialExpressionLinearInterpolate.h"
#include "Materials/MaterialExpressionConstant3Vector.h"
#include "Materials/MaterialExpressionTextureCoordinate.h"
#include "Materials/MaterialExpressionComponentMask.h"
#include "MaterialShared.h"
#include "Engine/Texture2D.h"
#include "Engine/TextureCube.h"
#include "Engine/Texture2DArray.h"
#include "UObject/UObjectIterator.h"
#include "UObject/Package.h"
#include "Editor.h"
#include "LevelEditorViewport.h"
#include "ShaderCompiler.h"
#include "EngineUtils.h"
#include "Misc/CommandLine.h"
#include "Containers/Ticker.h"
#include "EditorLevelUtils.h"
#include "Engine/LevelStreaming.h"
#include "Engine/LODActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/LightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/PostProcessComponent.h"
#include "Engine/PostProcessVolume.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "LevelInstance/LevelInstanceInterface.h"
#include "LevelInstance/LevelInstanceSubsystem.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "LevelInstance/LevelInstanceActor.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2Proxy, Log, All);

// 0 = off (original shipped shaders only), 1 = proxy every cooked material,
// 2 = FALLBACK (default): proxy only cooked materials whose shipped shader map did not load (missing or empty), keep originals elsewhere.
static TAutoConsoleVariable<int32> CVarA2ProxyAuto(TEXT("a2.ProxyMaterials.Auto"), 2, TEXT("On map open: 0 = originals only, 1 = proxy all cooked materials, 2 = proxy only materials whose shipped shader map failed to load (default)."));

namespace A2Proxy
{
static bool Has(const FString& N, std::initializer_list<const TCHAR*> Keys)
{
	for (const TCHAR* K : Keys) { if (N.Contains(K, ESearchCase::IgnoreCase)) { return true; } }
	return false;
}

static bool IsCookedForEditor(const UObject* O) { return O && O->GetPackage()->bIsCookedForEditor; }

struct FTexParam { FName Name; UMaterialExpressionTextureSampleParameter* Expr = nullptr; UTexture* Tex = nullptr; };
struct FScalarParam { FName Name; UMaterialExpressionScalarParameter* Expr = nullptr; };
struct FVectorParam { FName Name; UMaterialExpressionVectorParameter* Expr = nullptr; };

template <typename T> static T* AddExpr(UMaterial* M, int32 X, int32 Y)
{
	T* E = NewObject<T>(M, NAME_None, RF_Transactional);
	E->Material = M;
	E->MaterialExpressionEditorX = X;
	E->MaterialExpressionEditorY = Y;
	M->GetExpressionCollection().AddExpression(E);
	return E;
}

static UMaterialExpression* Mul(UMaterial* M, UMaterialExpression* A, int32 AOut, UMaterialExpression* B, int32 BOut, int32 Y)
{
	if (!A) { return B; }
	if (!B) { return A; }
	UMaterialExpressionMultiply* E = AddExpr<UMaterialExpressionMultiply>(M, -200, Y);
	E->A.Connect(AOut, A);
	E->B.Connect(BOut, B);
	return E;
}

// Pick a candidate by key priority: keys earlier in the list win. A key starting with '=' must match the whole
// (trimmed) name, otherwise it is a case-insensitive substring. Names containing a veto are skipped, and so are
// candidates already taken by another role.
template <typename P> static P* Pick(TArray<P>& Ps, std::initializer_list<const TCHAR*> Keys, std::initializer_list<const TCHAR*> Veto = {}, std::initializer_list<const P*> Taken = {})
{
	for (const TCHAR* K : Keys)
	{
		const bool bExact = K[0] == TEXT('=');
		for (P& Param : Ps)
		{
			const FString N = Param.Name.ToString().TrimStartAndEnd();
			bool bTaken = false;
			for (const P* T : Taken) { bTaken |= (T == &Param); }
			if (bTaken || Has(N, Veto)) { continue; }
			if (bExact ? N.Equals(K + 1, ESearchCase::IgnoreCase) : N.Contains(K, ESearchCase::IgnoreCase)) { return &Param; }
		}
	}
	return nullptr;
}

/** Build the proxy graph for one cooked base material. Returns true if a graph was built. */
static bool BuildProxyGraph(UMaterial* M, FString& OutSummary)
{
	UMaterialEditorOnlyData* ED = M->GetEditorOnlyData();
	if (!ED || M->GetExpressions().Num() > 0) { return false; }

	TArray<FTexParam> Texs; TArray<FScalarParam> Scalars; TArray<FVectorParam> Vectors;
	TMap<FName, FMaterialParameterMetadata> Switches;   // static switches; turned into StaticSwitch nodes where the proxy uses them
	TSet<FName> UsedSwitches;
	int32 Y = 0;
	{
		TMap<FMaterialParameterInfo, FMaterialParameterMetadata> P;
		M->GetAllParametersOfType(EMaterialParameterType::Texture, P);
		for (auto& KV : P)
		{
			if (KV.Key.Association != GlobalParameter) { continue; }
			UTexture* Tex = KV.Value.Value.Texture;
			UMaterialExpressionTextureSampleParameter* E = nullptr;
			if (Cast<UTextureCube>(Tex))
			{
				// Sky/reflection cubemaps: sample along the view direction (-CameraVector), not by mesh UVs.
				E = AddExpr<UMaterialExpressionTextureSampleParameterCube>(M, -600, Y);
				UMaterialExpressionCameraVectorWS* CV = AddExpr<UMaterialExpressionCameraVectorWS>(M, -1000, Y);
				UMaterialExpressionMultiply* Neg = AddExpr<UMaterialExpressionMultiply>(M, -800, Y);
				Neg->A.Connect(0, CV);
				Neg->ConstB = -1.f;
				E->Coordinates.Connect(0, Neg);
			}
			else if (Cast<UTexture2DArray>(Tex)) { E = AddExpr<UMaterialExpressionTextureSampleParameter2DArray>(M, -600, Y); }
			else { E = AddExpr<UMaterialExpressionTextureSampleParameter2D>(M, -600, Y); }
			E->ParameterName = KV.Key.Name;
			E->Group = KV.Value.Group;
			E->Texture = Tex;
			if (Tex) { E->SamplerType = UMaterialExpressionTextureBase::GetSamplerTypeForTexture(Tex); }
			E->UpdateParameterGuid(true, true);
			Texs.Add({ KV.Key.Name, E, Tex });
			Y += 250;
		}
		P.Reset();
		M->GetAllParametersOfType(EMaterialParameterType::Scalar, P);
		for (auto& KV : P)
		{
			if (KV.Key.Association != GlobalParameter) { continue; }
			UMaterialExpressionScalarParameter* E = AddExpr<UMaterialExpressionScalarParameter>(M, -900, Y);
			E->ParameterName = KV.Key.Name; E->Group = KV.Value.Group; E->DefaultValue = KV.Value.Value.AsScalar();
			E->UpdateParameterGuid(true, true);
			Scalars.Add({ KV.Key.Name, E });
			Y += 100;
		}
		P.Reset();
		M->GetAllParametersOfType(EMaterialParameterType::Vector, P);
		for (auto& KV : P)
		{
			if (KV.Key.Association != GlobalParameter) { continue; }
			UMaterialExpressionVectorParameter* E = AddExpr<UMaterialExpressionVectorParameter>(M, -900, Y);
			E->ParameterName = KV.Key.Name; E->Group = KV.Value.Group; E->DefaultValue = KV.Value.Value.AsLinearColor();
			E->UpdateParameterGuid(true, true);
			Vectors.Add({ KV.Key.Name, E });
			Y += 150;
		}
		P.Reset();
		M->GetAllParametersOfType(EMaterialParameterType::StaticSwitch, P);
		for (auto& KV : P)
		{
			if (KV.Key.Association == GlobalParameter) { Switches.Add(KV.Key.Name, KV.Value); }
		}
	}

	auto TexOut = [](FTexParam* T, int32 Out) -> TPair<UMaterialExpression*, int32> { return T ? TPair<UMaterialExpression*, int32>(T->Expr, Out) : TPair<UMaterialExpression*, int32>(nullptr, 0); };

	// Textures by role. TextureSample outputs: 0 RGB, 1 R, 2 G, 3 B, 4 A.
	FTexParam* TNormal = Pick(Texs, { TEXT("=Normal"), TEXT("normal"), TEXT("nrm"), TEXT("_n") }, { TEXT("strength"), TEXT("intensity"), TEXT("detail") });
	if (TNormal && TNormal->Expr->SamplerType != SAMPLERTYPE_Normal) { TNormal = nullptr; }   // only real normal maps
	FTexParam* TOpacity = Pick(Texs, { TEXT("=Opacity Mask"), TEXT("=OpacityMaskTexture"), TEXT("=OpacityTexture"), TEXT("opacity"), TEXT("alpha") }, {}, { TNormal });
	FTexParam* TMask = Pick(Texs, { TEXT("=ORM"), TEXT("orm"), TEXT("rma"), TEXT("arm") }, { TEXT("rgba"), TEXT("opacity") }, { TNormal, TOpacity });
	FTexParam* TRoughTex = TMask ? nullptr : Pick(Texs, { TEXT("=RoughnessTexture"), TEXT("roughness") }, { TEXT("detail") }, { TNormal, TOpacity });
	FTexParam* TMetalTex = TMask ? nullptr : Pick(Texs, { TEXT("=MetallicTexture"), TEXT("metallic") }, { TEXT("detail") }, { TNormal, TOpacity, TRoughTex });
	FTexParam* TBase = Pick(Texs, { TEXT("=BaseColor"), TEXT("=Albedo"), TEXT("=Base Color"), TEXT("=BaseColorTexture"), TEXT("=Diffuse"), TEXT("=Primary Texture"),
		TEXT("=Texture"), TEXT("=Param"), TEXT("basecolor"), TEXT("albedo"), TEXT("diffuse"), TEXT("flipbook"), TEXT("trail"), TEXT("glyph"), TEXT("slateui"), TEXT("color"), TEXT("texture") },
		{ TEXT("detail"), TEXT("normal"), TEXT("emis"), TEXT("ems"), TEXT("mask"), TEXT("noise"), TEXT("data"), TEXT("swatch"), TEXT("gradient"), TEXT("panner"), TEXT("flow"), TEXT("metal"), TEXT("rough"), TEXT("spec"), TEXT("opacity") },
		{ TNormal, TOpacity, TMask, TRoughTex, TMetalTex });
	FTexParam* TEmis = Pick(Texs, { TEXT("=Emissive"), TEXT("=EmissiveColorTexture"), TEXT("=EmissiveHDRTexture"), TEXT("=Ems Map"), TEXT("emissive"), TEXT("emis"), TEXT("glow") },
		{ TEXT("panner") }, { TNormal, TOpacity, TMask, TBase });
	// An "emissive mask" that is the same texture as the opacity/base texture would make the whole surface glow.
	if (TEmis && ((TOpacity && TEmis->Tex == TOpacity->Tex) || (TBase && TEmis->Tex == TBase->Tex))) { TEmis = nullptr; }

	FVectorParam* VBase = Pick(Vectors, { TEXT("=Color Tint"), TEXT("=Tint"), TEXT("=BaseColor Tint"), TEXT("=BaseColor"), TEXT("=Base Color"), TEXT("=BaseColorConst"), TEXT("=Albedo Color"),
		TEXT("=Color"), TEXT("=FlatColor"), TEXT("tint"), TEXT("basecolor"), TEXT("albedo") }, { TEXT("emis"), TEXT("glow"), TEXT("fresnel"), TEXT("rim"), TEXT("fog") });
	// Unlit/additive materials usually carry their color in a single vector ("Color", "OutlineColor", "EMS Color"...)
	const bool bUnlit = M->GetShadingModels().HasOnlyShadingModel(MSM_Unlit);
	if (!VBase && bUnlit) { VBase = Pick(Vectors, { TEXT("=Color"), TEXT("color") }, { TEXT("fresnel"), TEXT("fog"), TEXT("back") }); }
	FVectorParam* VEmis = Pick(Vectors, { TEXT("=Emissive Color"), TEXT("=EmissiveColor"), TEXT("=EmissiveColorConst"), TEXT("emissive color"), TEXT("emis"), TEXT("ems"), TEXT("glow") }, { TEXT("fresnel"), TEXT("dynamic") }, { VBase });
	FScalarParam* SRough = Pick(Scalars, { TEXT("=Roughness"), TEXT("rough") }, { TEXT("min"), TEXT("max"), TEXT("detail") });
	FScalarParam* SMetal = Pick(Scalars, { TEXT("=Metallic"), TEXT("metal") }, { TEXT("min"), TEXT("max") });
	FScalarParam* SEmis = Pick(Scalars, { TEXT("=Emissive Strength"), TEXT("=EmissiveIntensity"), TEXT("=Emissive Power"), TEXT("=EmissiveScale"), TEXT("emis"), TEXT("glow") }, { TEXT("mask"), TEXT("dynamic"), TEXT("fresnel"), TEXT("mip") });
	FScalarParam* SOpacity = Pick(Scalars, { TEXT("=Opacity"), TEXT("=OpacityStrength"), TEXT("opacity"), TEXT("alpha") }, { TEXT("mask") });

	const EBlendMode Blend = M->BlendMode;
	FString Wired;

	// Base color = texture * tint
	UMaterialExpression* Base = Mul(M, TBase ? TBase->Expr : nullptr, 0, VBase ? VBase->Expr : nullptr, 0, -100);
	if (Base) { Wired += TEXT(" BaseColor"); }

	// Emissive = emissive tex/color * intensity; unlit materials use their base color as emissive.
	// Lit materials only get emissive from an emissive texture (a bare emissive color would light the whole surface).
	UMaterialExpression* Emis = nullptr;
	if (bUnlit) { Emis = Mul(M, Mul(M, Base, 0, TEmis ? TEmis->Expr : nullptr, 0, 150), 0, VEmis ? VEmis->Expr : nullptr, 0, 200); }   // unlit: color = base * emissive tex * emissive color
	else if (TEmis) { Emis = Mul(M, TEmis->Expr, 0, VEmis ? VEmis->Expr : nullptr, 0, 200); }
	if (Emis && SEmis) { Emis = Mul(M, Emis, 0, SEmis->Expr, 0, 300); }
	if (bUnlit) { Base = nullptr; }

	// ---- A2 environment masters (MM_Environment*, MM_SuperStructure): rebuild the main color/emissive switches. ----
	// Evidence: parameter + static switch names on the cooked masters, and the overrides of the ~117 loaded MICs
	// (most set BaseColor + Emissive Mask + Emissive Color/Strength with "Use Emissive"; 28 "Use Flat Color";
	// 18 "Use Color Tint"; 12 "Use ColorSwatch"; 4 "Enable Color Masking").
	auto FindT = [&](const TCHAR* N) { for (FTexParam& T : Texs) { if (T.Name.ToString().TrimStartAndEnd().Equals(N, ESearchCase::IgnoreCase)) return &T; } return (FTexParam*)nullptr; };
	auto FindV = [&](const TCHAR* N) { for (FVectorParam& V : Vectors) { if (V.Name.ToString().TrimStartAndEnd().Equals(N, ESearchCase::IgnoreCase)) return &V; } return (FVectorParam*)nullptr; };
	auto FindS = [&](const TCHAR* N) { for (FScalarParam& V : Scalars) { if (V.Name.ToString().TrimStartAndEnd().Equals(N, ESearchCase::IgnoreCase)) return &V; } return (FScalarParam*)nullptr; };
	int32 SY = 1000;
	// StaticSwitch(name): A when the switch is on, B when off. Falls back to B when the material has no such switch.
	auto Switch = [&](const TCHAR* N, UMaterialExpression* A, int32 AOut, UMaterialExpression* B, int32 BOut) -> UMaterialExpression*
	{
		FName Key; const FMaterialParameterMetadata* Meta = nullptr;
		// exact name, or the name with an FName number suffix (cooked switches like "UseBaseColor_2055")
		for (auto& KV : Switches)
		{
			const FString K = KV.Key.ToString().TrimStartAndEnd();
			if (K.Equals(N, ESearchCase::IgnoreCase) || KV.Key.GetPlainNameString().TrimStartAndEnd().Equals(N, ESearchCase::IgnoreCase)) { Key = KV.Key; Meta = &KV.Value; }
		}
		if (!Meta || !A) { return B; }
		UMaterialExpressionStaticSwitchParameter* E = AddExpr<UMaterialExpressionStaticSwitchParameter>(M, -300, SY); SY += 120;
		E->ParameterName = Key; E->Group = Meta->Group; E->DefaultValue = Meta->Value.AsStaticSwitch();
		E->A.Connect(AOut, A);
		if (B) { E->B.Connect(BOut, B); }
		E->UpdateParameterGuid(true, true);
		UsedSwitches.Add(Key);
		return E;
	};
	auto Const3 = [&](FLinearColor C) { UMaterialExpressionConstant3Vector* E = AddExpr<UMaterialExpressionConstant3Vector>(M, -500, SY); SY += 80; E->Constant = C; return E; };
	auto Lerp = [&](UMaterialExpression* A, UMaterialExpression* B, UMaterialExpression* Alpha, int32 AlphaOut)
	{
		UMaterialExpressionLinearInterpolate* E = AddExpr<UMaterialExpressionLinearInterpolate>(M, -400, SY); SY += 80;
		E->A.Connect(0, A); E->B.Connect(0, B); E->Alpha.Connect(AlphaOut, Alpha); return E;
	};
	FTexParam* EnvBase = FindT(TEXT("BaseColor"));
	const bool bEnvMaster = !bUnlit && EnvBase && Switches.Num() > 0 && (FindV(TEXT("FlatColor")) || FindV(TEXT("Color Tint")) || FindT(TEXT("RGBA Mask")));
	if (bEnvMaster)
	{
		UMaterialExpression* C = EnvBase->Expr;   // RGB
		// Color masking: white -> ColorA/B/C(/D) by the RGBA mask channels (assumption: R->A, G->B, B->C, A->D, multiply onto base).
		if (FTexParam* Mask = FindT(TEXT("RGBA Mask")))
		{
			FVectorParam* CA = FindV(TEXT("ColorA")); FVectorParam* CB = FindV(TEXT("ColorB")); FVectorParam* CC = FindV(TEXT("ColorC")); FVectorParam* CD = FindV(TEXT("ColorD"));
			if (CA && CB && CC)
			{
				UMaterialExpression* MC = Lerp(Const3(FLinearColor::White), CA->Expr, Mask->Expr, 1);
				MC = Lerp(MC, CB->Expr, Mask->Expr, 2);
				MC = Lerp(MC, CC->Expr, Mask->Expr, 3);
				if (CD) { MC = Switch(TEXT("Enable 4th Color"), Lerp(MC, CD->Expr, Mask->Expr, 4), 0, MC, 0); }
				C = Switch(TEXT("Enable Color Masking"), Mul(M, C, 0, MC, 0, SY), 0, C, 0);
			}
		}
		// Color swatch: the swatch texture replaces the base color (assumption: sampled with the second UV set).
		if (FTexParam* Sw = FindT(TEXT("ColorSwatch")))
		{
			UMaterialExpressionTextureCoordinate* TC = AddExpr<UMaterialExpressionTextureCoordinate>(M, -800, SY); SY += 80;
			TC->CoordinateIndex = 1;
			Sw->Expr->Coordinates.Connect(0, TC);
			C = Switch(TEXT("Use ColorSwatch"), Sw->Expr, 0, C, 0);
		}
		if (FVectorParam* Tint = FindV(TEXT("Color Tint"))) { C = Switch(TEXT("Use Color Tint"), Mul(M, C, 0, Tint->Expr, 0, SY), 0, C, 0); }
		if (FVectorParam* Flat = FindV(TEXT("FlatColor"))) { C = Switch(TEXT("Use Flat Color"), Flat->Expr, 0, C, 0); }
		Base = C;
		// Emissive: "Use Emissive" ? (Emissive Mask.R if "Use Emissive Mask") * Emissive Color * Emissive Strength : none
		FVectorParam* EC = FindV(TEXT("Emissive Color")); FScalarParam* ES = FindS(TEXT("Emissive Strength")); FTexParam* EM = FindT(TEXT("Emissive Mask"));
		Emis = nullptr;
		if (EC)
		{
			UMaterialExpression* E = Mul(M, EC->Expr, 0, ES ? ES->Expr : nullptr, 0, SY);
			if (EM) { E = Switch(TEXT("Use Emissive Mask"), Mul(M, EM->Expr, 1, E, 0, SY), 0, E, 0); }
			Emis = Switch(TEXT("Use Emissive"), E, 0, Const3(FLinearColor::Black), 0);
		}
		Wired += TEXT(" [env-master graph]");
	}
	// Engine HLOD flatten material: each channel is Use<X> ? <X>Texture : <X>Const (the const defaults are 0, so
	// multiplying them in, as the generic wiring does, made every HLOD proxy black).
	if (!bEnvMaster && FindT(TEXT("BaseColorTexture")) && FindV(TEXT("BaseColorConst")))
	{
		Base = Switch(TEXT("UseBaseColor"), FindT(TEXT("BaseColorTexture"))->Expr, 0, FindV(TEXT("BaseColorConst"))->Expr, 0);
		if (FindT(TEXT("EmissiveColorTexture")) && FindV(TEXT("EmissiveColorConst")))
		{
			UMaterialExpression* E = Switch(TEXT("UseEmissiveColor"), FindT(TEXT("EmissiveColorTexture"))->Expr, 0, FindV(TEXT("EmissiveColorConst"))->Expr, 0);
			Emis = FindS(TEXT("EmissiveScale")) ? Mul(M, E, 0, FindS(TEXT("EmissiveScale"))->Expr, 0, SY) : E;
		}
		if (FindT(TEXT("RoughnessTexture")) && FindS(TEXT("RoughnessConst"))) { ED->Roughness.Connect(0, Switch(TEXT("UseRoughness"), FindT(TEXT("RoughnessTexture"))->Expr, 1, FindS(TEXT("RoughnessConst"))->Expr, 0)); }
		if (FindT(TEXT("MetallicTexture")) && FindS(TEXT("MetallicConst"))) { ED->Metallic.Connect(0, Switch(TEXT("UseMetallic"), FindT(TEXT("MetallicTexture"))->Expr, 1, FindS(TEXT("MetallicConst"))->Expr, 0)); }
		if (FindT(TEXT("NormalTexture"))) { ED->Normal.Connect(0, Switch(TEXT("UseNormal"), FindT(TEXT("NormalTexture"))->Expr, 0, Const3(FLinearColor(0, 0, 1)), 0)); }
		TNormal = nullptr; TMask = TRoughTex = TMetalTex = nullptr; SRough = SMetal = nullptr;   // handled here
		Wired += TEXT(" [hlod graph]");
	}
	// Generic: a material with a "Use Emissive" switch only glows when the switch is on.
	if (!bEnvMaster && Emis && !bUnlit) { Emis = Switch(TEXT("Use Emissive"), Emis, 0, Const3(FLinearColor::Black), 0); }

	// Remaining static switches stay as plain parameters so MIC static overrides still resolve.
	for (auto& KV : Switches)
	{
		if (UsedSwitches.Contains(KV.Key)) { continue; }
		UMaterialExpressionStaticBoolParameter* E = AddExpr<UMaterialExpressionStaticBoolParameter>(M, -1200, Y);
		E->ParameterName = KV.Key; E->Group = KV.Value.Group; E->DefaultValue = KV.Value.Value.AsStaticSwitch();
		E->UpdateParameterGuid(true, true);
		Y += 100;
	}

	if (Base) { ED->BaseColor.Connect(0, Base); }
	if (Emis) { ED->EmissiveColor.Connect(0, Emis); Wired += TEXT(" Emissive"); }
	if (TNormal && !bUnlit) { ED->Normal.Connect(0, TNormal->Expr); Wired += TEXT(" Normal"); }
	if (!bUnlit)
	{
		// Packed mask convention: R = AO, G = Roughness, B = Metallic (ORM).
		UMaterialExpression* RoughT = TMask ? TMask->Expr : (TRoughTex ? TRoughTex->Expr : nullptr);
		UMaterialExpression* MetalT = TMask ? TMask->Expr : (TMetalTex ? TMetalTex->Expr : nullptr);
		const int32 RoughOut = TMask ? 2 : 1, MetalOut = TMask ? 3 : 1;
		UMaterialExpression* Rough = Mul(M, RoughT, RoughOut, SRough ? SRough->Expr : nullptr, 0, 400);
		UMaterialExpression* Metal = Mul(M, MetalT, MetalOut, SMetal ? SMetal->Expr : nullptr, 0, 500);
		if (Rough) { ED->Roughness.Connect(Rough == RoughT ? RoughOut : 0, Rough); Wired += TEXT(" Roughness"); }
		if (Metal) { ED->Metallic.Connect(Metal == MetalT ? MetalOut : 0, Metal); Wired += TEXT(" Metallic"); }
		if (TMask) { ED->AmbientOcclusion.Connect(1, TMask->Expr); }
	}
	if (Blend == BLEND_Masked || IsTranslucentBlendMode(Blend))
	{
		UMaterialExpression* Op = nullptr; int32 OpOut = 0;
		if (TOpacity) { Op = TOpacity->Expr; OpOut = 1; }
		else if (TBase && TBase->Tex) { Op = TBase->Expr; OpOut = 4; }
		if (SOpacity) { Op = Mul(M, Op, OpOut, SOpacity->Expr, 0, 600); if (Op != SOpacity->Expr) { OpOut = 0; } }
		if (Op)
		{
			if (Blend == BLEND_Masked) { ED->OpacityMask.Connect(OpOut, Op); Wired += TEXT(" OpacityMask"); }
			else { ED->Opacity.Connect(OpOut, Op); Wired += TEXT(" Opacity"); }
		}
	}
	auto NameOf = [](auto* P) { return P ? P->Name.ToString() : FString(TEXT("-")); };
	FString Detail = FString::Printf(TEXT(" | base=%s tint=%s normal=%s mask=%s emis=%s/%s/%s"), *NameOf(TBase), *NameOf(VBase), *NameOf(TNormal), *NameOf(TMask), *NameOf(TEmis), *NameOf(VEmis), *NameOf(SEmis));
	FString Params = TEXT(" | T:");
	for (FTexParam& T : Texs)
	{
		Params += FString::Printf(TEXT(" %s=%s(%dx%d,%s)"), *T.Name.ToString(), T.Tex ? *T.Tex->GetName() : TEXT("null"),
			T.Tex ? (int32)T.Tex->GetSurfaceWidth() : 0, T.Tex ? (int32)T.Tex->GetSurfaceHeight() : 0, T.Tex && T.Tex->GetResource() ? TEXT("res") : TEXT("nores"));
	}
	Params += TEXT(" V:");
	for (FVectorParam& V : Vectors) { Params += FString::Printf(TEXT(" %s=(%.2f,%.2f,%.2f)"), *V.Name.ToString(), V.Expr->DefaultValue.R, V.Expr->DefaultValue.G, V.Expr->DefaultValue.B); }
	Params += TEXT(" S:");
	for (FScalarParam& S : Scalars) { Params += FString::Printf(TEXT(" %s=%.2f"), *S.Name.ToString(), S.Expr->DefaultValue); }
	OutSummary = FString::Printf(TEXT("tex=%d scalar=%d vector=%d wired:%s%s%s"), Texs.Num(), Scalars.Num(), Vectors.Num(), Wired.IsEmpty() ? TEXT(" (none)") : *Wired, *Detail, *Params);
	return true;
}

// True when the cooked (shipped) shader map for this material loaded with at least one shader.
static bool HasShippedShaderMap(UMaterial* M)
{
	const FMaterialResource* R = M->GetMaterialResource(GMaxRHIFeatureLevel);
	const FMaterialShaderMap* SM = R ? R->GetGameThreadShaderMap() : nullptr;
	const FMaterialShaderMapContent* C = SM ? SM->GetContent() : nullptr;
	return C && C->GetNumShaders() > 0;
}

static void Run(const FString& Filter, bool bFallbackOnly = false)
{
	TArray<UMaterial*> Targets;
	int32 KeptOriginal = 0;
	for (TObjectIterator<UMaterial> It; It; ++It)
	{
		UMaterial* M = *It;
		if (!IsCookedForEditor(M) || M->HasAnyFlags(RF_ClassDefaultObject) || M->GetExpressions().Num() > 0) { continue; }
		if (!Filter.IsEmpty() && Filter != TEXT("all") && !M->GetPathName().Contains(Filter)) { continue; }
		if (bFallbackOnly && HasShippedShaderMap(M)) { ++KeptOriginal; continue; }
		if (bFallbackOnly) { UE_LOG(LogA2Proxy, Display, TEXT("fallback: no shipped shader map for %s, proxying it"), *M->GetPathName()); }
		Targets.Add(M);
	}
	if (bFallbackOnly) { UE_LOG(LogA2Proxy, Display, TEXT("A2 proxy fallback: %d material(s) keep their shipped shaders, %d need a proxy"), KeptOriginal, Targets.Num()); }
	if (Targets.Num() == 0) { return; }

	int32 Built = 0;
	{
		FMaterialUpdateContext UpdateContext;
		for (UMaterial* M : Targets)
		{
			FString Summary;
			if (!BuildProxyGraph(M, Summary)) { continue; }
			M->PreEditChange(nullptr);
			M->PostEditChange();          // UpdateCachedExpressionData + CacheResourceShadersForRendering(bRegenerateId=true)
			UpdateContext.AddMaterial(M);
			++Built;
			UE_LOG(LogA2Proxy, Display, TEXT("proxy %s [%s %s%s]: %s"), *M->GetPathName(),
				*StaticEnum<EBlendMode>()->GetNameStringByValue(M->BlendMode),
				M->GetShadingModels().HasOnlyShadingModel(MSM_Unlit) ? TEXT("Unlit") : TEXT("Lit"),
				M->IsTwoSided() ? TEXT(" TwoSided") : TEXT(""), *Summary);
		}
		// Instances of the proxied materials: static-permutation instances own cooked inline shader maps too.
		int32 Instances = 0;
		for (TObjectIterator<UMaterialInstance> It; It; ++It)
		{
			UMaterialInstance* MI = *It;
			if (MI->HasAnyFlags(RF_ClassDefaultObject) || !Targets.Contains(MI->GetMaterial())) { continue; }
			if (MI->bHasStaticPermutationResource)
			{
				FStaticParameterSet Params = MI->GetStaticParameters();
				FMaterialInstanceBasePropertyOverrides Overrides = MI->BasePropertyOverrides;
				MI->UpdateStaticPermutation(Params, Overrides, /*bForceStaticPermutationUpdate*/ true, &UpdateContext);
			}
			UpdateContext.AddMaterialInstance(MI);
			++Instances;
		}
		UE_LOG(LogA2Proxy, Display, TEXT("A2 proxy materials: %d base material(s) rebuilt, %d instance(s) updated"), Built, Instances);
	}
}
}

static FAutoConsoleCommand GA2ProxyCmd(TEXT("a2.ProxyMaterials"),
	TEXT("Build approximate expression graphs for cooked materials (all, or those whose path contains the argument)."),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args) { A2Proxy::Run(Args.Num() ? Args[0] : FString()); }));

// Test helpers: point every level viewport at an actor (by name/label substring) after shaders are done.
static void A2ViewActor(const FString& Sub, float Dist)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		if (!It->GetName().Contains(Sub) && !It->GetActorLabel().Contains(Sub)) { continue; }
		const FVector Target = It->GetActorLocation();
		const FRotator Rot = It->GetActorRotation();
		for (FLevelEditorViewportClient* VC : GEditor->GetLevelViewportClients())
		{
			VC->SetViewLocation(Target - Rot.Vector() * Dist + FVector(0, 0, 150));
			VC->SetViewRotation(FRotator(-5.f, Rot.Yaw, 0.f));
			VC->Invalidate();
		}
		UE_LOG(LogA2Proxy, Display, TEXT("a2.ViewActor: %s at %s yaw %.0f"), *It->GetName(), *Target.ToString(), Rot.Yaw);
		return;
	}
	UE_LOG(LogA2Proxy, Warning, TEXT("a2.ViewActor: no actor matching %s"), *Sub);
}

static FAutoConsoleCommand GA2ViewCmd(TEXT("a2.ViewActor"), TEXT("a2.ViewActor <name substring> [distance]"),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
	{
		if (Args.Num()) { A2ViewActor(Args[0], Args.Num() > 1 ? FCString::Atof(*Args[1]) : 0.f); }
	}));

// Show every loaded sublevel in the editor and log what each contains.
static void A2ShowLevels()
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	for (ULevelStreaming* LS : World->GetStreamingLevels())
	{
		ULevel* L = LS ? LS->GetLoadedLevel() : nullptr;
		UE_LOG(LogA2Proxy, Display, TEXT("level %s loaded=%d visibleInEditor=%d actors=%d"), LS ? *LS->GetWorldAssetPackageName() : TEXT("?"),
			L != nullptr, LS ? LS->GetShouldBeVisibleInEditor() : 0, L ? L->Actors.Num() : 0);
		if (L && !LS->GetShouldBeVisibleInEditor()) { UEditorLevelUtils::SetLevelVisibility(L, true, false); }
	}
}
static FAutoConsoleCommand GA2ShowLevelsCmd(TEXT("a2.ShowLevels"), TEXT("Make all loaded sublevels visible and log them."),
	FConsoleCommandDelegate::CreateStatic(&A2ShowLevels));

static void A2DumpLights()
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	for (TObjectIterator<UActorComponent> It; It; ++It)
	{
		UActorComponent* C = *It;
		if (C->GetWorld() != World || !C->IsRegistered()) { continue; }
		const FString Owner = C->GetOwner() ? C->GetOwner()->GetName() + TEXT(" (") + C->GetOwner()->GetLevel()->GetOutermost()->GetName() + TEXT(")") : TEXT("?");
		if (USkyLightComponent* S = Cast<USkyLightComponent>(C))
		{
			UE_LOG(LogA2Proxy, Display, TEXT("SKYLIGHT %s: src=%d cubemap=%s intensity=%.3f mobility=%d visible=%d lowerHemiBlack=%d realtime=%d"), *Owner,
				(int32)S->SourceType, S->Cubemap ? *S->Cubemap->GetPathName() : TEXT("null"), S->Intensity, (int32)S->Mobility, S->IsVisible(), S->bLowerHemisphereIsBlack, S->bRealTimeCapture);
		}
		else if (ULightComponent* L = Cast<ULightComponent>(C))
		{
			UE_LOG(LogA2Proxy, Display, TEXT("LIGHT %s %s: intensity=%.3f color=%s mobility=%d visible=%d affectsWorld=%d"), *C->GetClass()->GetName(), *Owner,
				L->Intensity, *L->LightColor.ToString(), (int32)L->Mobility, L->IsVisible(), L->bAffectsWorld);
		}
		else if (UExponentialHeightFogComponent* F = Cast<UExponentialHeightFogComponent>(C))
		{
			UE_LOG(LogA2Proxy, Display, TEXT("FOG %s: density=%.4f falloff=%.4f color=%s visible=%d"), *Owner, F->FogDensity, F->FogHeightFalloff, *F->FogInscatteringLuminance.ToString(), F->IsVisible());
		}
		else if (Cast<USkyAtmosphereComponent>(C)) { UE_LOG(LogA2Proxy, Display, TEXT("SKYATMOSPHERE %s"), *Owner); }
	}
	for (TActorIterator<APostProcessVolume> It(World); It; ++It)
	{
		const FPostProcessSettings& PP = It->Settings;
		UE_LOG(LogA2Proxy, Display, TEXT("PPV %s unbound=%d enabled=%d expMethod=%d(ov %d) bias=%.2f(ov %d) min=%.2f max=%.2f"), *It->GetName(), It->bUnbound, It->bEnabled,
			(int32)PP.AutoExposureMethod, PP.bOverride_AutoExposureMethod, PP.AutoExposureBias, PP.bOverride_AutoExposureBias, PP.AutoExposureMinBrightness, PP.AutoExposureMaxBrightness);
	}
}
static FAutoConsoleCommand GA2DumpLightsCmd(TEXT("a2.DumpLights"), TEXT("Log lights, sky light, fog and post-process volumes in the editor world."),
	FConsoleCommandDelegate::CreateStatic(&A2DumpLights));

static void A2ViewMode(const TArray<FString>& Args)
{
	if (!GEditor || !Args.Num()) { return; }
	EViewModeIndex Mode = VMI_Lit;
	if (Args[0] == TEXT("unlit")) { Mode = VMI_Unlit; }
	else if (Args[0] == TEXT("lightingonly")) { Mode = VMI_LightingOnly; }
	else if (Args[0] == TEXT("basecolor")) { Mode = VMI_VisualizeBuffer; }
	for (FLevelEditorViewportClient* VC : GEditor->GetLevelViewportClients())
	{
		VC->SetViewMode(Mode);
		if (Mode == VMI_VisualizeBuffer) { VC->CurrentBufferVisualizationMode = TEXT("BaseColor"); }
		VC->Invalidate();
	}
}
static FAutoConsoleCommand GA2ViewModeCmd(TEXT("a2.ViewMode"), TEXT("a2.ViewMode lit|unlit|lightingonly|basecolor for all level viewports"),
	FConsoleCommandWithArgsDelegate::CreateStatic(&A2ViewMode));

// Census of rendered primitives: component class -> count, and material class/proxied state.
static void A2Census()
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	TMap<FString, int32> ByClass, ByMat, MeshFlags;
	for (TObjectIterator<UPrimitiveComponent> It; It; ++It)
	{
		UPrimitiveComponent* P = *It;
		if (P->GetWorld() != World || !P->IsRegistered() || !P->IsVisible()) { continue; }
		ByClass.FindOrAdd(P->GetClass()->GetPathName())++;
		if (UStaticMeshComponent* SMC = Cast<UStaticMeshComponent>(P))
		{
			UStaticMesh* SM = SMC->GetStaticMesh();
			MeshFlags.FindOrAdd(!SM ? TEXT("no mesh") : (SM->HasValidRenderData() ? (SM->IsNaniteEnabled() ? TEXT("nanite") : TEXT("ok")) : TEXT("no renderdata")))++;
			for (int32 i = 0; i < SMC->GetNumMaterials(); ++i)
			{
				UMaterialInterface* MI = SMC->GetMaterial(i);
				UMaterial* Base = MI ? MI->GetMaterial() : nullptr;
				FString K = !MI ? TEXT("null") : !Base ? TEXT("nobase") : Base->GetExpressions().Num() ? (Base->GetPackage()->bIsCookedForEditor ? TEXT("proxied") : TEXT("engine")) : TEXT("cooked-no-graph");
				if (Base && Base->IsDefaultMaterial()) { K = TEXT("default"); }
				ByMat.FindOrAdd(K)++;
			}
		}
	}
	ByClass.ValueSort(TGreater<int32>());
	for (auto& KV : ByClass) { UE_LOG(LogA2Proxy, Display, TEXT("census prim %6d %s"), KV.Value, *KV.Key); }
	for (auto& KV : ByMat) { UE_LOG(LogA2Proxy, Display, TEXT("census smc-material %6d %s"), KV.Value, *KV.Key); }
	for (auto& KV : MeshFlags) { UE_LOG(LogA2Proxy, Display, TEXT("census staticmesh %6d %s"), KV.Value, *KV.Key); }
}
static FAutoConsoleCommand GA2CensusCmd(TEXT("a2.Census"), TEXT("Log rendered primitive classes and material states."),
	FConsoleCommandDelegate::CreateStatic(&A2Census));

// Detailed geometry census: per level, mesh-bearing components and why they might not render.
static void A2Census2()
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	FBox All(ForceInit);
	TMap<FString, int32> Reasons, ActorClasses;
	for (ULevel* L : World->GetLevels())
	{
		if (!L) { continue; }
		int32 SMC = 0, Ok = 0;
		TMap<FString, int32> R;
		for (AActor* A : L->Actors)
		{
			if (!A) { continue; }
			ActorClasses.FindOrAdd(A->GetClass()->GetName())++;
			if (A->Implements<ULevelInstanceInterface>())
			{
				ILevelInstanceInterface* LI = Cast<ILevelInstanceInterface>(A);
				ULevelInstanceSubsystem* LIS = World->GetSubsystem<ULevelInstanceSubsystem>();
				const bool bLoaded = LIS && LIS->IsLoaded(LI);
				R.FindOrAdd(bLoaded ? TEXT("levelinstance loaded") : TEXT("levelinstance NOT loaded"))++;
				UE_LOG(LogA2Proxy, Display, TEXT("census2 LI %s -> %s loaded=%d"), *A->GetName(), *LI->GetWorldAssetPackage(), bLoaded);
			}
			TInlineComponentArray<UStaticMeshComponent*> Comps(A);
			for (UStaticMeshComponent* C : Comps)
			{
				++SMC;
				FString Why;
				if (!C->GetStaticMesh()) { Why = TEXT("no mesh"); }
				else if (!C->IsRegistered()) { Why = TEXT("not registered"); }
				else if (!C->IsVisible()) { Why = TEXT("not visible"); }
				else if (A->IsHiddenEd() || A->IsTemporarilyHiddenInEditor()) { Why = TEXT("actor hidden in editor"); }
				else if (C->bHiddenInGame) { Why = TEXT("hidden in game (still drawn in editor)"); }
				else if (!C->IsRenderStateCreated()) { Why = TEXT("no render state"); }
				else if (C->GetComponentScale().IsNearlyZero()) { Why = TEXT("zero scale"); }
				else if (Cast<UInstancedStaticMeshComponent>(C) && Cast<UInstancedStaticMeshComponent>(C)->GetInstanceCount() == 0) { Why = TEXT("ISM with 0 instances"); }
				else { ++Ok; All += C->Bounds.GetBox(); Why = TEXT("ok"); }
				R.FindOrAdd(Why)++; Reasons.FindOrAdd(Why)++;
				if (Why != TEXT("ok")) { Reasons.FindOrAdd(Why + TEXT(" / ") + A->GetClass()->GetName() + TEXT(" / ") + C->GetClass()->GetName())++; }
			}
		}
		FString RS; for (auto& KV : R) { RS += FString::Printf(TEXT(" %s=%d"), *KV.Key, KV.Value); }
		UE_LOG(LogA2Proxy, Display, TEXT("census2 level %s actors=%d smc=%d ok=%d visible=%d :%s"), *L->GetOutermost()->GetName(), L->Actors.Num(), SMC, Ok, L->bIsVisible, *RS);
	}
	Reasons.ValueSort(TGreater<int32>());
	for (auto& KV : Reasons) { UE_LOG(LogA2Proxy, Display, TEXT("census2 reason %6d %s"), KV.Value, *KV.Key); }
	ActorClasses.ValueSort(TGreater<int32>());
	int32 n = 0; for (auto& KV : ActorClasses) { if (n++ < 40) { UE_LOG(LogA2Proxy, Display, TEXT("census2 actorclass %6d %s"), KV.Value, *KV.Key); } }
	UE_LOG(LogA2Proxy, Display, TEXT("census2 bounds of rendering meshes: %s"), *All.ToString());
	for (ULevelStreaming* LS : World->GetStreamingLevels())
	{
		if (LS && !LS->GetLoadedLevel()) { UE_LOG(LogA2Proxy, Warning, TEXT("census2 streaming level NOT loaded: %s"), *LS->GetWorldAssetPackageName()); }
	}
}
static FAutoConsoleCommand GA2Census2Cmd(TEXT("a2.Census2"), TEXT("Detailed per-level geometry census."), FConsoleCommandDelegate::CreateStatic(&A2Census2));

// Cooked ALevelInstance actors only carry CookedWorldAsset; the editor reads the editor-only WorldAsset (empty), and the
// actor GUID used for the instance ID is editor-only too. Copy CookedWorldAsset -> WorldAsset, give the actor a
// deterministic GUID, and re-register so the LevelInstanceSubsystem loads the level (repeats for nested instances).
static int32 A2LoadLevelInstances(UWorld* World)
{
	if (!World) { return 0; }
	FSoftObjectProperty* WorldProp = FindFProperty<FSoftObjectProperty>(ALevelInstance::StaticClass(), TEXT("WorldAsset"));
	FSoftObjectProperty* CookedProp = FindFProperty<FSoftObjectProperty>(ALevelInstance::StaticClass(), TEXT("CookedWorldAsset"));
	ULevelInstanceSubsystem* LIS = World->GetSubsystem<ULevelInstanceSubsystem>();
	if (!WorldProp || !CookedProp || !LIS) { UE_LOG(LogA2Proxy, Warning, TEXT("A2 LevelInstances: missing property or subsystem")); return 0; }
	int32 Total = 0;
	for (int32 Pass = 0; Pass < 8; ++Pass)
	{
		TArray<ALevelInstance*> Fix;
		for (TActorIterator<ALevelInstance> It(World); It; ++It)
		{
			ALevelInstance* LI = *It;
			FSoftObjectPtr* WA = WorldProp->GetPropertyValuePtr_InContainer(LI);
			const FSoftObjectPtr* CA = CookedProp->GetPropertyValuePtr_InContainer(LI);
			if (WA->IsNull() && !CA->IsNull()) { Fix.Add(LI); }
		}
		if (Fix.Num() == 0) { break; }
		for (ALevelInstance* LI : Fix)
		{
			*WorldProp->GetPropertyValuePtr_InContainer(LI) = *CookedProp->GetPropertyValuePtr_InContainer(LI);
			if (!LI->GetActorGuid().IsValid())
			{
				const uint32 H = GetTypeHash(LI->GetPathName());
				if (FStructProperty* GP = FindFProperty<FStructProperty>(AActor::StaticClass(), TEXT("ActorGuid")))
				{
					*GP->ContainerPtrToValuePtr<FGuid>(LI) = FGuid(0xA2A2A2A2, H, GetTypeHash(LI->GetLevel()->GetOutermost()->GetName()), GetTypeHash(LI->GetName()));
				}
			}
			LI->UnregisterAllComponents();
			LI->RegisterAllComponents();
			UE_LOG(LogA2Proxy, Display, TEXT("A2 LevelInstance %s -> %s loaded=%d"), *LI->GetName(), *LI->GetWorldAssetPackage(), LI->IsLoaded());
		}
		Total += Fix.Num();
		LIS->UpdateStreamingState();
		World->FlushLevelStreaming(EFlushLevelStreamingType::Full);
	}
	UE_LOG(LogA2Proxy, Display, TEXT("A2 LevelInstances: fixed %d"), Total);
	return Total;
}
static FAutoConsoleCommand GA2LICmd(TEXT("a2.LoadLevelInstances"), TEXT("Load cooked level instances in the editor world."),
	FConsoleCommandDelegate::CreateLambda([]() { A2LoadLevelInstances(GEditor ? GEditor->GetEditorWorldContext().World() : nullptr); }));

static void A2SetView(const FVector& Loc, const FRotator& Rot)
{
	for (FLevelEditorViewportClient* VC : GEditor->GetLevelViewportClients())
	{
		if (!VC->IsPerspective()) { continue; }
		VC->SetViewLocation(Loc); VC->SetViewRotation(Rot); VC->Invalidate();
	}
	UE_LOG(LogA2Proxy, Display, TEXT("a2 view at %s rot %s"), *Loc.ToString(), *Rot.ToString());
}
// a2.GameView 1|0 : hide editor-only clutter (volumes, icons, wireframes), like pressing G.
static FAutoConsoleCommand GA2GameViewCmd(TEXT("a2.GameView"), TEXT("a2.GameView 1|0"),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
	{
		const bool b = Args.Num() == 0 || Args[0] != TEXT("0");
		for (FLevelEditorViewportClient* VC : GEditor->GetLevelViewportClients()) { VC->SetGameView(b); VC->Invalidate(); }
	}));
// a2.ViewAt x y z pitch yaw
static FAutoConsoleCommand GA2ViewAtCmd(TEXT("a2.ViewAt"), TEXT("a2.ViewAt x y z pitch yaw"),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& A)
	{
		if (A.Num() >= 5) { A2SetView(FVector(FCString::Atof(*A[0]), FCString::Atof(*A[1]), FCString::Atof(*A[2])), FRotator(FCString::Atof(*A[3]), FCString::Atof(*A[4]), 0)); }
	}));
// a2.ViewOverview [yaw] [pitch] [distscale]: frame all rendering meshes smaller than 1 km (skips sky spheres/vistas).
static FAutoConsoleCommand GA2OverviewCmd(TEXT("a2.ViewOverview"), TEXT("a2.ViewOverview [yaw] [pitch] [distscale]"),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& A)
	{
		UWorld* World = GEditor->GetEditorWorldContext().World();
		// robust bounds: 5th..95th percentile of mesh centers per axis (vista/sky meshes sit millions of units away)
		TArray<double> Xs, Ys, Zs;
		for (TObjectIterator<UStaticMeshComponent> It; It; ++It)
		{
			if (It->GetWorld() == World && It->IsRegistered() && It->IsVisible() && It->GetStaticMesh() && It->Bounds.SphereRadius < 100000.f)
			{
				const FVector C = It->Bounds.Origin; Xs.Add(C.X); Ys.Add(C.Y); Zs.Add(C.Z);
			}
		}
		if (Xs.Num() == 0) { return; }
		Xs.Sort(); Ys.Sort(); Zs.Sort();
		const int32 Lo = Xs.Num() / 20, Hi = Xs.Num() - 1 - Xs.Num() / 20;
		FBox B(FVector(Xs[Lo], Ys[Lo], Zs[Lo]), FVector(Xs[Hi], Ys[Hi], Zs[Hi]));
		const float Yaw = A.Num() > 0 ? FCString::Atof(*A[0]) : 45.f, Pitch = A.Num() > 1 ? FCString::Atof(*A[1]) : -25.f, Scale = A.Num() > 2 ? FCString::Atof(*A[2]) : 1.f;
		const FRotator R(Pitch, Yaw, 0);
		const float Dist = B.GetExtent().Size() * 1.2f * Scale;
		UE_LOG(LogA2Proxy, Display, TEXT("a2 overview bounds %s"), *B.ToString());
		A2SetView(B.GetCenter() - R.Vector() * Dist, R);
	}));

// a2.DumpMICs <base material substring> : log every loaded MIC of that parent with its overrides and static switches.
static FAutoConsoleCommand GA2DumpMICsCmd(TEXT("a2.DumpMICs"), TEXT("a2.DumpMICs <base material substring>"),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& A)
	{
		if (!A.Num()) { return; }
		for (TObjectIterator<UMaterialInstanceConstant> It; It; ++It)
		{
			UMaterialInstanceConstant* MI = *It;
			UMaterial* Base = MI->GetMaterial();
			if (!Base || !Base->GetName().Contains(A[0])) { continue; }
			FString S;
			for (const FTextureParameterValue& V : MI->TextureParameterValues) { S += FString::Printf(TEXT(" T[%s]=%s"), *V.ParameterInfo.Name.ToString(), V.ParameterValue ? *V.ParameterValue->GetName() : TEXT("null")); }
			for (const FVectorParameterValue& V : MI->VectorParameterValues) { S += FString::Printf(TEXT(" V[%s]=(%.2f,%.2f,%.2f,%.2f)"), *V.ParameterInfo.Name.ToString(), V.ParameterValue.R, V.ParameterValue.G, V.ParameterValue.B, V.ParameterValue.A); }
			for (const FScalarParameterValue& V : MI->ScalarParameterValues) { S += FString::Printf(TEXT(" S[%s]=%.3f"), *V.ParameterInfo.Name.ToString(), V.ParameterValue); }
			const FStaticParameterSet SP = MI->GetStaticParameters();
			for (const FStaticSwitchParameter& V : SP.StaticSwitchParameters) { S += FString::Printf(TEXT(" SW[%s]=%d"), *V.ParameterInfo.Name.ToString(), V.Value); }
			UE_LOG(LogA2Proxy, Display, TEXT("MIC %s parent=%s base=%s:%s"), *MI->GetPathName(), MI->Parent ? *MI->Parent->GetName() : TEXT("-"), *Base->GetName(), *S);
		}
		// base material static switch defaults
		for (TObjectIterator<UMaterial> It; It; ++It)
		{
			if (!It->GetName().Contains(A[0])) { continue; }
			TMap<FMaterialParameterInfo, FMaterialParameterMetadata> P;
			It->GetAllParametersOfType(EMaterialParameterType::StaticSwitch, P);
			FString S; for (auto& KV : P) { S += FString::Printf(TEXT(" SW[%s]=%d"), *KV.Key.Name.ToString(), KV.Value.Value.AsStaticSwitch()); }
			UE_LOG(LogA2Proxy, Display, TEXT("BASE %s:%s"), *It->GetPathName(), *S);
		}
	}));

// a2.Pick [yawOffset pitchOffset]: trace from the perspective viewport camera, log what is hit (mesh + material chain).
static FAutoConsoleCommand GA2PickCmd(TEXT("a2.Pick"), TEXT("a2.Pick [dyaw dpitch]"),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& A)
	{
		UWorld* World = GEditor->GetEditorWorldContext().World();
		for (FLevelEditorViewportClient* VC : GEditor->GetLevelViewportClients())
		{
			if (!VC->IsPerspective()) { continue; }
			FRotator R = VC->GetViewRotation();
			if (A.Num() >= 2) { R.Yaw += FCString::Atof(*A[0]); R.Pitch += FCString::Atof(*A[1]); }
			const FVector S = VC->GetViewLocation(), E = S + R.Vector() * 2.0e7;
			FHitResult Hit;
			FCollisionQueryParams Q; Q.bTraceComplex = true;
			// meshes may have no collision in the editor: fall back to a brute-force bounds/ray test on static mesh components
			UPrimitiveComponent* Best = nullptr; double BestT = 1e30;
			for (TObjectIterator<UStaticMeshComponent> It; It; ++It)
			{
				if (It->GetWorld() != World || !It->IsRegistered() || !It->IsVisible() || !It->GetStaticMesh() || It->Bounds.SphereRadius > 1.0e6) { continue; }
				const FBox B = It->Bounds.GetBox();
				FVector HitLoc, HitNorm; float T;
				if (FMath::LineExtentBoxIntersection(B, S, E, FVector::ZeroVector, HitLoc, HitNorm, T) && T < BestT)
				{
					// prefer a real triangle hit when collision exists
					FHitResult H;
					if (It->LineTraceComponent(H, S, E, Q)) { if (H.Time < BestT) { BestT = H.Time; Best = *It; } }
					else if (T < BestT) { BestT = T; Best = *It; }
				}
			}
			if (!Best) { UE_LOG(LogA2Proxy, Display, TEXT("a2.Pick: nothing")); return; }
			UStaticMeshComponent* C = Cast<UStaticMeshComponent>(Best);
			UE_LOG(LogA2Proxy, Display, TEXT("a2.Pick: %s.%s mesh=%s level=%s"), *C->GetOwner()->GetName(), *C->GetName(), *C->GetStaticMesh()->GetPathName(), *C->GetOwner()->GetLevel()->GetOutermost()->GetName());
			for (int32 i = 0; i < C->GetNumMaterials(); ++i)
			{
				FString Chain; UMaterialInterface* MI = C->GetMaterial(i);
				while (MI) { Chain += TEXT(" -> ") + MI->GetName(); UMaterialInstance* I = Cast<UMaterialInstance>(MI); MI = I ? I->Parent.Get() : nullptr; }
				UE_LOG(LogA2Proxy, Display, TEXT("a2.Pick:   slot %d%s"), i, *Chain);
				if (UMaterialInstanceConstant* MIC = Cast<UMaterialInstanceConstant>(C->GetMaterial(i)))
				{
					FString S2;
					for (const FTextureParameterValue& V : MIC->TextureParameterValues) { S2 += FString::Printf(TEXT(" T[%s]=%s"), *V.ParameterInfo.Name.ToString(), V.ParameterValue ? *V.ParameterValue->GetName() : TEXT("null")); }
					for (const FVectorParameterValue& V : MIC->VectorParameterValues) { S2 += FString::Printf(TEXT(" V[%s]=(%.2f,%.2f,%.2f)"), *V.ParameterInfo.Name.ToString(), V.ParameterValue.R, V.ParameterValue.G, V.ParameterValue.B); }
					for (const FStaticSwitchParameter& V : MIC->GetStaticParameters().StaticSwitchParameters) { if (V.Value) { S2 += FString::Printf(TEXT(" SW[%s]"), *V.ParameterInfo.Name.ToString()); } }
					UE_LOG(LogA2Proxy, Display, TEXT("a2.Pick:     %s"), *S2);
				}
			}
			return;
		}
	}));

// a2.TopMaterials: materials by number of using mesh components (and summed bounds area), with MIC overrides.
static FAutoConsoleCommand GA2TopMatCmd(TEXT("a2.TopMaterials"), TEXT("Most-used materials on rendering static meshes."),
	FConsoleCommandDelegate::CreateLambda([]()
	{
		UWorld* World = GEditor->GetEditorWorldContext().World();
		TMap<UMaterialInterface*, double> Area; TMap<UMaterialInterface*, int32> Count;
		for (TObjectIterator<UStaticMeshComponent> It; It; ++It)
		{
			if (It->GetWorld() != World || !It->IsRegistered() || !It->IsVisible() || !It->GetStaticMesh() || It->Bounds.SphereRadius > 1.0e6) { continue; }
			for (int32 i = 0; i < It->GetNumMaterials(); ++i) { if (UMaterialInterface* MI = It->GetMaterial(i)) { Area.FindOrAdd(MI) += FMath::Square(It->Bounds.SphereRadius) / It->GetNumMaterials(); Count.FindOrAdd(MI)++; } }
		}
		Area.ValueSort(TGreater<double>());
		int32 n = 0;
		for (auto& KV : Area)
		{
			if (n++ >= 25) { break; }
			UMaterialInterface* MI = KV.Key; FString Chain;
			for (UMaterialInterface* X = MI; X; ) { Chain += TEXT(" -> ") + X->GetName(); UMaterialInstance* I = Cast<UMaterialInstance>(X); X = I ? I->Parent.Get() : nullptr; }
			FString S2;
			if (UMaterialInstanceConstant* MIC = Cast<UMaterialInstanceConstant>(MI))
			{
				for (const FTextureParameterValue& V : MIC->TextureParameterValues) { S2 += FString::Printf(TEXT(" T[%s]=%s"), *V.ParameterInfo.Name.ToString(), V.ParameterValue ? *V.ParameterValue->GetName() : TEXT("null")); }
				for (const FVectorParameterValue& V : MIC->VectorParameterValues) { S2 += FString::Printf(TEXT(" V[%s]=(%.2f,%.2f,%.2f)"), *V.ParameterInfo.Name.ToString(), V.ParameterValue.R, V.ParameterValue.G, V.ParameterValue.B); }
				for (const FStaticSwitchParameter& V : MIC->GetStaticParameters().StaticSwitchParameters) { if (V.Value) { S2 += FString::Printf(TEXT(" SW[%s]"), *V.ParameterInfo.Name.ToString()); } }
			}
			UE_LOG(LogA2Proxy, Display, TEXT("topmat %.3g n=%d%s |%s"), KV.Value, Count[MI], *Chain, *S2);
		}
	}));

// a2.Tonemapper 0|1 : the shipped game renders mobile LDR (r.MobileHDR=False), which has no filmic tonemapper; turning
// it off in the editor viewport is a closer preview of the in-headset brightness.
static FAutoConsoleCommand GA2TonemapCmd(TEXT("a2.Tonemapper"), TEXT("a2.Tonemapper 0|1"),
	FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& A)
	{
		const bool b = A.Num() == 0 || A[0] != TEXT("0");
		for (FLevelEditorViewportClient* VC : GEditor->GetLevelViewportClients()) { VC->EngineShowFlags.SetTonemapper(b); VC->Invalidate(); }
	}));

// a2.ShaderMaps: did the cooked (shipped) inline shader maps survive loading? Counts cooked UMaterials by the state of their
// SM5 FMaterialResource game-thread shader map, and lists vertex factories present in the loaded mesh shader maps.
static void A2ShaderMaps()
{
	int32 Total = 0, NoRes = 0, NoMap = 0, Empty = 0, Loaded = 0, Complete = 0;
	TMap<FString, int32> VFs; TArray<FString> NoMapSample, LoadedSample;
	for (TObjectIterator<UMaterial> It; It; ++It)
	{
		UMaterial* M = *It;
		if (!M->GetPackage() || !M->GetPackage()->HasAnyPackageFlags(PKG_Cooked | PKG_FilterEditorOnly)) { continue; }
		++Total;
		FMaterialResource* R = M->GetMaterialResource(GMaxRHIFeatureLevel);
		if (!R) { ++NoRes; continue; }
		FMaterialShaderMap* SM = R->GetGameThreadShaderMap();
		if (!SM) { ++NoMap; if (NoMapSample.Num() < 15) { NoMapSample.Add(M->GetPathName()); } continue; }
		const FMaterialShaderMapContent* C = SM->GetContent();
		const uint32 N = C ? C->GetNumShaders() : 0;
		if (N == 0) { ++Empty; continue; }
		++Loaded; if (LoadedSample.Num() < 15) { LoadedSample.Add(FString::Printf(TEXT("%s (%u shaders, frozen %u B)"), *M->GetPathName(), N, SM->GetFrozenContentSize())); }
		if (R->IsGameThreadShaderMapComplete()) { ++Complete; }
		TMap<FShaderId, TShaderRef<FShader>> Shaders; SM->GetShaderList(Shaders);
		TSet<FString> Seen;
		for (const auto& P : Shaders) { Seen.Add(P.Key.VFType ? FString(P.Key.VFType->GetName()) : TEXT("<no VF>")); }
		for (const FString& V : Seen) { VFs.FindOrAdd(V)++; }
	}
	UE_LOG(LogA2Proxy, Display, TEXT("shadermaps cooked=%d noResource=%d noMap=%d emptyMap=%d withShaders=%d complete=%d (feature level %d)"),
		Total, NoRes, NoMap, Empty, Loaded, Complete, (int32)GMaxRHIFeatureLevel);
	for (const auto& P : VFs) { UE_LOG(LogA2Proxy, Display, TEXT("shadermaps vf %5d %s"), P.Value, *P.Key); }
	for (const FString& S : NoMapSample) { UE_LOG(LogA2Proxy, Display, TEXT("shadermaps nomap %s"), *S); }
	for (const FString& S : LoadedSample) { UE_LOG(LogA2Proxy, Display, TEXT("shadermaps loaded %s"), *S); }
}
static FAutoConsoleCommand GA2ShaderMapsCmd(TEXT("a2.ShaderMaps"), TEXT("Report cooked material shader map state."), FConsoleCommandDelegate::CreateStatic(&A2ShaderMaps));

// HLOD census: for the LODActors nearest the editor camera, does the proxy/children swap behave like shipping?
// Stock rule (FLODSceneTree::UpdateVisibilityStates): a proxy draws only when dist >= MinDrawDistance (x FOV scale); while it draws, the children linked to it are hidden.
static bool A2IsOwnedByLODActor(const UPrimitiveComponent* Parent, const ALODActor* L) { return Parent && Parent->GetOwner() == L; }
static void A2HLODCensus(const TArray<FString>& Args)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	FLevelEditorViewportClient* Cam = nullptr;
	for (FLevelEditorViewportClient* VC : GEditor->GetLevelViewportClients()) { if (VC->IsPerspective()) { Cam = VC; break; } }
	if (!Cam) { return; }
	const FVector CamLoc = Cam->GetViewLocation();
	const int32 MaxN = Args.Num() ? FCString::Atoi(*Args[0]) : 8;
	TArray<ALODActor*> All;
	TMap<FString, int32> UnlinkedKinds;
	int32 Total = 0, ProxyNoMesh = 0, Rendered = 0, LinkedOwn = 0, LinkedOther = 0, Unlinked = 0, BothDrawn = 0, ProxyNear = 0;
	auto ProxyDist = [&CamLoc](const ALODActor* L) { const UStaticMeshComponent* PC = L->GetStaticMeshComponent(); return PC ? FMath::Sqrt(PC->Bounds.GetBox().ComputeSquaredDistanceToPoint(CamLoc)) : 1e30; };
	for (TActorIterator<ALODActor> It(World); It; ++It)
	{
		ALODActor* L = *It; All.Add(L); ++Total;
		UStaticMeshComponent* PC = L->GetStaticMeshComponent();
		if (!PC || !PC->GetStaticMesh()) { ++ProxyNoMesh; continue; }
		const bool bProxyDraws = PC->SceneProxy && ProxyDist(L) >= PC->MinDrawDistance;
		for (AActor* Sub : L->SubActors)
		{
			if (!Sub) { continue; }
			TInlineComponentArray<UPrimitiveComponent*> Prims(Sub);
			for (UPrimitiveComponent* P : Prims)
			{
				if (!P->SceneProxy || !P->IsVisible()) { continue; }
				++Rendered;
				UPrimitiveComponent* Par = P->GetLODParentPrimitive();
				if (A2IsOwnedByLODActor(Par, L)) { ++LinkedOwn; }
				else if (Par) { ++LinkedOther; }
				else { ++Unlinked; if (bProxyDraws) { ++BothDrawn; } UnlinkedKinds.FindOrAdd(FString::Printf(TEXT("%s on %s (created by %s)"), *P->GetClass()->GetName(), *Sub->GetClass()->GetName(), *UEnum::GetValueAsString(P->CreationMethod)))++; }
			}
		}
		if (PC->SceneProxy && PC->MinDrawDistance <= 0.f) { ++ProxyNear; }
	}
	UE_LOG(LogA2Proxy, Display, TEXT("hlod total=%d proxyWithoutMesh=%d renderedChildPrims=%d linkedToOwnLODActor=%d linkedElsewhere=%d unlinked=%d unlinkedDrawnWithProxyNow=%d proxiesWithMinDraw0=%d cam=%s fov=%.1f"),
		Total, ProxyNoMesh, Rendered, LinkedOwn, LinkedOther, Unlinked, BothDrawn, ProxyNear, *CamLoc.ToCompactString(), Cam->ViewFOV);
	UnlinkedKinds.ValueSort(TGreater<int32>());
	for (const auto& K : UnlinkedKinds) { UE_LOG(LogA2Proxy, Display, TEXT("hlod unlinked %d x %s"), K.Value, *K.Key); }
	All.Sort([&ProxyDist](const ALODActor& A, const ALODActor& B) { return ProxyDist(&A) < ProxyDist(&B); });
	for (int32 i = 0; i < FMath::Min(MaxN, All.Num()); ++i)
	{
		ALODActor* L = All[i];
		UStaticMeshComponent* PC = L->GetStaticMeshComponent();
		const float Dist = ProxyDist(L);
		const bool bProxyDraws = PC && PC->SceneProxy && Dist >= PC->MinDrawDistance;
		int32 Subs = 0, SubPrims = 0, SubLinked = 0, SubUnlinked = 0, SubOther = 0;
		for (AActor* Sub : L->SubActors)
		{
			if (!Sub) { continue; } ++Subs;
			TInlineComponentArray<UPrimitiveComponent*> Prims(Sub);
			for (UPrimitiveComponent* P : Prims)
			{
				if (!P->SceneProxy || !P->IsVisible()) { continue; }
				++SubPrims; UPrimitiveComponent* Par = P->GetLODParentPrimitive();
				if (A2IsOwnedByLODActor(Par, L)) { ++SubLinked; } else if (Par) { ++SubOther; } else { ++SubUnlinked; }
			}
		}
		UE_LOG(LogA2Proxy, Display, TEXT("hlod %s level=%s dist=%.0f LODDrawDistance=%.0f proxy[mesh=%s sceneProxy=%d minDraw=%.0f ISMs=%d drawsNow=%d] subActors=%d renderedPrims=%d linked=%d linkedElsewhere=%d unlinked=%d => children %s"),
			*L->GetName(), *L->GetLevel()->GetOuter()->GetName(), Dist, L->GetLODDrawDistance(),
			PC && PC->GetStaticMesh() ? *PC->GetStaticMesh()->GetName() : TEXT("none"), PC ? (int32)(PC->SceneProxy != nullptr) : -1, PC ? PC->MinDrawDistance : -1.f,
			L->GetInstancedStaticMeshComponents().Num(), (int32)bProxyDraws, Subs, SubPrims, SubLinked, SubOther, SubUnlinked,
			bProxyDraws ? (SubUnlinked ? TEXT("PARTLY DRAWN WITH PROXY") : TEXT("hidden (proxy only)")) : TEXT("drawn (proxy hidden)"));
	}
}

// A2 HLOD v3: why do some proxies stand alone? Classify each LODActor's children and list streaming levels.
static void A2HLODLevels(const TArray<FString>& Args)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	int32 NLoaded = 0, NVisible = 0;
	for (ULevelStreaming* LS : World->GetStreamingLevels())
	{
		if (!LS) { continue; }
		const bool bLoaded = LS->GetLoadedLevel() != nullptr, bVis = LS->GetLoadedLevel() && LS->GetLoadedLevel()->bIsVisible;
		NLoaded += bLoaded; NVisible += bVis;
		if (!bVis || Args.Num()) { UE_LOG(LogA2Proxy, Display, TEXT("hlodlv stream %s class=%s loaded=%d visible=%d visInEditor=%d"), *LS->GetWorldAssetPackageName(), *LS->GetClass()->GetName(), bLoaded, bVis, (int32)LS->GetShouldBeVisibleInEditor()); }
	}
	UE_LOG(LogA2Proxy, Display, TEXT("hlodlv streaming levels=%d loaded=%d visible=%d worldLevels=%d"), World->GetStreamingLevels().Num(), NLoaded, NVisible, World->GetLevels().Num());
	int32 ProxyOnly = 0, Partial = 0, Full = 0;
	TMap<FString, int32> Reasons, ProxyOnlyByLevel;
	for (TActorIterator<ALODActor> It(World); It; ++It)
	{
		ALODActor* L = *It; UStaticMeshComponent* PC = L->GetStaticMeshComponent();
		if (!PC || !PC->SceneProxy) { continue; }
		int32 Kids = 0, KidsRendered = 0;
		for (const TObjectPtr<AActor>& SubPtr : L->SubActors)
		{
			++Kids;
			AActor* Sub = SubPtr.Get();
			FString Why;
			if (!Sub) { Why = TEXT("null subactor"); }
			else if (Cast<ALODActor>(Sub)) { ++KidsRendered; continue; }
			else if (!Sub->GetLevel() || !Sub->GetLevel()->bIsVisible) { Why = TEXT("subactor level hidden"); }
			else if (Sub->IsHidden()) { Why = TEXT("actor bHidden"); }
			else if (Sub->IsTemporarilyHiddenInEditor() || Sub->IsHiddenEd()) { Why = TEXT("hidden in editor"); }
			else
			{
				TInlineComponentArray<UPrimitiveComponent*> Prims(Sub);
				int32 R = 0; FString W;
				for (UPrimitiveComponent* P : Prims)
				{
					if (P->SceneProxy) { ++R; continue; }
					const UStaticMeshComponent* SM = Cast<UStaticMeshComponent>(P);
					W = !P->IsRegistered() ? TEXT("prim unregistered") : !P->IsVisible() ? TEXT("prim not visible") : (SM && !SM->GetStaticMesh()) ? TEXT("SMC without mesh") : FString::Printf(TEXT("no scene proxy (%s)"), *P->GetClass()->GetName());
				}
				if (R) { ++KidsRendered; continue; }
				Why = Prims.Num() ? W : FString::Printf(TEXT("no primitives (%s)"), *Sub->GetClass()->GetName());
			}
			Reasons.FindOrAdd(Why)++;
		}
		if (Kids && !KidsRendered) { ++ProxyOnly; ProxyOnlyByLevel.FindOrAdd(L->GetLevel()->GetOuter()->GetName())++; }
		else if (KidsRendered < Kids) { ++Partial; } else { ++Full; }
	}
	UE_LOG(LogA2Proxy, Display, TEXT("hlodlv LODActors with proxy: childrenAllRendered=%d partial=%d proxyOnly=%d"), Full, Partial, ProxyOnly);
	Reasons.ValueSort(TGreater<int32>());
	for (const auto& R : Reasons) { UE_LOG(LogA2Proxy, Display, TEXT("hlodlv unrendered child %d x %s"), R.Value, *R.Key); }
	ProxyOnlyByLevel.ValueSort(TGreater<int32>());
	for (const auto& R : ProxyOnlyByLevel) { UE_LOG(LogA2Proxy, Display, TEXT("hlodlv proxyOnly level %s: %d LODActor(s)"), *R.Key, R.Value); }
}
static FAutoConsoleCommand GA2HLODLevelsCmd(TEXT("a2.HLODLevels"), TEXT("a2.HLODLevels [all]: streaming levels and why LODActor children do not render."), FConsoleCommandWithArgsDelegate::CreateStatic(&A2HLODLevels));

// Stock UpdateSubActorLODParents again (editor links only at LODActor registration; later-created components stay unlinked).
static void A2HLODRelink()
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	int32 Before = 0, After = 0;
	for (TActorIterator<ALODActor> It(World); It; ++It)
	{
		ALODActor* L = *It;
		auto CountUnlinked = [L]() { int32 N = 0; for (AActor* Sub : L->SubActors) { if (!Sub) { continue; } TInlineComponentArray<UPrimitiveComponent*> Prims(Sub); for (UPrimitiveComponent* P : Prims) { N += P->GetLODParentPrimitive() == nullptr; } } return N; };
		Before += CountUnlinked();
		L->UpdateSubActorLODParents(); // stock, public
		After += CountUnlinked();
	}
	UE_LOG(LogA2Proxy, Display, TEXT("hlod relink: unlinked child prims %d -> %d (remaining are excluded from HLOD generation, as in shipping)"), Before, After);
}
static FAutoConsoleCommand GA2HLODRelinkCmd(TEXT("a2.HLODRelink"), TEXT("Re-run the stock LODActor sub-actor linking."), FConsoleCommandDelegate::CreateStatic(&A2HLODRelink));

// Viewer aid: make every loaded-but-hidden streaming level visible (toggle back with a2.ShowAllSublevels 0).
static void A2ShowAllSublevels(const TArray<FString>& Args)
{
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!World) { return; }
	const bool bShow = Args.Num() == 0 || FCString::Atoi(*Args[0]) != 0;
	int32 N = 0;
	for (ULevelStreaming* LS : World->GetStreamingLevels())
	{
		if (!LS || LS->GetShouldBeVisibleInEditor() == bShow) { continue; }
		LS->SetShouldBeVisibleInEditor(bShow); ++N;
	}
	World->FlushLevelStreaming();
	UE_LOG(LogA2Proxy, Display, TEXT("a2 sublevels: %d streaming level(s) set visibleInEditor=%d"), N, (int32)bShow);
	A2HLODRelink();
}
static FAutoConsoleCommand GA2ShowAllSublevelsCmd(TEXT("a2.ShowAllSublevels"), TEXT("a2.ShowAllSublevels [0|1]"), FConsoleCommandWithArgsDelegate::CreateStatic(&A2ShowAllSublevels));
static TAutoConsoleVariable<int32> CVarA2HLODRelink(TEXT("a2.HLOD.Relink"), 1, TEXT("A2 viewer: on map open, re-run the stock LODActor sub-actor linking (1 = on)."));

// -A2Cmds="cmd1|cmd2|..." : after the map is open and shaders are compiled, run one command every 3 seconds.
static void A2StartDeferredCmds()
{
	FString Cmds;
	if (!FParse::Value(FCommandLine::Get(), TEXT("-A2Cmds="), Cmds, false)) { return; }
	TSharedRef<TArray<FString>> List = MakeShared<TArray<FString>>();
	Cmds.TrimQuotes().ParseIntoArray(*List, TEXT("|"));
	TSharedRef<int32> Index = MakeShared<int32>(0);
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([List, Index](float) -> bool
	{
		if (GShaderCompilingManager && GShaderCompilingManager->IsCompiling()) { return true; }
		if (*Index >= List->Num()) { UE_LOG(LogA2Proxy, Display, TEXT("A2Cmds done")); return false; }
		const FString& C = (*List)[(*Index)++];
		UE_LOG(LogA2Proxy, Display, TEXT("A2Cmds: %s"), *C);
		if (GEditor) { GEditor->Exec(GEditor->GetEditorWorldContext().World(), *C); }
		return true;
	}), 3.0f);
}

void A2ProxyMaterials_Register()
{
	FEditorDelegates::OnMapOpened.AddLambda([](const FString&, bool)
	{
		A2LoadLevelInstances(GEditor ? GEditor->GetEditorWorldContext().World() : nullptr);
		if (CVarA2HLODRelink.GetValueOnGameThread() != 0) { A2HLODRelink(); }
		const int32 Auto = CVarA2ProxyAuto.GetValueOnGameThread();
		if (Auto == 1) { A2Proxy::Run(FString()); }
		else if (Auto >= 2) { A2Proxy::Run(FString(), /*bFallbackOnly*/ true); }
		A2StartDeferredCmds();
	});
}
