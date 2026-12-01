#include "CalcPaint.hlsli"

// 許容距離
static const float toleranceSqrt = 0.01f * 0.01f;

// 塗装テクスチャ
Texture2D<uint2> PaintTexture : register(t0);

// 出力
struct CSOutput
{
    uint pixelCount;
};

// 合計計算結果格納先
RWStructuredBuffer<CSOutput> outPutPaintArea : register(u0);

// 計算結果格納先
groupshared uint s_count[TEAM_NUM];

[numthreads(32, 32, 1)]
void main(uint3 DTid : SV_DispatchThreadID, uint gi : SV_GroupIndex)
{
    // 初期化
    if (gi < TEAM_NUM)
        s_count[gi] = 0;
    
    GroupMemoryBarrierWithGroupSync();
    
    // 色の判定
    uint2 stamp = PaintTexture.Load(int3(DTid.xy, 0));
    int id = stamp.x + step(stamp.y, 1) * TEAM_NUM;
    
    // グループ内のピクセル数の合算
    if (id < TEAM_NUM)
        InterlockedAdd(s_count[id], 1);
    
    GroupMemoryBarrierWithGroupSync();

    // ピクセル数の合算
    if (gi < TEAM_NUM)
        InterlockedAdd(outPutPaintArea[gi].pixelCount, s_count[gi]);
}