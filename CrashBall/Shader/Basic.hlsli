
struct VSInput
{
    float3 Position : POSITION;
    float3 Normal   : NORMAL;
    float2 Texcoord : TEXCOORD;
};

struct VSOutput
{
    float4 Position     : SV_Position;
    float3 Normal       : NORMAL;
    float2 Texcoord     : TEXCOORD;
    float4 LightPosition : TEXCOORD2;
};

struct PSInput
{
    float4 Position     : SV_Position;
    float3 Normal       : NORMAL;
    float2 Texcoord     : TEXCOORD;
    float4 LightPosition : TEXCOORD2;
};

// マテリアル情報
cbuffer ConstBuffer : register(b0)
{
    float4 BaseColor; // 使用色
    float4 TextureIndex; // 使用テクスチャインデックス
    float4 LightDirection; // ライト方向
    float4 DiffuseColor; // ディヒューズ色
}

// モデルのテクスチャ
Texture2D Texture : register(t0);

// サンプラー
SamplerState Sampler : register(s0);

float4 CalcDiffuse(float2 texcoord)
{
    // テクスチャを使うか
    float useTex = step(0, TextureIndex.x);
    
    // ベースカラー
    float4 diffuse
    = (Texture.Sample(Sampler, texcoord) + (1 - useTex))
    + BaseColor;
    
    // ディヒューズ色を適用
    diffuse *= DiffuseColor;
    
    return diffuse;
}
