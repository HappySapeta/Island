#include "MountainShader.h"

#include <Light.h>

#include "../../DXFramework/camera.h"

MountainShader::MountainShader
(
	ID3D11Device* device, HWND hwnd, 
	const wchar_t* vertexShader, 
	const wchar_t* hullShader, 
	const wchar_t* domainShader, 
	const wchar_t* pixelShader
)
	:BaseShader(device, hwnd)
{
	initShader(vertexShader, hullShader, domainShader, pixelShader);
}

void MountainShader::initShader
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
		matrixBufferDesc.ByteWidth = sizeof(CustomMatrixBufferType);
		matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		matrixBufferDesc.MiscFlags = 0;
		matrixBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&matrixBufferDesc, nullptr, &matrixBuffer);
	}
	
	// Create tessellation factor buffer.
	{
		D3D11_BUFFER_DESC tessFactorBufferDesc;
		tessFactorBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		tessFactorBufferDesc.ByteWidth = sizeof(TessellationFactorBufferType);
		tessFactorBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		tessFactorBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		tessFactorBufferDesc.MiscFlags = 0;
		tessFactorBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&tessFactorBufferDesc, nullptr, &tessFactorBuffer);
	}
	
	// Camera position buffer
	{
		D3D11_BUFFER_DESC cameraBufferDesc;
		cameraBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		cameraBufferDesc.ByteWidth = sizeof(CameraBufferType);
		cameraBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		cameraBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		cameraBufferDesc.MiscFlags = 0;
		cameraBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&cameraBufferDesc, nullptr, &cameraBuffer);
	}
	
	// Create diffuse texture sampler
	{
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.MipLODBias = 0;
		samplerDesc.MaxAnisotropy = 1;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
		samplerDesc.MinLOD = 0;
		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		renderer->CreateSamplerState(&samplerDesc, &diffuseSamplerState);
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
		renderer->CreateSamplerState(&samplerDesc, &heightMapSamplerState);
	}
	
	// Create directional light buffer
	{
		D3D11_BUFFER_DESC directionalLightBufferDesc;
		directionalLightBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		directionalLightBufferDesc.ByteWidth = sizeof(DirectionalLightBufferType);
		directionalLightBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		directionalLightBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		directionalLightBufferDesc.MiscFlags = 0;
		directionalLightBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&directionalLightBufferDesc, nullptr, &directionalLightBuffer);
	}
	
	// Sampler for shadow map sampling.
	{
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
		samplerDesc.BorderColor[0] = 1.0f;
		samplerDesc.BorderColor[1] = 1.0f;
		samplerDesc.BorderColor[2] = 1.0f;
		samplerDesc.BorderColor[3] = 1.0f;
		renderer->CreateSamplerState(&samplerDesc, &shadowMapSamplerState);
	}
}

void MountainShader::setShaderParameters(
	ID3D11DeviceContext* deviceContext,
	const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix,
	const XMINT2& tessellationFactors, 
	ID3D11ShaderResourceView* mountainTexture, ID3D11ShaderResourceView* heightMapTexture, 
	const XMFLOAT4& ambientColor, const XMFLOAT4& diffuseColor,
	Light* light1, Light* light2, Camera* camera, ID3D11ShaderResourceView* shadowMap1, ID3D11ShaderResourceView* shadowMap2)
{
	D3D11_MAPPED_SUBRESOURCE mappedSubresource;
	HRESULT result;
	
	// Set matrix buffer in domain shader.
	{
		const XMMATRIX transposeWorld = XMMatrixTranspose(worldMatrix);
		const XMMATRIX transposeView = XMMatrixTranspose(viewMatrix);
		const XMMATRIX transposeProjection = XMMatrixTranspose(projectionMatrix);
		
		result = deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		CustomMatrixBufferType* matrixPtr = static_cast<CustomMatrixBufferType*>(mappedSubresource.pData);
		matrixPtr->worldMatrix = transposeWorld;
		matrixPtr->viewMatrix = transposeView;
		matrixPtr->projectionMatrix = transposeProjection;
		matrixPtr->lightViewMatrix1 = XMMatrixTranspose(light1->getViewMatrix());
		matrixPtr->lightProjectionMatrix1 = XMMatrixTranspose(light1->getOrthoMatrix());
		matrixPtr->lightViewMatrix2 = XMMatrixTranspose(light2->getViewMatrix());
		matrixPtr->lightProjectionMatrix2 = XMMatrixTranspose(light2->getOrthoMatrix());
	
		deviceContext->Unmap(matrixBuffer, 0);
		deviceContext->DSSetConstantBuffers(0, 1, &matrixBuffer);
	}
	
	// Set height map sampler in domain shader.
	{
		deviceContext->DSSetShaderResources(0, 1, &heightMapTexture);
		deviceContext->DSSetSamplers(0, 1, &heightMapSamplerState);
	}
	
	// Set tessellation factor buffer in hull shader.
	{
		deviceContext->Map(tessFactorBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		TessellationFactorBufferType* bufferPtr = static_cast<TessellationFactorBufferType*>(mappedSubresource.pData);
		bufferPtr->tessellationFactors = tessellationFactors;
		bufferPtr->padding = XMINT2(0,0);
	
		deviceContext->Unmap(tessFactorBuffer, 0);
		deviceContext->HSSetConstantBuffers(0, 1, &tessFactorBuffer);
	}
	
	// Set camera buffer in hull shader.
	{
		deviceContext->Map(cameraBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		CameraBufferType* bufferPtr = static_cast<CameraBufferType*>(mappedSubresource.pData);
		bufferPtr->worldMatrix = XMMatrixTranspose(worldMatrix);
		const XMFLOAT3 cameraPosition = camera->getPosition();
		bufferPtr->cameraPosition = XMFLOAT4(cameraPosition.x, cameraPosition.y, cameraPosition.z, 1.0f);
		deviceContext->Unmap(cameraBuffer, 0);
		deviceContext->HSSetConstantBuffers(1, 1, &cameraBuffer);
	}
	
	// Set directional light buffer in pixel shader.
	{
		deviceContext->Map(directionalLightBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		DirectionalLightBufferType* bufferPtr = static_cast<DirectionalLightBufferType*>(mappedSubresource.pData);
		
		bufferPtr->ambientColor = ambientColor;
		bufferPtr->diffuseColor = diffuseColor;
		{
			XMFLOAT3 lightDirection = light1->getDirection();
			bufferPtr->lightDirection[0] = XMFLOAT4(lightDirection.x, lightDirection.y, lightDirection.z, 1.0f);
		}
		{
			XMFLOAT3 lightDirection = light2->getDirection();
			bufferPtr->lightDirection[1] = XMFLOAT4(lightDirection.x, lightDirection.y, lightDirection.z, 1.0f);
		}
		
		deviceContext->Unmap(directionalLightBuffer, 0);
		deviceContext->PSSetConstantBuffers(0, 1, &directionalLightBuffer);
	}
	
	// Set diffuse map sampler in pixel shader.
	{
		deviceContext->PSSetShaderResources(0, 1, &mountainTexture);
		deviceContext->PSSetSamplers(0, 1, &diffuseSamplerState);
		
		deviceContext->PSSetShaderResources(1, 1, &shadowMap1);
		deviceContext->PSSetShaderResources(2, 1, &shadowMap2);
		deviceContext->PSSetSamplers(1, 1, &shadowMapSamplerState);
	}
}
