// Tessellation hull shader

struct ConstantOutputType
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
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
};

ConstantOutputType patchConstantFunction(InputPatch<InputType, 4> inputPatch, uint patchId : SV_PrimitiveID)
{
    ConstantOutputType output;
    
    output.edges[0] = 64;
    output.edges[1] = 64;
    output.edges[2] = 64;
    output.edges[3] = 64;
    
    output.insideEdges[0] = 64;
    output.insideEdges[1] = 64;
    
    return output;
}

[domain("quad")]
[partitioning("integer")]
[outputtopology("triangle_ccw")]
[outputcontrolpoints(4)]
[patchconstantfunc("patchConstantFunction")]
OutputType main(InputPatch<InputType, 4> patch, uint pointId : SV_OutputControlPointID, uint patchId : SV_PrimitiveID)
{
    OutputType output;
    
    output.position = patch[pointId].position;
    output.tex = patch[pointId].tex;
    
    return output;
}