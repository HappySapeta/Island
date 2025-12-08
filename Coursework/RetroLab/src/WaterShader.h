#pragma once
#include <array>
#include <BaseShader.h>
#include <vector>
#include "AppConfiguration.h"

class Camera;
class Light;
typedef std::array<XMFLOAT4, NUM_WAVES> ParamsArray;

class WaterShader : public BaseShader
{
public:

	virtual ~WaterShader() = default;

	WaterShader
	(
		ID3D11Device* device, HWND hwnd, 
		const wchar_t* vertexShader, 
		const wchar_t* hullShader, 
		const wchar_t* domainShader,
		const wchar_t* pixelShader
	);
	
	void setShaderParameters
	(
		ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix,
		const XMMATRIX& viewMatrix,
		const XMMATRIX& projectionMatrix,
		float simTime,
		const XMINT2& tessellationFactors,
		const vector<XMFLOAT2>& waveDirections,
		const vector<float>& waveAmplitudes,
		const vector<float>& waveLengths,
		const vector<float>& waveSpeeds,
		XMFLOAT4 ambientColor, XMFLOAT4 diffuseColor,
		Light* directionalLight1,
		Light* directionalLight2, Camera* camera, 
		ID3D11ShaderResourceView* skyboxTexture, 
		ID3D11ShaderResourceView* shadowMap1, ID3D11ShaderResourceView* shadowMap2
	);

protected:

	virtual void initShader
	(
		const wchar_t* vertexShader, 
		const wchar_t* hullShader,
		const wchar_t* domainShader,
		const wchar_t* pixelShader 
	);
	void initShader(const wchar_t*, const wchar_t*) override {};

protected:
	
	struct CustomMatrixBufferType
	{
		XMMATRIX worldMatrix;
		XMMATRIX viewMatrix;
		XMMATRIX projectionMatrix;
		XMMATRIX lightViewMatrix1;
		XMMATRIX lightProjectionMatrix1;
		XMMATRIX lightViewMatrix2;
		XMMATRIX lightProjectionMatrix2;
	};
	
	struct TimeBufferType
	{
		float time;
		XMFLOAT3 padding;
	};
	
	struct ParamsBufferType
	{
		XMFLOAT4 directions[NUM_WAVES];
		XMFLOAT4 amplitudes[NUM_WAVES];
		XMFLOAT4 waveLengths[NUM_WAVES];
		XMFLOAT4 speeds[NUM_WAVES];
	};
	
	struct TessellationFactorBufferType
	{
		XMINT2 tessellationFactors;
		XMINT2 padding;
	};
	
	struct CameraBufferType
	{
		XMFLOAT3 cameraPosition;
		float padding;
	};
	
	struct DirectionalLightBufferType
	{
		XMFLOAT4 ambientColor;
		XMFLOAT4 diffuseColor;
		XMFLOAT4 lightDirection[2];
	};

private:

	ID3D11Buffer* timeBuffer;
	ID3D11Buffer* matrixBuffer;
	ID3D11Buffer* paramsBuffer;
	ID3D11Buffer* cameraBuffer;
	ID3D11Buffer* tessFactorBuffer;
	ID3D11Buffer* directionalLightBuffer;
	ID3D11SamplerState* skyboxSamplerState;
	ID3D11SamplerState* shadowMapSamplerState;
};

