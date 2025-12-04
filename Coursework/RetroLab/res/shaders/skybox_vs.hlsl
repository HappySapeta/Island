// Basic vertex shader

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
}

struct InputType
{
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
};

struct OutputType
{
    float4 projectedPosition : SV_POSITION;
    float3 modelPosition : POSITION0;
    float2 tex : TEXCOORD0;
};

OutputType main(const InputType input)
{
    OutputType output;

    output.modelPosition = input.position;
    
    output.projectedPosition = mul(float4(input.position, 1.0f), worldMatrix);
    output.projectedPosition = mul(output.projectedPosition, viewMatrix);
    output.projectedPosition = mul(output.projectedPosition, projectionMatrix);
    
    output.tex = input.tex;
    
    return output;
}