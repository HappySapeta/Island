// Water domain shader.

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

struct ConstantInputType
{
    float edges[4] : SV_TessFactor;
    float insideEdges[2] : SV_InsideTessFactor;
};

struct InputType
{
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
};

struct OutputType
{
    float4 position : SV_POSITION;
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
};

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
        
        output.worldPosition = mul(float4(vertexPosition, 1.0f), worldMatrix);
        output.position = mul(output.worldPosition, viewMatrix);
        output.position = mul(output.position, projectionMatrix);
    
        output.tex = tex;
    }
    
    return output;
}