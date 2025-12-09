#pragma once
#include <BaseShader.h>

class Camera;
class Light;

class MountainShader : public BaseShader
{
public:

	virtual ~MountainShader() = default;

	MountainShader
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
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix,
		const XMMATRIX& projectionMatrix, const XMINT2& tessellationFactors,
		ID3D11ShaderResourceView* mountainTexture, ID3D11ShaderResourceView* heightMapTexture,
		const XMFLOAT4& ambientColor, const XMFLOAT4& diffuseColor, Light* light1, Light* light2, Camera* camera, ID3D11ShaderResourceView
		* shadowMap1, ID3D11ShaderResourceView* shadowMap2
	);
	
protected:
	
	void initShader
	(
		const wchar_t* vertexShader, 
		const wchar_t* hullShader, 
		const wchar_t* domainShader,
		const wchar_t* pixelShader 
	);
	virtual void initShader(const wchar_t*, const wchar_t*) override {};
	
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
	
	struct TessellationFactorBufferType
	{
		XMINT2 tessellationFactors;
		XMINT2 padding;
	};
	
	struct CameraBufferType
	{
		XMMATRIX worldMatrix;
		XMFLOAT4 cameraPosition;
	};
	
	struct DirectionalLightBufferType
	{
		XMFLOAT4 ambientColor;
		XMFLOAT4 diffuseColor;
		XMFLOAT4 lightDirection[2];
	};
	
private:
	
	ID3D11Buffer* matrixBuffer;
	ID3D11Buffer* tessFactorBuffer;
	ID3D11Buffer* cameraBuffer;
	ID3D11Buffer* directionalLightBuffer;
	ID3D11SamplerState* shadowMapSamplerState;
	ID3D11SamplerState* diffuseSamplerState;
	ID3D11SamplerState* heightMapSamplerState;
};
