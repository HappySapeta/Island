// Tessellation hull shader

struct ConstantOutputType
{
    float edges[4]       : SV_TessFactor;
    float insideEdges[2] : SV_InsideTessFactor;
};

struct InputType
{
    float3 position : POSITION;
};

struct OutputType
{
    float3 position : POSITION;
};

ConstantOutputType patchConstantFunction(InputPatch<InputType, 4> inputPatch, uint patchId : SV_PrimitiveID)
{
    ConstantOutputType output;
    
    output.edges[0] = 2;
    output.edges[1] = 2;
    output.edges[2] = 2;
    output.edges[3] = 2;
    
    output.insideEdges[0] = 2;
    output.insideEdges[1] = 2;
    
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
    
    return output;
}