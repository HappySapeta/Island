struct InputType
{
	float4 position : SV_Position;
	float4 depthPosition : TEXCOORD0;
};

float4 main(InputType input) : SV_TARGET
{
	float depth = input.depthPosition.z / input.depthPosition.w;
	return float4(input.position.x, input.position.y, input.position.z, 1.0f);
}