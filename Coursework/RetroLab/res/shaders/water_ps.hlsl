// Water pixel shader

TextureCube skyboxTexture0 : register(t0);
SamplerState skyboxSampler0 : register(s0);

cbuffer DirectionalLightBuffer : register(b0)
{
    float4 directionalAmbient;
    float4 directionalDiffuse;
    float4 directionalDirection;
}

cbuffer CameraBuffer : register(b1)
{
    float3 cameraPosition;
    float padding;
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
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
};

float4 getReflectedColor(const float3 normal, const float3 position)
{
    const float3 viewDirection = normalize(cameraPosition - position);
    const float3 reflectedDirection = normalize(reflect(-viewDirection, normal));
    return skyboxTexture0.Sample(skyboxSampler0, reflectedDirection);
}

float4 main(InputType input) : SV_TARGET
{
    float4 color = calculateDirectionalLighting(input.normal) * float4(0.498f, 0.803, 1.0f, 1.0f);
    float4 reflectedColor = getReflectedColor(input.normal, input.worldPosition);
    return lerp(color, reflectedColor, 0.1f);
}