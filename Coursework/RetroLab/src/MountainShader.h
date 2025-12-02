#pragma once
#include <BaseShader.h>

class MountainShader : public BaseShader
{
public:

	virtual ~MountainShader() = default;

	MountainShader(
		ID3D11Device* device, HWND hwnd, 
		const wchar_t* vertexShader, const wchar_t* pixelShader,
		const wchar_t* hullShader, const wchar_t* domainShader);
	
	void setShaderParameters(
		ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix,
		const XMMATRIX& projectionMatrix, const XMINT2& tessellationFactors,
		ID3D11ShaderResourceView* mountainTexture, ID3D11ShaderResourceView* heightMapTexture, 
		XMFLOAT3 cameraWorldPosition);
	
protected:
	
	void initShader(const wchar_t* vertexShader, const wchar_t* pixelShader, const wchar_t* hullShader, const wchar_t* domainShader);
	virtual void initShader(const wchar_t*, const wchar_t*) override {};
	
protected:
	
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
	
private:
	
	ID3D11Buffer* matrixBuffer;
	ID3D11Buffer* tessFactorBuffer;
	ID3D11Buffer* cameraBuffer;
	ID3D11SamplerState* diffuseSamplerState;
	ID3D11SamplerState* heightMapSamplerState;
};
