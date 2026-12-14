
float CalcToon(float3 lightDirection, float3 normal)
{
    float NdotL = dot(-lightDirection, normal);
    
    return lerp(0.6f, 1.0f, step(-0.0003f, NdotL));
}