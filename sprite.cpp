/*==============================================================================

    [Sprite.cpp]
														 Author : Marin
														 Date   : 2025/06/12
--------------------------------------------------------------------------------

==============================================================================*/
#include <d3d11.h>
#include <DirectXMath.h>
using namespace DirectX;
#include "direct3d.h"
#include "shader.h"
#include "debug_ostream.h"
#include "sprite.h"
#include "texture.h"


static constexpr int NUM_VERTEX = 4; // 


static ID3D11Buffer* g_pVertexBuffer = nullptr; // 
static ID3D11ShaderResourceView* g_pTexture = nullptr; //texture

// Note: Set externally. No need to Release.
static ID3D11Device* g_pDevice = nullptr;
static ID3D11DeviceContext* g_pContext = nullptr;


// 
struct Vertex
{
	XMFLOAT3 position; // 
	XMFLOAT4 color;    // 
	XMFLOAT2 uv;       // UV
};


void Sprite_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	// 
	if (!pDevice || !pContext) {
		hal::dout << "Sprite_Initialize() : Invalid device or context" << std::endl;
		return;
	}

	// 
	g_pDevice = pDevice;
	g_pContext = pContext;

	// 
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(Vertex) * NUM_VERTEX;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	g_pDevice->CreateBuffer(&bd, NULL, &g_pVertexBuffer);

	/*TexMetadata metadata;
	ScratchImage image;

	LoadFromWICFile(L"fufu.png", WIC_FLAGS_NONE, &metadata, image);
	HRESULT hr = CreateShaderResourceView(g_pDevice,
		image.GetImages(), image.GetImageCount(), metadata, &g_pTexture);

	if (FAILED(hr)) {
		MessageBox(nullptr, "Texture loading failed", "Error", MB_OK | MB_ICONERROR);*/
	}



void Sprite_Finalize(void)
{
	SAFE_RELEASE(g_pTexture);
	SAFE_RELEASE(g_pVertexBuffer);
}

void Sprite_Begin()
{
	// 
	const float SCREEN_WIDTH = (float)Direct3D_GetBackBufferWidth();
	const float SCREEN_HEIGHT = (float)Direct3D_GetBackBufferHeight();

	Shader_SetProjectionMatrix(XMMatrixOrthographicOffCenterLH(0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 0.0f, 1.0f));

}

void Sprite_Draw(int texid, float dx, float dy, const DirectX::XMFLOAT4& color)
{
	// VF[_[`pCvC
	Shader_Begin();

	// _obt@bN
	D3D11_MAPPED_SUBRESOURCE msr;
	g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	// _obt@z|C^
	Vertex* v = (Vertex*)msr.pData;

	// _
	unsigned int dw = Texture_Width(texid);
	unsigned int dh = Texture_Height(texid);

	// E`
	v[0].position = { dx,      dy,      0.0f };
	v[1].position = { dx + dw, dy,      0.0f };
	v[2].position = { dx,      dy + dh, 0.0f };
	v[3].position = { dx + dw, dy + dh, 0.0f };

	v[0].color = color;
	v[1].color = color;
	v[2].color = color;
	v[3].color = color;

	v[0].uv = { 0.0f, 0.0f };
	v[1].uv = { 1.0f, 0.0f };
	v[2].uv = { 0.0f, 1.0f };
	v[3].uv = { 1.0f, 1.0f };



	// _obt@bN
	g_pContext->Unmap(g_pVertexBuffer, 0);

	// [hs
	Shader_SetWorldMatrix(XMMatrixIdentity());

	// _obt@`pCvC
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	
	// v~eBug|W
	g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//
	Texture_SetTexture(texid);

	// |S`s
	g_pContext->Draw(NUM_VERTEX, 0);
}

void Sprite_Draw(int texid, float dx, float dy, float dw, float dh, const DirectX::XMFLOAT4& color)
{
	// VF[_[`pCvC
	Shader_Begin();

	// _obt@bN
	D3D11_MAPPED_SUBRESOURCE msr;
	g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	// _obt@z|C^
	Vertex* v = (Vertex*)msr.pData;

	// _

	// E`
	v[0].position = { dx,      dy,      0.0f };
	v[1].position = { dx + dw, dy,      0.0f };
	v[2].position = { dx,      dy + dh, 0.0f };
	v[3].position = { dx + dw, dy + dh, 0.0f };

	v[0].color = color;
	v[1].color = color;
	v[2].color = color;
	v[3].color = color;

	v[0].uv = { 0.0f, 0.0f };
	v[1].uv = { 1.0f, 0.0f };
	v[2].uv = { 0.0f, 1.0f };
	v[3].uv = { 1.0f, 1.0f };



	// _obt@bN
	g_pContext->Unmap(g_pVertexBuffer, 0);

	// [hs
	Shader_SetWorldMatrix(XMMatrixIdentity());

	// _obt@`pCvC
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);


	// v~eBug|W
	g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//
	Texture_SetTexture(texid);

	// |S`s
	g_pContext->Draw(NUM_VERTEX, 0);
}

