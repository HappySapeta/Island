// Tessellation domain shader.

static const float HEIGHT_SCALE = 20.0f;

Texture2D heightMapTexture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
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

float SampleHeight(float2 texcoord)
{
    return (heightMapTexture0.SampleLevel(sampler0, texcoord, 0) * HEIGHT_SCALE).x;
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
        
        float currentVertexHeight = 0.0f;
        // Vertex manipulation using height map data.
        {
            float width, height;
            float numLevels;
            heightMapTexture0.GetDimensions(0, width, height, numLevels);
            currentVertexHeight = SampleHeight(tex);
            float2 uvStepX = float2(1.0f/width,  0.0f);
            float2 uvStepY = float2(0.0f, 1.0f/height);
        }
        
        vertexPosition.z -= currentVertexHeight;
        
        output.worldPosition = mul(float4(vertexPosition, 1.0f), worldMatrix);
        output.position = mul(output.worldPosition, viewMatrix);
        output.position = mul(output.position, projectionMatrix);
    
        output.tex = tex;
    }
    
    return output;
}