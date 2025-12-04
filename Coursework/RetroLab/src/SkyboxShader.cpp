#include "SkyboxShader.h"

SkyboxShader::SkyboxShader
(
	ID3D11Device* device, HWND hwnd, 
	const wchar_t* vertexShaderFilename,
	const wchar_t* pixelShaderFilename
)
	:BaseShader(device, hwnd)
{
	SkyboxShader::initShader(vertexShaderFilename, pixelShaderFilename);	
}

void SkyboxShader::initShader(const wchar_t* vertexShader, const wchar_t* pixelShader)
{
	loadVertexShader(vertexShader);
	loadPixelShader(pixelShader);
	
	// Create matrix buffer.
	{
		D3D11_BUFFER_DESC matrixBufferDesc;
		matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
		matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		matrixBufferDesc.MiscFlags = 0;
		matrixBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&matrixBufferDesc, nullptr, &matrixBuffer);
	}
	
	// Create skybox sampler
	{
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
		samplerDesc.MaxAnisotropy = 1.0f;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
		samplerDesc.MipLODBias = 0.0f;
		samplerDesc.MaxLOD = 1;
		samplerDesc.MinLOD = 0;
		renderer->CreateSamplerState(&samplerDesc, &skyboxSampler);
	}
}

void SkyboxShader::setShaderParameters
(
	ID3D11DeviceContext* deviceContext,
	const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix, 
	ID3D11ShaderResourceView* skyboxTexture
)
{
	D3D11_MAPPED_SUBRESOURCE mappedSubresource;
	
	// Set matrix buffer in vertex shader.
	{
		const XMMATRIX transposeWorld = XMMatrixTranspose(worldMatrix);
		const XMMATRIX transposeView = XMMatrixTranspose(viewMatrix);
		const XMMATRIX transposeProjection = XMMatrixTranspose(projectionMatrix);
		
		deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		MatrixBufferType* matrixPtr = static_cast<MatrixBufferType*>(mappedSubresource.pData);
		matrixPtr->world = transposeWorld;
		matrixPtr->view = transposeView;
		matrixPtr->projection = transposeProjection;
	
		deviceContext->Unmap(matrixBuffer, 0);
		deviceContext->VSSetConstantBuffers(0, 1, &matrixBuffer);
	}
	
	// Set skybox texture and sampler in pixel shader.
	{
		deviceContext->PSSetShaderResources(0, 1, &skyboxTexture);
		deviceContext->PSSetSamplers(0, 1, &skyboxSampler);
	}
}