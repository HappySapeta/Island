#include "QuadTessellationMesh.h"
#include <array>

constexpr uint8_t VERTEX_COUNT = 4;
constexpr uint8_t INDEX_COUNT = 4;

QuadTessellationMesh::QuadTessellationMesh(ID3D11Device* device, ID3D11DeviceContext* deviceContext)
{
	vertexCount = VERTEX_COUNT;
	indexCount = INDEX_COUNT;
	QuadTessellationMesh::initBuffers(device);
}

void QuadTessellationMesh::initBuffers(ID3D11Device* device)
{
	std::array<SimpleVertex, VERTEX_COUNT> vertices;
	std::array<uint32_t, INDEX_COUNT> indices;

	// Load the vertex array with data.
	vertices[0].position = XMFLOAT3(-1.0f,  1.0f, 0.0f);
	vertices[1].position = XMFLOAT3(-1.0f, -1.0f, 0.0f);
	vertices[2].position = XMFLOAT3( 1.0f, -1.0f, 0.0f);
	vertices[3].position = XMFLOAT3( 1.0f,  1.0f, 0.0f);

	// Load the index array with data.
	indices[0] = 0;
	indices[1] = 1;
	indices[2] = 2;
	indices[3] = 3;

	// Set up the description of the static vertex buffer.
	D3D11_BUFFER_DESC vertexBufferDesc;
	{
		vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
		vertexBufferDesc.ByteWidth = sizeof(SimpleVertex) * VERTEX_COUNT;
		vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		vertexBufferDesc.CPUAccessFlags = 0;
		vertexBufferDesc.MiscFlags = 0;
		vertexBufferDesc.StructureByteStride = 0;
	}
	
	// Give the subresource structure a pointer to the vertex data.
	D3D11_SUBRESOURCE_DATA vertexData;
	{
		vertexData.pSysMem = vertices.data();
		vertexData.SysMemPitch = 0;
		vertexData.SysMemSlicePitch = 0;
		
		// Now create the vertex buffer.
		device->CreateBuffer(&vertexBufferDesc, &vertexData, &vertexBuffer);
	}

	// Set up the description of the static index buffer.
	D3D11_BUFFER_DESC indexBufferDesc;
	{
		indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
		indexBufferDesc.ByteWidth = sizeof(uint32_t) * INDEX_COUNT;
		indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
		indexBufferDesc.CPUAccessFlags = 0;
		indexBufferDesc.MiscFlags = 0;
		indexBufferDesc.StructureByteStride = 0;
	}
	
	// Give the subresource structure a pointer to the index data.
	D3D11_SUBRESOURCE_DATA indexData;
	{
		indexData.pSysMem = indices.data();
		indexData.SysMemPitch = 0;
		indexData.SysMemSlicePitch = 0;
		
		// Create the index buffer.
		device->CreateBuffer(&indexBufferDesc, &indexData, &indexBuffer);
	}
}

void QuadTessellationMesh::sendData(ID3D11DeviceContext* deviceContext, const D3D_PRIMITIVE_TOPOLOGY topology)
{
	unsigned int stride;
	unsigned int offset;

	stride = sizeof(SimpleVertex);
	offset = 0;

	deviceContext->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
	deviceContext->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);
	// Set the type of primitive that should be rendered from this vertex buffer, in this case control patch for tessellation.
	deviceContext->IASetPrimitiveTopology(topology);
}
