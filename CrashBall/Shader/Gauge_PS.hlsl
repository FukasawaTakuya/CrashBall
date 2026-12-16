
Texture2D<float4> Texture : register(t0);
sampler TextureSampler : register(s0);

struct PSInput
{
    float4 color : COLOR0;
    float2 texCoord : TEXCOORD0;
};

// ゲージ用の定数バッファ
cbuffer GaugeCBuffer : register(b1)
{
    float4 gaugeThreshold;
    float4 gameColor[4];
}

float4 main(PSInput pin) : SV_Target0
{
    float4 pout = Texture.Sample(TextureSampler, pin.texCoord) * pin.color;
    
    int colorIndex = 0;
    
    colorIndex += step(gaugeThreshold[0], pin.texCoord.x);
    colorIndex += step(gaugeThreshold[1], pin.texCoord.x);
    colorIndex += step(gaugeThreshold[2], pin.texCoord.x);
    
    pout = gameColor[colorIndex] * pout;
    return pout;
}
