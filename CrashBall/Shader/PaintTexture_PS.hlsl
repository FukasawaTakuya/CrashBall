
Texture2D<float4> Texture : register(t0);
sampler TextureSampler : register(s0);

struct PSInput
{
    float4 color : COLOR0;
    float2 texCoord : TEXCOORD0;
};

struct PSOutPut
{
    uint2 stamp;
};

// ペイント用情報
cbuffer PaintInfo : register(b2)
{
    uint id;
    uint time;
}

uint2 main(PSInput pin) : SV_Target0
{
    PSOutPut pout;
    float4 color = Texture.Sample(TextureSampler, pin.texCoord) * pin.color;
    
    // aの値が0.1以下なら処理を終了する
    if (color.a <= 0.1f)
    {
        discard;
    }
        
    pout.stamp.y = time * pin.color.a;
    pout.stamp.x = id * pin.color.a;
    return pout.stamp;
}
