// 深度情報
Texture2D Depth : register(t4);

// シルエット用の定数バッファ
cbuffer SilhousetteCBuffer : register(b1)
{
    float2 MaskSize;
}

float4 CalcSilhouette(float4 color, float3 position, SamplerState Sampler)
{
    // マスクUV
    float2 depthUV = position.xy / MaskSize;
    
    // 深度
    float maskDepth = Depth.Sample(Sampler, depthUV);
    
    // 深度がマスク対象より前に描画されているか
    float depthCheck = 1 - step(maskDepth, position.z);
    // 対象ピクセルに描画されているか
    float maskCheck = step(floor(maskDepth), 0.9f);
    
    // 1ならマスクをかける
    float isMask = maskCheck * depthCheck;
        
    return lerp(color, float4(0.5, 0.5, 0.5, 1.0f), isMask);
}