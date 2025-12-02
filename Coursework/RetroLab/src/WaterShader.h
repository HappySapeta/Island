#pragma once
#include <BaseShader.h>
#include <array>

constexpr int NUM_WAVES = 1;

class WaterShader : public BaseShader
{
public:

	virtual ~WaterShader() = default;

	WaterShader
	(
		ID3D11Device* device, HWND hwnd, 
		const wchar_t* vertexShader, const wchar_t* pixelShader
	);
	
	void setShaderParameters
	(
		ID3D11DeviceContext* deviceContext, 
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		const float simTime, 
		const std::array<float, NUM_WAVES>& waveFrequencies, 
		const std::array<float, NUM_WAVES>& waveSpeeds, 
		const std::array<float, NUM_WAVES>& waveAmplitudes
	);

protected:

	virtual void initShader(const wchar_t*, const wchar_t*) override;

protected:
	
	struct TimeBufferType
	{
		float time;
		XMFLOAT3 padding;
	};
	
	struct ParamsBufferType
	{
		XMFLOAT4 frequences[NUM_WAVES];
		XMFLOAT4 speeds[NUM_WAVES];
		XMFLOAT4 amplitudes[NUM_WAVES];
	};

private:

	ID3D11Buffer* timeBuffer;
	ID3D11Buffer* matrixBuffer;
	ID3D11Buffer* paramsBuffer;
	ID3D11SamplerState* diffuseSamplerState;
	ID3D11SamplerState* heightMapSamplerState;
};

