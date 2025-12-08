// Tessellation domain shader.

static const int NUM_WAVES = 64;

Texture2D heightMapTexture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
    matrix lightViewMatrix1;
    matrix lightProjectionMatrix1;
    matrix lightViewMatrix2;
    matrix lightProjectionMatrix2;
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
    float4 projectedPos : SV_Position;
    float4 lightViewPos1 : POSITION0;
    float4 lightViewPos2 : POSITION1;
    float4 viewPos : POSITION2;
    float4 worldPos : POSITION3;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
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
        output.worldPos = vertexWorldPosition;
        output.projectedPos = mul(output.worldPos, viewMatrix);
        output.projectedPos = mul(output.projectedPos, projectionMatrix);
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
        output.lightViewPos1 = mul(vertexWorldPosition, lightViewMatrix1);
        output.lightViewPos1 = mul(output.lightViewPos1, lightProjectionMatrix1);
    }
    {
        output.lightViewPos2 = mul(vertexWorldPosition, lightViewMatrix2);
        output.lightViewPos2 = mul(output.lightViewPos2, lightProjectionMatrix2);
    }
    
    output.viewPos = mul(vertexWorldPosition, viewMatrix);
    
    return output;
}