// Basic pixel shader

static const float INTENSITY_MULTIPLIER = 2.0f;
static const float GAMMA_CORRECTION = 1.6;

Texture2D mountainTexture : register(t0);
SamplerState textureSampler : register(s0);

Texture2D shadowMapTexture : register(t1);
SamplerState shadowMapSampler : register(s1);

cbuffer DirectionalLightBuffer : register(b0)
{
    float4 ambientColor;
    float4 diffuseColor;
    float4 lightDirection;
}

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
    float2 pTexCoord = getProjectiveCoords(lightViewPos);
    if (hasDepthData(pTexCoord))
    {
        if (isInShadow(pTexCoord, lightViewPos, 0.05f))
        {
            return ambientColor.xyz;
        }
    }
    
    float intensity = dot(normal, normalize(-lightDirection.xyz));
    return diffuseColor.xyz * intensity *  INTENSITY_MULTIPLIER;
}


struct InputType
{
    float4 position : SV_Position;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float4 lightViewPos : POSITION;
};

float4 main(InputType input) : SV_TARGET
{
    float3 directionalColor = getDirectionalColor(input.normal, input.lightViewPos);
    float4 textureColor = mountainTexture.Sample(textureSampler, input.tex);
    float4 litColor = float4(directionalColor, 1) * textureColor;
    
    float4 finalColor = pow(litColor, GAMMA_CORRECTION);
    
    return finalColor;
}