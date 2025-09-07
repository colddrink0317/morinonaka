/*==============================================================================

   |S` [polygon.cpp]
														 Author : Youhei Sato
														 Date   : 2025/05/15
--------------------------------------------------------------------------------

==============================================================================*/
#include <d3d11.h>
#include <DirectXMath.h>
#include "DirectXTex.h"
using namespace DirectX;
#include "direct3d.h"
#include "shader.h"
#include "debug_ostream.h"


static constexpr int NUM_VERTEX = 4; // _


static ID3D11Buffer* g_pVertexBuffer = nullptr; // _obt@
static ID3D11ShaderResourceView* g_pTexture = nullptr; //texture

// IOBReleasesvB
static ID3D11Device* g_pDevice = nullptr;
static ID3D11DeviceContext* g_pContext = nullptr;

static int g_NumVertex = 0;
static float g_Radius = 100.0f;
static float g_Cx = 0.0f;
static float g_Cy = 0.0f;

// Vertex structure  
struct Vertex
{
	XMFLOAT3 position; // Position
	XMFLOAT4 color;    // Color
	XMFLOAT2 texcoord; // UV coordinates
};


void Polygon_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	// foCXfoCXReLXg`FbN
	if (!pDevice || !pContext) {
		hal::dout << "Polygon_Initialize() : ^foCXReLXgs" << std::endl;
		return;
	}

	// foCXfoCXReLXg
	g_pDevice = pDevice;
	g_pContext = pContext;

	//vZyI
	g_NumVertex = static_cast<int>(g_Radius * 2.0f * XM_PI);

	// _obt@
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(Vertex) * g_NumVertex;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	g_pDevice->CreateBuffer(&bd, NULL, &g_pVertexBuffer);

	TexMetadata metadata;
	ScratchImage image;

	LoadFromWICFile(L"fufu.png", WIC_FLAGS_NONE, &metadata, image);
	HRESULT hr = CreateShaderResourceView(g_pDevice,
		image.GetImages(), image.GetImageCount(), metadata, &g_pTexture);

	if (FAILED(hr)) {
		MessageBox(nullptr, "eNX`s", "G[", MB_OK | MB_ICONERROR);
	}
}


void Polygon_Finalize(void)
{
	SAFE_RELEASE(g_pTexture);
	SAFE_RELEASE(g_pVertexBuffer);
}

void Polygon_Draw(void)
{
	// VF[_[`pCvC
	Shader_Begin();

	// _obt@bN
	D3D11_MAPPED_SUBRESOURCE msr;
	g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	// _obt@z|C^
	Vertex* v = (Vertex*)msr.pData;

	// _
	const float SCREEN_WIDTH = (float)Direct3D_GetBackBufferWidth();
	const float SCREEN_HEIGHT = (float)Direct3D_GetBackBufferHeight();

	const float rad = XM_2PI / g_NumVertex;
	
	for (int i = 0; i < g_NumVertex; i++) {
		v[i].position.x = cosf(rad * i) * g_Radius + g_Cx;
		v[i].position.y = sinf(rad * i) * g_Radius + g_Cy;
		v[i].position.z = 0.0f;
		v[i].color = { 1.0f,1.0f,1.0f,1.0f };
		v[i].texcoord = { 0.0f,0.0f };
	}
	
	// _obt@bN
	g_pContext->Unmap(g_pVertexBuffer, 0);

	// _obt@`pCvC
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	// _VF[_[s
	Shader_SetProjectionMatrix(XMMatrixOrthographicOffCenterLH(0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 0.0f, 1.0f));

	// v~eBug|W
	g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_POINTLIST);

	// |S`s
	g_pContext->Draw(g_NumVertex, 0);
}
