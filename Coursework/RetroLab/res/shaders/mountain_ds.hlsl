// Tessellation domain shader.

static const float HEIGHT_SCALE = 60.0f;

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
    float4 viewPos : POSITION0;
    float4 lightViewPos1 : POSITION1;
    float4 lightViewPos2 : POSITION2;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

float SampleHeight(float2 texcoord)
{
    return (heightMapTexture0.SampleLevel(sampler0, texcoord, 0) * HEIGHT_SCALE).x;
}

float3 calculatePosition(float2 uvCoord, const OutputPatch<InputType, 4> patch)
{
    float3 v1 = lerp(patch[0].position, patch[1].position, uvCoord.y);
    float3 v2 = lerp(patch[3].position, patch[2].position, uvCoord.y);
    float3 v = lerp(v1, v2, uvCoord.x);
    
    return v;
}

float2 getTexCoords(float2 uvCoord, const OutputPatch<InputType, 4> patch)
{
    // Texture coordinates
    float2 texCoord1 = lerp(patch[0].tex, patch[1].tex, uvCoord.y);
    float2 texCoord2 = lerp(patch[3].tex, patch[2].tex, uvCoord.y);
    float2 tex = lerp(texCoord1, texCoord2, uvCoord.x);
    
    return tex;
}

float4 getWorldVertexPosition(float2 uvCoord, const OutputPatch<InputType, 4> patch)
{
    // Texture coordinates
    float2 tex = getTexCoords(uvCoord, patch);
    
    // Vertex position
    float3 vertexPosition = calculatePosition(uvCoord, patch);
    float currentVertexHeight = SampleHeight(tex);
    vertexPosition.z -= currentVertexHeight;
    
    return mul(float4(vertexPosition, 1.0f), worldMatrix);
}

[domain("quad")]
OutputType main(ConstantInputType input, float2 uvCoord : SV_DomainLocation, const OutputPatch<InputType, 4> patch)
{
    OutputType output;
    
    // Texture coordinates
    output.tex = getTexCoords(uvCoord, patch);
        
    // Projected position.
    float4 vertexWorldPosition = getWorldVertexPosition(uvCoord, patch); 
    output.projectedPos = mul(vertexWorldPosition, viewMatrix);
    output.projectedPos = mul(output.projectedPos, projectionMatrix);
        
    // Normals
    const float step = 0.01f;
    float4 neighborX = getWorldVertexPosition(float2(uvCoord.x + step, uvCoord.y), patch);
    float4 neighborY = getWorldVertexPosition(float2(uvCoord.x, uvCoord.y - step), patch);
    float3 tangent = normalize((neighborX - vertexWorldPosition).xyz);
    float3 bitangent = normalize((neighborY - vertexWorldPosition).xyz);
    float3 normal = normalize(cross(bitangent, tangent));
    output.normal = normal;
        
    // Light view position
    output.lightViewPos1 = mul(vertexWorldPosition, lightViewMatrix1);
    output.lightViewPos1 = mul(output.lightViewPos1, lightProjectionMatrix1);
    output.lightViewPos2 = mul(vertexWorldPosition, lightViewMatrix2);
    output.lightViewPos2 = mul(output.lightViewPos2, lightProjectionMatrix2);
    
    output.viewPos = mul(vertexWorldPosition, viewMatrix);
    
    return output;
}