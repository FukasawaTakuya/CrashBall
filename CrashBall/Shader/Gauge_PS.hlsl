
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
    float pixelAmount[4];
    float4 gameColor[4];
}

float4 main(PSInput pin) : SV_Target0
{
    float4 pout = Texture.Sample(TextureSampler, pin.texCoord) * pin.color;
    
    pout = float4(1, 0, 0, 1) * pout.a;
    return pout;
}
