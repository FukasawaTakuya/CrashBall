// シャドウマップ
Texture2D<float> ShadowMap : register(t1);

float CalcShadow(float4 lightPosition, SamplerState Sampler)
{
    // xyは-1~1の座標、zが光源視点の深度
    float3 lightcoord = lightPosition.xyz / lightPosition.w;
    
    // シャドウマップのuv
    float2 shadowUV;
    shadowUV.x = lightcoord.x * 0.5f + 0.5f;
    shadowUV.y = -lightcoord.y * 0.5f + 0.5f;
    
    // シャドウマップの深度
    float shadowDepth = ShadowMap.Sample(Sampler, shadowUV).r;

    // 調整値
    float bias = 0.0003f;
    // 影
    float shadow;
    shadow = lightcoord.z - bias > shadowDepth ? 0.6f : 1.0f;
    
    // UV範囲内チェック
    shadow = shadowUV.x <= 1.0f ? shadow : 1.0f;
    shadow = shadowUV.x >= 0.0f ? shadow : 1.0f;
    shadow = shadowUV.y <= 1.0f ? shadow : 1.0f;
    shadow = shadowUV.y >= 0.0f ? shadow : 1.0f;

    return shadow;
}