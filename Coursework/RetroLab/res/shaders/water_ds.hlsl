// Tessellation domain shader.

static const int NUM_WAVES = 4;

Texture2D heightMapTexture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

cbuffer timeBuffer : register(b1)
{
    float time;
    float3 padding1;
};

cbuffer paramsBuffer : register(b2)
{
    float4 origins[NUM_WAVES];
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
};

float waveHeight(const float3 pos, const int w)
{
    const float2 displacement = pos.xz - origins[w].xz;
    const float position = dot(normalize(directions[w].xz), displacement);
    
    const float frequency = 2.0 / waveLengths[w].x;
    const float phaseConstant = speeds[w].x * frequency;
    const float amplitude = amplitudes[w].x;
    const float height = amplitude * sin((frequency * position) + (phaseConstant * time));
    
    return height;
}

float totalHeight(const float3 pos)
{
    float height = 0;
    
    for (int w = 0; w < NUM_WAVES; ++w)
    {
        height += waveHeight(pos, w);
    }
    
    return height;
}

[domain("quad")]
OutputType main(ConstantInputType input, float2 uvCoord : SV_DomainLocation, const OutputPatch<InputType, 4> patch)
{
    OutputType output;
    
    // Set vertex positions and tex-coords from patch data.
    {
        // Vertex position.
        float3 v1 = lerp(patch[0].position, patch[1].position, uvCoord.y);
        float3 v2 = lerp(patch[3].position, patch[2].position, uvCoord.y);
        float3 vertexPosition = lerp(v1, v2, uvCoord.x);
        
        // Texture coordinates.
        float2 texCoord1 = lerp(patch[0].tex, patch[1].tex, uvCoord.y);
        float2 texCoord2 = lerp(patch[3].tex, patch[2].tex, uvCoord.y);
        float2 tex = lerp(texCoord1, texCoord2, uvCoord.x);
        
        vertexPosition.z += totalHeight(vertexPosition);
        
        output.worldPosition = mul(float4(vertexPosition, 1.0f), worldMatrix);
        output.position = mul(output.worldPosition, viewMatrix);
        output.position = mul(output.position, projectionMatrix);
    
        output.tex = tex;
    }
    
    return output;
}