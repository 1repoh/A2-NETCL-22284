// @reconstructed
// NOTE: Done: ctor (0x14535fa80) and all 7 UFUNCTIONs (impls 0x145370b70/b80/ba0, 0x145379120/130/150/170).
// NOTE: Shipping getters/setters index the arrays by enum value without bounds checks; kept as plain indexing.
#include "UA2CosmeticLoadout.h"

// ctor 0x14535fa80: default constructor.
UA2CosmeticLoadout::UA2CosmeticLoadout()
{
	MaterialVec4Params.Init(FVector4f(0.f, 0.f, 0.f, 1.f), 4);
	MaterialVec2Params.SetNum(2);
	MaterialScalarParams.SetNumZeroed(4);
	MaterialVec4Params[0] = FVector4f(1.f, 1.f, 1.f, 1.f);
	MaterialVec4Params[1] = FVector4f(0.3f, 0.3f, 0.3f, 0.f);
	MaterialVec4Params[2] = FVector4f(0.75f, 0.75f, 0.75f, 0.f);
	MaterialVec4Params[3] = FVector4f(0.5f, 0.5f, 0.5f, 0.f);
	MaterialVec2Params[0] = FVector2D::ZeroVector;
	MaterialVec2Params[1] = FVector2D::ZeroVector;
	MaterialScalarParams[0] = 0.f;
	MaterialScalarParams[1] = 0.f;
	MaterialScalarParams[2] = 0.f;
	MaterialScalarParams[3] = 0.f;
}

// native thunk 0x1452dee40
// impl 0x145370b70
float UA2CosmeticLoadout::GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam InParamName) const
{
	return MaterialScalarParams[(uint8)InParamName];
}

// native thunk 0x1452deed0
// impl 0x145370b80
FVector2D UA2CosmeticLoadout::GetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param InParamName) const
{
	return MaterialVec2Params[(uint8)InParamName];
}

// native thunk 0x1452def70
// impl 0x145370ba0
FVector4f UA2CosmeticLoadout::GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param InParamName) const
{
	return MaterialVec4Params[(uint8)InParamName];
}

// native thunk 0x1452df440
// impl 0x145379120
void UA2CosmeticLoadout::SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam InParamName, float InScalarParam)
{
	MaterialScalarParams[(uint8)InParamName] = InScalarParam;
}

// native thunk 0x1452df510
// impl 0x145379130
void UA2CosmeticLoadout::SetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param InParamName, const FVector2D& InVectorParam)
{
	MaterialVec2Params[(uint8)InParamName] = InVectorParam;
}

// native thunk 0x1452df5f0
// impl 0x145379150
void UA2CosmeticLoadout::SetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param InParamName, const FVector4f& InVectorParam)
{
	MaterialVec4Params[(uint8)InParamName] = InVectorParam;
}

// native thunk 0x1452df6d0
// impl 0x145379170
void UA2CosmeticLoadout::SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param InParamName, const FLinearColor& InLinearColorParam)
{
	MaterialVec4Params[(uint8)InParamName] = FVector4f(InLinearColorParam.R, InLinearColorParam.G, InLinearColorParam.B, InLinearColorParam.A);
}
