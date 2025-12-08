// Post process pixel shader

Texture2D texture0 : register(t0);
SamplerState samplerState0 : register(s0);

cbuffer fogBuffer : register(b0)
{
    float4 fogColor;
    float3 fogParameters;
    float1 padding;
}

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
};

float4 main(InputType input) : SV_TARGET
{
    float4 sampledColor = texture0.Sample(samplerState0, input.tex);
    
    float fogFactor = saturate((fogParameters.y - sampledColor.a) / (fogParameters.y - fogParameters.x));
    float4 finalColor = lerp(lerp(sampledColor, fogColor, fogParameters.z), sampledColor, fogFactor);
    
    return finalColor;
}