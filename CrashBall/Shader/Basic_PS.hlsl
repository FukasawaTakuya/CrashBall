#include "Basic.hlsli"
#include "ToonCommon.hlsli"
#include "ShadowCommon.hlsli"
#include "Silhouette.hlsli"

float4 main(PSInput pin) : SV_TARGET
{    
    float4 pout = CalcDiffuse(pin.Texcoord);
    
    float toon = CalcToon(normalize(LightDirection.xyz), pin.Normal);
    float shadow = CalcShadow(pin.LightPosition, Sampler);
    
    pout.xyz *= min(shadow, toon);
    
    pout = CalcSilhousette(pout, pin.Position.xyz, Sampler);
       
    return pout;
}