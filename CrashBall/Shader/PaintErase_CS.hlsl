#include "CalcPaint.hlsli"

RWTexture2D<uint2> PaintTexture : register(u1); // ペイント時間テクスチャ

RWStructuredBuffer<uint> PartialCount : register(u2);   // 一部消去ビンカウント用

// 消去用定数バッファ
cbuffer EraseInfo : register(b1)
{
    uint EraseBin;   // 消去対象ビン
    uint PartialNum; // 一部消去ピクセル数
    int pad[2];
}

[numthreads(32, 32, 1)]
void main( uint3 DTid : SV_DispatchThreadID )
{   
    uint2 stamp = PaintTexture[DTid.xy];
    
    if(stamp.y > 0)
    {
        uint bin = CalcBin(stamp);
        bool erase = false;
        
        // ビンが消去ビンより古ければ消去
        if (bin > EraseBin && EraseBin > stamp.x * BIN_NUM)
        {
            erase = true;
        }
        // ビンが消去ビンと同じなら一部消去
        else if (bin == EraseBin)
        {
            uint old;
            InterlockedAdd(PartialCount[0], 1, old);
            erase = (old < PartialNum);
        }
        
        // 消去
        if(erase)
        {
            PaintTexture[DTid.xy] = uint2(0, 0);
        }
    }
}