void Sprite_Draw(int texid, float dx, float dy, float dw, float dh, float angle, const DirectX::XMFLOAT4& color)
{
	// VF[_[`pCvC
	Shader_Begin();

	// _obt@bN
	D3D11_MAPPED_SUBRESOURCE msr;
	g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	// _obt@z|C^
	Vertex* v = (Vertex*)msr.pData;

	// _

	// E`
	v[0].position = { -0.5f, -0.5f, 0.0f };
	v[1].position = { +0.5f, -0.5f, 0.0f };
	v[2].position = { -0.5f, +0.5f, 0.0f };
	v[3].position = { +0.5f, +0.5f, 0.0f };

	v[0].color = color;
	v[1].color = color;
	v[2].color = color;
	v[3].color = color;

	v[0].uv = { 0.0f, 0.0f };
	v[1].uv = { 1.0f, 0.0f };
	v[2].uv = { 0.0f, 1.0f };
	v[3].uv = { 1.0f, 1.0f };



	// _obt@bN
	g_pContext->Unmap(g_pVertexBuffer, 0);

	//@]sVF[_[
	XMMATRIX scale = XMMatrixScaling(dw, dh, 1.0f);
	XMMATRIX rotation = XMMatrixRotationZ(angle);
	XMMATRIX translation = XMMatrixTranslation(dx, dy, 0.0f);

	Shader_SetWorldMatrix(scale * rotation * translation);

	// _obt@`pCvC
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);


	// v~eBug|W
	g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//
	Texture_SetTexture(texid);

	// |S`s
	g_pContext->Draw(NUM_VERTEX, 0);
}

void Sprite_Draw(int texid, float dx, float dy, int px, int py, int pw, int ph, const DirectX::XMFLOAT4& color)
{
	// VF[_[`pCvC
	Shader_Begin();

	// _obt@bN
	D3D11_MAPPED_SUBRESOURCE msr;
	g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	// _obt@z|C^
	Vertex* v = (Vertex*)msr.pData;

	// _

	// E`
	v[0].position = { dx,      dy,      0.0f };
	v[1].position = { dx + pw, dy,      0.0f };
	v[2].position = { dx,      dy + ph, 0.0f };
	v[3].position = { dx + pw, dy + ph, 0.0f };

	v[0].color = color;
	v[1].color = color;
	v[2].color = color;
	v[3].color = color;

	float tw = (float) Texture_Width(texid);
	float th = (float) Texture_Height(texid);

	float u0 = px / tw;
	float v0 = py / th;
	float u1 = (px + pw) / tw;
	float v1 = (py + ph) / th;

	v[0].uv = { u0, v0 };
	v[1].uv = { u1, v0 };
	v[2].uv = { u0, v1 };
	v[3].uv = { u1, v1 };


	// _obt@bN
	g_pContext->Unmap(g_pVertexBuffer, 0);

	// [hs
	Shader_SetWorldMatrix(XMMatrixIdentity());

	// _obt@`pCvC
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);


	// v~eBug|W
	g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//
	Texture_SetTexture(texid);

	// |S`s
	g_pContext->Draw(NUM_VERTEX, 0);
}

