// Basic pixel shader

static const float GAMMA_CORRECTION = 1.6;

Texture2D mountainTexture0 : register(t0);
SamplerState sampler0 : register(s0);

Texture2D shadowMapTexture0 : register(t1);
SamplerState shadowMapSampler0 : register(s1);

cbuffer DirectionalLightBuffer : register(b0)
{
    float4 ambientColor;
    float4 diffuseColor;
    float4 lightDirection;
}

float3 getDirectionalColor(const float3 normal)
{
    float intensity = dot(normal, normalize(-lightDirection.xyz));
    return diffuseColor.xyz * intensity + ambientColor.xyz;
}

struct InputType
{
    float4 position : SV_Position;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
};

float4 main(InputType input) : SV_TARGET
{
    float3 directionalColor = getDirectionalColor(input.normal);
    float4 textureColor = mountainTexture0.Sample(sampler0, input.tex);
    float4 litColor = float4(directionalColor, 1) * textureColor;
    
    float4 finalColor = pow(litColor, GAMMA_CORRECTION);
    
    return finalColor;
}