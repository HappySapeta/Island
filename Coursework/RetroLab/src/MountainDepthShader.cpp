#include "MountainDepthShader.h"

MountainDepthShader::MountainDepthShader
(
	ID3D11Device* device, HWND hwnd, 
	const wchar_t* vertexShader, const wchar_t* hullShader, const wchar_t* domainShader, const wchar_t* pixelShader
)
	:BaseShader(device, hwnd)
{
	initShader(vertexShader, hullShader, domainShader, pixelShader);
}

void MountainDepthShader::initShader
(
	const wchar_t* vertexShader, 
	const wchar_t* hullShader, 
	const wchar_t* domainShader, 
	const wchar_t* pixelShader
)
{
	loadVertexShader(vertexShader);
	loadHullShader(hullShader);
	loadDomainShader(domainShader);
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
	
	// Create height map texture sampler
	{
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.MipLODBias = 0.0f;
		samplerDesc.MaxAnisotropy = 1;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
		samplerDesc.MinLOD = 0;
		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		renderer->CreateSamplerState(&samplerDesc, &heightMapSampler);
	}
}

void MountainDepthShader::setShaderParameters
(
	ID3D11DeviceContext* deviceContext, 
	const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	const XMINT2& tessellationFactors,
	ID3D11ShaderResourceView* heightMapTexture
)
{
	D3D11_MAPPED_SUBRESOURCE mappedResource;
	
	// Set matrix buffer in domain shader
	{
		MatrixBufferType* dataPtr;
		// Transpose the matrices to prepare them for the shader.
		XMMATRIX tworld = XMMatrixTranspose(worldMatrix);
		XMMATRIX tview = XMMatrixTranspose(viewMatrix);
		XMMATRIX tproj = XMMatrixTranspose(projectionMatrix);

		// Lock the constant buffer so it can be written to.
		deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
		dataPtr = (MatrixBufferType*)mappedResource.pData;
		dataPtr->world = tworld;// worldMatrix;
		dataPtr->view = tview;
		dataPtr->projection = tproj;
		deviceContext->Unmap(matrixBuffer, 0);
		deviceContext->DSSetConstantBuffers(0, 1, &matrixBuffer);
	}
	
	// Set height map sampler in domain shader.
	{
		deviceContext->DSSetShaderResources(0, 1, &heightMapTexture);
		deviceContext->DSSetSamplers(0, 1, &heightMapSampler);
	}
}