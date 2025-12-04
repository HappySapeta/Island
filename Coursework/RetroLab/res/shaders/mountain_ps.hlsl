// Basic pixel shader

Texture2D mountainTexture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer DirectionalLightBuffer : register(b0)
{
    float4 directionalAmbient;
    float4 directionalDiffuse;
    float4 directionalDirection;
};

float4 calculateDirectionalLighting(const float3 normal)
{
    float3 lightDirection = directionalDirection.xyz;
    float intensity = dot(normal, normalize(-lightDirection));
    float4 color = directionalDiffuse * intensity + directionalAmbient;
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
    float4 textureColor = mountainTexture0.Sample(sampler0, input.tex);
    float4 lightColor = calculateDirectionalLighting(input.normal);
    return lightColor * textureColor;
}