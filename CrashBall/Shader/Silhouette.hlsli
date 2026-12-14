// マスク
Texture2D Mask : register(t3);

// 深度情報
Texture2D Depth : register(t4);

// シルエット用の定数バッファ
cbuffer SilhousetteCBuffer : register(b1)
{
    float2 MaskSize;
}

float4 CalcSilhousette(float4 color, float3 position, SamplerState Sampler)
{
    // マスクUV
    float2 maskUV = position.xy / MaskSize;
    
    // 深度
    float maskDepth = Depth.Sample(Sampler, maskUV);
    float4 mask = Mask.Sample(Sampler, maskUV);
    
    // 1ならマスクをかける
    float depthCheck = 1 - step(maskDepth, position.z);
    float maskCheck = step(1e-8f, mask.a);
    
    float isMask = maskCheck * depthCheck;
    
    return lerp(color, float4(0.5, 0.5, 0.5, 1.0f), isMask);
}