void Sprite_Draw(int texid, float dx, float dy, float dw, float dh, int px, int py, int pw, int ph, const DirectX::XMFLOAT4& color)
{
	// VF[_[`pCvC
	Shader_Begin();

	// _obt@bN
	D3D11_MAPPED_SUBRESOURCE msr;
	g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	// _obt@z|C^
	Vertex* v = (Vertex*)msr.pData;

	// _

	// E`
	v[0].position = { dx,      dy,      0.0f };
	v[1].position = { dx + dw, dy,      0.0f };
	v[2].position = { dx,      dy + dh, 0.0f };
	v[3].position = { dx + dw, dy + dh, 0.0f };

	v[0].color = color;
	v[1].color = color;
	v[2].color = color;
	v[3].color = color;

	float tw = (float)Texture_Width(texid);
	float th = (float)Texture_Height(texid);

	float u0 = px / tw;
	float v0 = py / th;
	float u1 = (px + pw) / tw;
	float v1 = (py + ph) / th;

	v[0].uv = { u0, v0 };
	v[1].uv = { u1, v0 };
	v[2].uv = { u0, v1 };
	v[3].uv = { u1, v1 };


	// _obt@bN
	g_pContext->Unmap(g_pVertexBuffer, 0);

	// [hs
	Shader_SetWorldMatrix(XMMatrixIdentity());

	// _obt@`pCvC
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);


	// v~eBug|W
	g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//
	Texture_SetTexture(texid);

	// |S`s
	g_pContext->Draw(NUM_VERTEX, 0);
}

void Sprite_Draw(int texid, float dx, float dy, float dw, float dh, int px, int py, int pw, int ph, float angle, const DirectX::XMFLOAT4& color)
{
	// VF[_[`pCvC
	Shader_Begin();

	// _obt@bN
	D3D11_MAPPED_SUBRESOURCE msr;
	g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	// _obt@z|C^
	Vertex* v = (Vertex*)msr.pData;

	// _

	// E`
	v[0].position = { -0.5f, -0.5f, 0.0f };
	v[1].position = { +0.5f, -0.5f, 0.0f };
	v[2].position = { -0.5f, +0.5f, 0.0f };
	v[3].position = { +0.5f, +0.5f, 0.0f };

	v[0].color = color;
	v[1].color = color;
	v[2].color = color;
	v[3].color = color;

	float tw = (float)Texture_Width(texid);
	float th = (float)Texture_Height(texid);

	float u0 = px / tw;
	float v0 = py / th;
	float u1 = (px + pw) / tw;
	float v1 = (py + ph) / th;

	v[0].uv = { u0, v0 };
	v[1].uv = { u1, v0 };
	v[2].uv = { u0, v1 };
	v[3].uv = { u1, v1 };


	// _obt@bN
	g_pContext->Unmap(g_pVertexBuffer, 0);

	//@]sVF[_[
	XMMATRIX scale = XMMatrixScaling(dw, dh, 1.0f);
	XMMATRIX rotation = XMMatrixRotationZ(angle);
	XMMATRIX translation = XMMatrixTranslation(dx, dy, 0.0f);
	
	Shader_SetWorldMatrix(scale * rotation * translation);

	// _obt@`pCvC
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);


	// v~eBug|W
	g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//
	Texture_SetTexture(texid);

	// |S`s
	g_pContext->Draw(NUM_VERTEX, 0);
}


void Sprite_Draw(int texid, float dx, float dy, float dw, float dh, int px, int py, int pw, int ph, bool flipX, const DirectX::XMFLOAT4& color)
{
	// 
	Shader_Begin();

	// 
	D3D11_MAPPED_SUBRESOURCE msr;
	g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	// 
	Vertex* v = (Vertex*)msr.pData;

	// E

	// 
	v[0].position = { dx,      dy,      0.0f };
	v[1].position = { dx + dw, dy,      0.0f };
	v[2].position = { dx,      dy + dh, 0.0f };
	v[3].position = { dx + dw, dy + dh, 0.0f };

	v[0].color = color;
	v[1].color = color;
	v[2].color = color;
	v[3].color = color;

	float tw = (float)Texture_Width(texid);
	float th = (float)Texture_Height(texid);

	float u0 = px / tw;
	float v0 = py / th;
	float u1 = (px + pw) / tw;
	float v1 = (py + ph) / th;

	if (flipX) {
		// u0 u1
		v[0].uv = { u1, v0 };
		v[1].uv = { u0, v0 };
		v[2].uv = { u1, v1 };
		v[3].uv = { u0, v1 };
	} else {
		// 
		v[0].uv = { u0, v0 };
		v[1].uv = { u1, v0 };
		v[2].uv = { u0, v1 };
		v[3].uv = { u1, v1 };
	}

	// 
	g_pContext->Unmap(g_pVertexBuffer, 0);

	// E
	Shader_SetWorldMatrix(XMMatrixIdentity());

	// 
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	// 
	g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//
	Texture_SetTexture(texid);

	// 
	g_pContext->Draw(NUM_VERTEX, 0);
}

