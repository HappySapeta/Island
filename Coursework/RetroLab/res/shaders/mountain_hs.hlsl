// Tessellation hull shader

static const float CAMERA_DISTANCE_SCALE = 50.0f;

cbuffer TessellationFactorBuffer : register(b0)
{
    int2 tessellationFactors;
    int2 padding;
}

cbuffer CameraBuffer : register(b1)
{
    matrix worldMatrix;
    float4 cameraPosition; 
};

struct ConstantOutputType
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
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
};

float3 getWorldPos(const float3 pos)
{
    return mul(float4(pos, 1.0f), worldMatrix).xyz;
}

ConstantOutputType patchConstantFunction(InputPatch<InputType, 4> inputPatch, uint patchId : SV_PrimitiveID)
{
    ConstantOutputType output;
   
    float3 patchCentre = (inputPatch[0].position + inputPatch[1].position + inputPatch[2].position + inputPatch[3].position) / 4.0f;
    patchCentre = getWorldPos(patchCentre);
    
    const float distanceToCamera = clamp(distance(cameraPosition.xyz, patchCentre) / CAMERA_DISTANCE_SCALE, 0.0f, 1.0f);
    int tessAmount = lerp(tessellationFactors.y, tessellationFactors.x, distanceToCamera);
    
    output.edges[0] = tessAmount; 
    output.edges[1] = tessAmount;
    output.edges[2] = tessAmount;
    output.edges[3] = tessAmount;
    
    output.insideEdges[0] = tessAmount;
    output.insideEdges[1] = tessAmount;
    
    return output;
}

[domain("quad")]
[partitioning("fractional_even")]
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