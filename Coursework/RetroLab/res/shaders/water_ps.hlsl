// Water pixel shader

TextureCube skyboxTexture : register(t0);
SamplerState skyboxSampler : register(s0);

Texture2D shadowMapTexture : register(t1);
SamplerState shadowMapSampler : register(s1);

cbuffer LightBuffer : register(b0)
{
    float4 ambientColors[2];
    float4 diffuseColors[2];
    float4 lightDirections[2];
}

cbuffer CameraBuffer : register(b1)
{
    float3 cameraPosition;
    float padding;
};

struct InputType
{
    float4 position : SV_Position;
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float4 lightViewPos : TEXCOORD1;
};

float3 getDirectionalColor(const float3 normal, const int lightIndex)
{
    float3 lightDirection = lightDirections[lightIndex].xyz;
    float intensity = dot(normal, normalize(-lightDirection));
    return diffuseColors[lightIndex].xyz * intensity + ambientColors[lightIndex].xyz;
}

float3 getReflectedColor(const float3 normal, const float3 position)
{
    const float3 incidentRay = normalize(position - cameraPosition);
    const float3 reflectedDirection = normalize(reflect(incidentRay, normalize(normal)));
    return skyboxTexture.Sample(skyboxSampler, reflectedDirection).xyz;
}

float4 main(InputType input) : SV_TARGET
{
    float4 finalColor = float4(0, 0, 0, 0);
    for (int lightIndex = 0; lightIndex < 2; ++lightIndex)
    {
        float3 directionalColor = getDirectionalColor(input.normal, lightIndex);
        float3 reflectedColor = getReflectedColor(input.normal, input.worldPosition.xyz);
    
        finalColor += float4(directionalColor * reflectedColor, 1);
    }
    
    return saturate(finalColor);
}