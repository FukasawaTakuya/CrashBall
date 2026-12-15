#include "Basic.hlsli"
#include "ToonCommon.hlsli"
#include "ShadowCommon.hlsli"
#include "Silhouette.hlsli"

// 塗装テクスチャ
Texture2D<uint2> PaintTexture : register(t2);

// ペイント色
cbuffer Colors : register(b2)
{
    float4 gameColor[4];
    float Size;
};

float4 main(PSInput pin) : SV_TARGET
{
    // ベースカラー
    float4 pout = CalcDiffuse(pin.Texcoord);
    
    int2 uv = pin.Texcoord * Size;
    
    // IDとペイント時刻
    uint2 stamp = PaintTexture.Load(int3(uv, 0));
    
    // ペイントカラー
    float4 paint = gameColor[stamp.x];
    
    // 時刻が0より大きいならペイント
    paint *= step(1, stamp.y);
    
    // ペイント色の合成
    pout.r = paint.r + pout.r * (1 - paint.a);
    pout.g = paint.g + pout.g * (1 - paint.a);
    pout.b = paint.b + pout.b * (1 - paint.a);
    pout.a = paint.a + pout.a * (1 - paint.a);
    
    float toon   = CalcToon(normalize(LightDirection.xyz), pin.Normal);
    float shadow = CalcShadow(pin.LightPosition, Sampler);
    pout.xyz *= min(shadow, toon);
    
    pout = CalcSilhouette(pout, pin.Position.xyz, Sampler);
    return pout;
}