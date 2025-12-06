// Water pixel shader

static const float4 WATER_COLOR = float4(0.498f, 0.803, 1.0f, 1.0f);

TextureCube skyboxTexture : register(t0);
SamplerState skyboxSampler : register(s0);

Texture2D shadowMapTexture : register(t1);
SamplerState shadowMapSampler : register(s1);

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

struct InputType
{
    float4 position : SV_Position;
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float4 lightViewPos : TEXCOORD1;
};

// Calculate lighting intensity based on direction and normal. Combine with light colour.
float4 calculateLighting(float3 lightDirection, float3 normal, float4 diffuse)
{
    float intensity = saturate(dot(normal, lightDirection));
    float4 colour = saturate(diffuse * intensity);
    return colour;
}

// Is the gemoetry in our shadow map
bool hasDepthData(const float2 uv)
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

float4 calculateDirectionalLighting(const float3 normal, const float4 lightViewPos, const int lightIndex)
{
    float2 pTexCoord = getProjectiveCoords(lightViewPos);
    if (hasDepthData(pTexCoord))
    {
        if (isInShadow(shadowMapTexture, pTexCoord, lightViewPos, 0.1f))
        {
            return directionalAmbient[lightIndex];
        }
    }
    
    float3 lightDirection = directionalDirection[lightIndex].xyz;
    float intensity = dot(normal, normalize(-lightDirection));
    float4 color = directionalDiffuse[lightIndex] * intensity;
    return color;
}

float4 getReflectedColor(const float3 normal, const float3 position)
{
    const float3 incidentRay = normalize(position - cameraPosition);
    const float3 reflectedDirection = normalize(reflect(incidentRay, normalize(normal)));
    return skyboxTexture.Sample(skyboxSampler, reflectedDirection);
}

float4 main(InputType input) : SV_TARGET
{
    float4 litColor = calculateDirectionalLighting(input.normal, input.lightViewPos, 0);
    float4 reflectedColor = getReflectedColor(input.normal, input.worldPosition.xyz);
    return litColor * reflectedColor;
}