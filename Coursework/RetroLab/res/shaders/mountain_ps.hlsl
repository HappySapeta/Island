// Basic pixel shader

static const float GAMMA_CORRECTION = 1.6;

Texture2D mountainTexture0 : register(t0);
SamplerState sampler0 : register(s0);

Texture2D shadowMapTexture0 : register(t1);
SamplerState shadowMapSampler0 : register(s1);

cbuffer DirectionalLightBuffer : register(b0)
{
    float4 directionalAmbient[2];
    float4 directionalDiffuse[2];
    float4 directionalDirection[2];
};

float4 calculateDirectionalLighting(const float3 normal, const int lightIndex)
{
    float3 lightDirection = directionalDirection[lightIndex].xyz;
    float intensity = dot(normal, normalize(-lightDirection));
    float4 color = directionalDiffuse[lightIndex] * intensity + directionalAmbient[lightIndex];
    return saturate(color);
}

struct InputType
{
    float4 position : SV_Position;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
};

float4 main(InputType input) : SV_TARGET
{
    float4 litColor;
    for (int l = 0; l < 2; ++l)
    {
        litColor += calculateDirectionalLighting(input.normal, l);
    }
    
    float4 textureColor = mountainTexture0.Sample(sampler0, input.tex);
    
    float4 gammaAdjustedColor = pow(litColor * textureColor, GAMMA_CORRECTION);
    return gammaAdjustedColor;
}