// Water pixel shader

TextureCube skyboxTexture : register(t0);
SamplerState skyboxSampler : register(s0);

Texture2D shadowMapTexture : register(t1);
SamplerState shadowMapSampler : register(s1);

cbuffer DirectionalLightBuffer : register(b0)
{
    float4 ambientColor;
    float4 diffuseColor;
    float4 lightDirection;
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

bool hasDepthData(float2 uv)
{
    if (uv.x < 0.f || uv.x > 1.f || uv.y < 0.f || uv.y > 1.f)
    {
        return false;
    }
    return true;
}

bool isInShadow(Texture2D sMap, float2 uv, float4 lightViewPosition, float bias)
{
    // Sample the shadow map (get depth of geometry)
    float depthValue = sMap.Sample(shadowMapSampler, uv).r;
    // Calculate the depth from the light.
    float lightDepthValue = lightViewPosition.z / lightViewPosition.w;
    lightDepthValue -= bias;

    // Compare the depth of the shadow map value and the depth of the light to determine whether to shadow or to light this pixel.
    if (lightDepthValue < depthValue)
    {
        return false;
    }
    return true;
}

float2 getProjectiveCoords(float4 lightViewPosition)
{
    // Calculate the projected texture coordinates.
    float2 projTex = lightViewPosition.xy / lightViewPosition.w;
    projTex *= float2(0.5, -0.5);
    projTex += float2(0.5f, 0.5f);
    return projTex;
}

float3 getDirectionalColor(const float3 normal)
{
    float intensity = dot(normal, normalize(-lightDirection.xyz));
    return diffuseColor.xyz * intensity + ambientColor.xyz;
}

float3 getReflectedColor(const float3 normal, const float3 position)
{
    const float3 incidentRay = normalize(position - cameraPosition);
    const float3 reflectedDirection = normalize(reflect(incidentRay, normalize(normal)));
    return skyboxTexture.Sample(skyboxSampler, reflectedDirection).xyz;
}

float4 main(InputType input) : SV_TARGET
{
    float3 directionalColor = getDirectionalColor(input.normal);
    float3 reflectedColor = getReflectedColor(input.normal, input.worldPosition.xyz);
    
    float4 finalColor = float4(directionalColor * reflectedColor, 1);
    
    return saturate(finalColor);
}