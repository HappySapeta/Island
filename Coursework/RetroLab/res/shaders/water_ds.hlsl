// Tessellation domain shader.

static const int NUM_WAVES = 64;

Texture2D heightMapTexture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
    matrix lightViewMatrix;
    matrix lightProjectionMatrix;
};

cbuffer timeBuffer : register(b1)
{
    float time;
    float3 padding1;
};

cbuffer paramsBuffer : register(b2)
{
    float4 directions[NUM_WAVES];
    float4 amplitudes[NUM_WAVES];
    float4 waveLengths[NUM_WAVES];
    float4 speeds[NUM_WAVES];
};

struct ConstantInputType
{
    float edges[4]       : SV_TessFactor;
    float insideEdges[2] : SV_InsideTessFactor;
};

struct InputType
{
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
};

struct OutputType
{
    float4 position : SV_Position;
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float4 lightViewPos : TEXCOORD1;
};

float getWaveContribution(const float3 pos, const int w)
{
    const float2 displacement = pos.xy;
    const float position = dot(normalize(directions[w].xz), displacement);
    
    const float frequency = 2.0 / max(waveLengths[w].x, 0.000001f);
    const float phaseConstant = speeds[w].x * frequency;
    const float amplitude = amplitudes[w].x;
    const float height = amplitude * sin((frequency * position) + (phaseConstant * time));
    
    return height;
}

float getWaveHeight(const float3 pos)
{
    float height = 0;
    
    for (int w = 0; w < NUM_WAVES; ++w)
    {
        height += getWaveContribution(pos, w);
    }
    
    return height;
}

float3 getVertexPosition(const float2 uvCoord, const OutputPatch<InputType, 4> patch)
{
    float3 v1 = lerp(patch[0].position, patch[1].position, uvCoord.y);
    float3 v2 = lerp(patch[3].position, patch[2].position, uvCoord.y);
    float3 vertexPosition = lerp(v1, v2, uvCoord.x);
    vertexPosition.z += getWaveHeight(vertexPosition);
    
    return vertexPosition;
}

float4 getVertexWorldPosition(const float2 uvCoord, const OutputPatch<InputType, 4> patch)
{
    float3 vertexPosition = getVertexPosition(uvCoord, patch);
    return mul(float4(vertexPosition, 1.0f), worldMatrix);
}

[domain("quad")]
OutputType main(ConstantInputType input, float2 uvCoord : SV_DomainLocation, const OutputPatch<InputType, 4> patch)
{
    OutputType output;
    
    float4 vertexWorldPosition = getVertexWorldPosition(uvCoord, patch);
    // Vertex position.
    {
        output.worldPosition = vertexWorldPosition;
        output.position = mul(output.worldPosition, viewMatrix);
        output.position = mul(output.position, projectionMatrix);
    }
        
    // Texture coordinates.
    {
        float2 texCoord1 = lerp(patch[0].tex, patch[1].tex, uvCoord.y);
        float2 texCoord2 = lerp(patch[3].tex, patch[2].tex, uvCoord.y);
        float2 tex = lerp(texCoord1, texCoord2, uvCoord.x);
        output.tex = tex;
    }
        
    // Normal calculation
    {
        const float step = 0.01f;
        float4 neighborX = getVertexWorldPosition(float2(uvCoord.x + step, uvCoord.y), patch);
        float4 neighborY = getVertexWorldPosition(float2(uvCoord.x, uvCoord.y + step), patch);
        float3 tangent = normalize((neighborX - vertexWorldPosition).xyz);
        float3 bitangent = normalize((neighborY - vertexWorldPosition).xyz);
        float3 normal = normalize(cross(tangent, bitangent));
        output.normal = normal;
    }
    
    // Calculate vertex position from light's perspective.    
    {
        float3 vertexPosition = getVertexPosition(uvCoord, patch);
        output.lightViewPos = mul(float4(vertexPosition, 1.0f), worldMatrix);
        output.lightViewPos = mul(output.lightViewPos, lightViewMatrix);
        output.lightViewPos = mul(output.lightViewPos, lightProjectionMatrix);
    }
    
    return output;
}