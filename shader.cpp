/*==============================================================================

   VF[_[ [shader.cpp]
														 Author : Youhei Sato
														 Date   : 2025/05/15
--------------------------------------------------------------------------------

==============================================================================*/
#include <d3d11.h>
#include <DirectXMath.h>
using namespace DirectX;
#include "direct3d.h"
#include "debug_ostream.h"
#include <fstream>
#include "shader.h"


static ID3D11VertexShader* g_pVertexShader = nullptr;
static ID3D11InputLayout* g_pInputLayout = nullptr;
static ID3D11Buffer* g_pVSConstantBuffer0 = nullptr; //obt@b0
static ID3D11Buffer* g_pVSConstantBuffer1 = nullptr; //obt@b1
static ID3D11PixelShader* g_pPixelShader = nullptr;
static ID3D11SamplerState* g_pSamplerState = nullptr;

// IOBReleasesvB
static ID3D11Device* g_pDevice = nullptr;
static ID3D11DeviceContext* g_pContext = nullptr;


bool Shader_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	HRESULT hr; // li[p

	// foCXfoCXReLXg`FbN
	if (!pDevice || !pContext) {
		hal::dout << "Shader_Initialize() : ^foCXReLXgs" << std::endl;
		return false;
	}

	// foCXfoCXReLXg
	g_pDevice = pDevice;
	g_pContext = pContext;


	// ORpC_VF[_[
	std::ifstream ifs_vs("shader_vertex_2d.cso", std::ios::binary);

	if (!ifs_vs) {
		MessageBox(nullptr, "_VF[_[s\n\nshader_vertex_2d.cso", "G[", MB_OK);
		return false;
	}

	// t@CTCY
	ifs_vs.seekg(0, std::ios::end); // t@C|C^
	std::streamsize filesize = ifs_vs.tellg(); // t@C|C^uit@CTCYj
	ifs_vs.seekg(0, std::ios::beg); // t@C|C^

	// oCif[^i[obt@m
	unsigned char* vsbinary_pointer = new unsigned char[filesize];
	
	ifs_vs.read((char*)vsbinary_pointer, filesize); // oCif[^
	ifs_vs.close(); // t@C

	// _VF[_[
	hr = g_pDevice->CreateVertexShader(vsbinary_pointer, filesize, nullptr, &g_pVertexShader);

	if (FAILED(hr)) {
		hal::dout << "Shader_Initialize() : _VF[_[s" << std::endl;
		delete[] vsbinary_pointer; // [NoCif[^obt@
		return false;
	}


	// _CAEg`
	D3D11_INPUT_ELEMENT_DESC layout[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,       0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT,    0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,          0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	UINT num_elements = ARRAYSIZE(layout); // zvf

	// _CAEg
	hr = g_pDevice->CreateInputLayout(layout, num_elements, vsbinary_pointer, filesize, &g_pInputLayout);

	delete[] vsbinary_pointer; // oCif[^obt@

	if (FAILED(hr)) {
		hal::dout << "Shader_Initialize() : _CAEgs" << std::endl;
		return false;
	}


	// _VF[_[pobt@
	D3D11_BUFFER_DESC buffer_desc{};
	buffer_desc.ByteWidth = sizeof(XMFLOAT4X4); // obt@TCY
	buffer_desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER; // oChtO

	g_pDevice->CreateBuffer(&buffer_desc, nullptr, &g_pVSConstantBuffer0);
	g_pDevice->CreateBuffer(&buffer_desc, nullptr, &g_pVSConstantBuffer1);


	// ORpCsNZVF[_[
	std::ifstream ifs_ps("shader_pixel_2d.cso", std::ios::binary);
	if (!ifs_ps) {
		MessageBox(nullptr, "sNZVF[_[s\n\nshader_pixel_2d.cso", "G[", MB_OK);
		return false;
	}

	ifs_ps.seekg(0, std::ios::end);
	filesize = ifs_ps.tellg();
	ifs_ps.seekg(0, std::ios::beg);

	unsigned char* psbinary_pointer = new unsigned char[filesize];
	ifs_ps.read((char*)psbinary_pointer, filesize);
	ifs_ps.close();

	// sNZVF[_[
	hr = g_pDevice->CreatePixelShader(psbinary_pointer, filesize, nullptr, &g_pPixelShader);

	delete[] psbinary_pointer; // oCif[^obt@

	if (FAILED(hr)) {
		hal::dout << "Shader_Initialize() : sNZVF[_[s" << std::endl;
		return false;
	}

	//SamplerState
	D3D11_SAMPLER_DESC sampler_desc{};

	//tB^O
	sampler_desc.Filter = D3D11_FILTER_MINIMUM_MIN_MAG_MIP_POINT;

	//UVQOiUV
	sampler_desc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
	sampler_desc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
	sampler_desc.BorderColor[0] = 0.0f;
	sampler_desc.BorderColor[1] = 0.0f;
	sampler_desc.BorderColor[2] = 0.0f;
	sampler_desc.BorderColor[3] = 0.0f;

	sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	sampler_desc.MipLODBias = 0;
	sampler_desc.MaxAnisotropy = 8;
	sampler_desc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	sampler_desc.MinLOD = 0;
	sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;

	g_pDevice->CreateSamplerState(&sampler_desc, &g_pSamplerState);

	return true;
}

void Shader_Finalize()
{
	SAFE_RELEASE(g_pSamplerState);
	SAFE_RELEASE(g_pPixelShader);
	SAFE_RELEASE(g_pVSConstantBuffer0);
	SAFE_RELEASE(g_pVSConstantBuffer1);
	SAFE_RELEASE(g_pInputLayout);
	SAFE_RELEASE(g_pVertexShader);
}

void Shader_SetWorldMatrix(const DirectX::XMMATRIX& matrix)
{
	// obt@i[ps\`
	XMFLOAT4X4 transpose;

	// s]uobt@i[ps
	XMStoreFloat4x4(&transpose, XMMatrixTranspose(matrix));

	// obt@sZbg
	g_pContext->UpdateSubresource(g_pVSConstantBuffer1, 0, nullptr, &transpose, 0, 0);
}

void Shader_SetProjectionMatrix(const DirectX::XMMATRIX& matrix)
{
	// obt@i[ps\`
	XMFLOAT4X4 transpose;

	// s]uobt@i[ps
	XMStoreFloat4x4(&transpose, XMMatrixTranspose(matrix));

	// obt@sZbg
	g_pContext->UpdateSubresource(g_pVSConstantBuffer0, 0, nullptr, &transpose, 0, 0);
}

void Shader_Begin()
{
	// _VF[_[sNZVF[_[`pCvC
	g_pContext->VSSetShader(g_pVertexShader, nullptr, 0);
	g_pContext->PSSetShader(g_pPixelShader, nullptr, 0);

	// _CAEg`pCvC
	g_pContext->IASetInputLayout(g_pInputLayout);

	// obt@`pCvC
	g_pContext->VSSetConstantBuffers(0, 1, &g_pVSConstantBuffer0);
	g_pContext->VSSetConstantBuffers(1, 1, &g_pVSConstantBuffer1);

	//SamplerState`pCvC
	g_pContext->PSSetSamplers(0, 1, &g_pSamplerState);
}
