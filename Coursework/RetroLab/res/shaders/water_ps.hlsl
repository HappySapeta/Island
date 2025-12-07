// Water pixel shader

static const float SHADOW_BIAS = 0.0001f;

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
    float4 projectedPos : SV_Position;
    float4 lightViewPos : POSITION0;
    float4 viewPos : POSITION1;
    float4 worldPos : POSITION2;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

bool hasDepthData(float2 uv)
{
    bool result = true;
    if (uv.x < 0.f || uv.x > 1.f || uv.y < 0.f || uv.y > 1.f)
    {
        result = false;
    }
    return result;
}

bool isInShadow(float2 uv, float4 lightViewPosition, float bias)
{
    // Sample the shadow map (get depth of geometry)
    float depthValue = shadowMapTexture.Sample(shadowMapSampler, uv).r;
    // Calculate the depth from the light.
    float lightDepthValue = lightViewPosition.z / lightViewPosition.w;
    lightDepthValue -= bias;

    bool result = true;
    // Compare the depth of the shadow map value and the depth of the light to determine whether to shadow or to light this pixel.
    if (lightDepthValue < depthValue)
    {
        result = false;
    }
    return result;
}

float2 getProjectiveCoords(float4 lightViewPosition)
{
    // Calculate the projected texture coordinates.
    float2 projTex = lightViewPosition.xy / lightViewPosition.w;
    projTex *= float2(0.5, -0.5);
    projTex += float2(0.5f, 0.5f);
    return projTex;
}

float3 getDirectionalColor(const float3 normal, const float4 lightViewPos)
{
    float intensity = dot(normal, normalize(-lightDirection.xyz));
    float3 color = diffuseColor.xyz * intensity + ambientColor.xyz;
    
    float2 pTexCoord = getProjectiveCoords(lightViewPos);
    if (hasDepthData(pTexCoord))
    {
        if (isInShadow(pTexCoord, lightViewPos, SHADOW_BIAS))
        {
            color = ambientColor.xyz;
        }
    }
    
    return color;
}

float3 getReflectedColor(const float3 normal, const float3 position)
{
    const float3 incidentRay = normalize(position - cameraPosition);
    const float3 reflectedDirection = normalize(reflect(incidentRay, normalize(normal)));
    return skyboxTexture.Sample(skyboxSampler, reflectedDirection).xyz;
}

float4 main(InputType input) : SV_TARGET
{
    float3 directionalColor = getDirectionalColor(input.normal, input.lightViewPos);
    float3 reflectedColor = getReflectedColor(input.normal, input.worldPos.xyz);
    
    float4 finalColor = float4(directionalColor * reflectedColor, 1);
    
    finalColor.a = input.viewPos.z;
    return finalColor;
}