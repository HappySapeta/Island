#include "TextureShader.h"

TextureShader::TextureShader(ID3D11Device* device, HWND hwnd, const wchar_t* vertexShader, const wchar_t* pixelShader)
	:BaseShader(device, hwnd)
{
	TextureShader::initShader(vertexShader, pixelShader);
}

void TextureShader::initShader(const wchar_t* vertexShader, const wchar_t* pixelShader)
{
	loadVertexShader(vertexShader);
	loadPixelShader(pixelShader);
	
	// Create matrix buffer
	{
		D3D11_BUFFER_DESC matrixBufferDesc;
		matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
		matrixBufferDesc.CPUAccessFlags = D3D10_CPU_ACCESS_WRITE;
		matrixBufferDesc.MiscFlags = 0;
		matrixBufferDesc.StructureByteStride = 0;
		matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		renderer->CreateBuffer(&matrixBufferDesc, nullptr, &matrixBuffer);
	}
	
	// Create fog parameter buffer
	{
		D3D11_BUFFER_DESC fogBufferDesc;
		fogBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		fogBufferDesc.ByteWidth = sizeof(FogBufferType);
		fogBufferDesc.CPUAccessFlags = D3D10_CPU_ACCESS_WRITE;
		fogBufferDesc.MiscFlags = 0;
		fogBufferDesc.StructureByteStride = 0;
		fogBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		renderer->CreateBuffer(&fogBufferDesc, nullptr, &fogBuffer);
	}
	
	// Create sampler
	{
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.MipLODBias = 0.0f;
		samplerDesc.MaxAnisotropy = 1;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
		samplerDesc.MinLOD = 0;
		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		renderer->CreateSamplerState(&samplerDesc, &samplerState);
	}
}

void TextureShader::setShaderParameters
(
	ID3D11DeviceContext* deviceContext, 
	const XMMATRIX& worldMatrix,
	const XMMATRIX& viewMatrix, 
	const XMMATRIX& projectionMatrix, 
	ID3D11ShaderResourceView* renderTexture,
	const XMFLOAT4& fogColor, const XMFLOAT3& fogParameters
)
{
	D3D11_MAPPED_SUBRESOURCE mappedResource;
	// Set matrix data
	{
		deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
		MatrixBufferType* dataPtr = (MatrixBufferType*)mappedResource.pData;
		dataPtr->world = XMMatrixTranspose(worldMatrix);// worldMatrix;
		dataPtr->view = XMMatrixTranspose(viewMatrix);
		dataPtr->projection = XMMatrixTranspose(projectionMatrix);
		deviceContext->Unmap(matrixBuffer, 0);
		deviceContext->VSSetConstantBuffers(0, 1, &matrixBuffer);
	}
	
	// Set fog buffer in pixel shader
	{
		deviceContext->Map(fogBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
		FogBufferType* dataPtr = (FogBufferType*)mappedResource.pData;
		dataPtr->fogColor = fogColor;
		dataPtr->fogParameters = fogParameters;
		dataPtr->padding = 0.0f;
		deviceContext->Unmap(fogBuffer, 0);
		deviceContext->PSSetConstantBuffers(0, 1, &fogBuffer);
	}

	// Set shader texture and sampler resource in the pixel shader.
	{
		deviceContext->PSSetShaderResources(0, 1, &renderTexture);
		deviceContext->PSSetSamplers(0, 1, &sampleState);
	}
}
