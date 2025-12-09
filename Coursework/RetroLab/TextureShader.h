#pragma once
#include <BaseShader.h>

class TextureShader : public BaseShader
{
public:
	
	TextureShader(ID3D11Device* device, HWND hwnd, const wchar_t* vertexShader, const wchar_t* pixelShader);

	void setShaderParameters
	(
		ID3D11DeviceContext* deviceContext, 
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
		ID3D11ShaderResourceView* renderTexture,
		const XMFLOAT4& fogColor, const XMFLOAT3& fogParameters
	);
	
protected:

	void initShader(const wchar_t* vertexShader, const wchar_t* pixelShader) override;
	
	
protected:
	
	struct FogBufferType
	{
		XMFLOAT4 fogColor;
		XMFLOAT3 fogParameters;
		float padding;
	};

private:
	ID3D11Buffer* fogBuffer;
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* samplerState;
};
