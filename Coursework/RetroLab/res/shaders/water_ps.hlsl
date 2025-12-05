// Water pixel shader

static const float4 WATER_COLOR = float4(0.498f, 0.803, 1.0f, 1.0f);

TextureCube skyboxTexture0 : register(t0);
SamplerState skyboxSampler0 : register(s0);

cbuffer DirectionalLightBuffer : register(b0)
{
    float4 directionalAmbient[2];
    float4 directionalDiffuse[2];
    float4 directionalDirection[2];
}

cbuffer CameraBuffer : register(b1)
{
    float3 cameraPosition;
    float padding;
};

float4 calculateDirectionalLighting(const float3 normal, const int lightIndex)
{
    float3 lightDirection = directionalDirection[lightIndex].xyz;
    float intensity = dot(normal, normalize(-lightDirection));
    float4 color = directionalDiffuse[lightIndex] * intensity + directionalAmbient[lightIndex];
    return color;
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
    const float3 incidentRay = normalize(position - cameraPosition);
    const float3 reflectedDirection = normalize(reflect(incidentRay, normalize(normal)));
    return skyboxTexture0.Sample(skyboxSampler0, reflectedDirection);
}

float4 main(InputType input) : SV_TARGET
{
    float4 litColor;
    for (int l = 0; l < 2; ++l)
    {
        litColor += calculateDirectionalLighting(input.normal, l);
    }
    float4 reflectedColor = getReflectedColor(input.normal, input.worldPosition.xyz);
    return litColor * WATER_COLOR + reflectedColor;
}