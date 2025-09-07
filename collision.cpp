/*=======================================================================


      [collision.cpp]


                                                      Author : Marin
                                                      Date   : 2025/07/03
========================================================================*/
#include "collision.h"
#include "direct3d.h"
#include "texture.h"
#include "shader.h"

using namespace DirectX;

static constexpr int NUM_VERTEX = 5000; // 
static ID3D11Buffer* g_pVertexBuffer = nullptr; // 

// Release
static ID3D11Device* g_pDevice = nullptr;
static ID3D11DeviceContext* g_pContext = nullptr;

static int g_WhiteTexId = -1;

bool Collision_IsOverlapCircle(const Circle& a, const Circle& b)
{
    
    float x1 = b.center.x - a.center.x;
    float y1 = b.center.y - a.center.y;
    
    return (a.radius + b.radius) * (a.radius + b.radius) > (x1 * x1 + y1 * y1);
    

    /*
    XMVECTOR ac = XMLoadFloat2(&a.center);
    XMVECTOR bc = XMLoadFloat2(&b.center);
    XMVECTOR lsq = XMVector2LengthSq(bc - ac);

    return (a.radius + b.radius) * (a.radius + b.radius) > XMVectorGetX(lsq);
    */
}

bool Collision_IsOverlapBox(const Box& a, const Box& b)
{
    float at = a.center.y - a.half_height;
    float ab = a.center.y - a.half_height;
    float al = a.center.x - a.half_width;
    float ar = a.center.x - a.half_width;
    float bt = b.center.y - b.half_height;
    float bb = b.center.y - b.half_height;
    float bl = b.center.x - b.half_width;
    float br = b.center.x - b.half_width;


    return al < br && ar > bl && at < bb && ab > bt;
}

// 
struct Vertex
{
    XMFLOAT3 position; // 
    XMFLOAT4 color;    // 
    XMFLOAT2 texcoord; // UV
};

void Collision_DebugInitialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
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

    g_WhiteTexId = Texture_Load(L"white.png");
}

void Collision_DebugFinalize()
{
    SAFE_RELEASE(g_pVertexBuffer);
}

void Collision_DebugDraw(const Circle& circle, const DirectX::XMFLOAT4 color)
{
    //
    int numVertex = (int)circle.radius * 2.0f * XM_PI + 1;

    // 
    Shader_Begin();

    // 
    D3D11_MAPPED_SUBRESOURCE msr;
    g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

    // 
    Vertex* v = (Vertex*)msr.pData;

    // 
    const float rad = XM_2PI / numVertex;

    for (int i = 0; i < numVertex; i++) {
        v[i].position.x = cosf(rad * i) * circle.radius + circle.center.x;
        v[i].position.y = sinf(rad * i) * circle.radius + circle.center.y;
        v[i].position.z = 0.0f;
        v[i].color = color;
        v[i].texcoord = { 0.0f,0.0f };
    }

    // 
    g_pContext->Unmap(g_pVertexBuffer, 0);

    // 
    Shader_SetWorldMatrix(XMMatrixIdentity());

    // 
    UINT stride = sizeof(Vertex);
    UINT offset = 0;
    g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

    Texture_SetTexture(g_WhiteTexId);

    const float SCREEN_WIDTH = (float)Direct3D_GetBackBufferWidth();
    const float SCREEN_HEIGHT = (float)Direct3D_GetBackBufferHeight();

    // 
    Shader_SetProjectionMatrix(XMMatrixOrthographicOffCenterLH(0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 0.0f, 1.0f));

    // 
    g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_POINTLIST);

    // 
    g_pContext->Draw(numVertex, 0);
}

void Collision_DebugDraw(const Circle& circle, const DirectX::XMFLOAT2& camera_offset, const DirectX::XMFLOAT4 color)
{
    //
    int numVertex = (int)circle.radius * 2.0f * XM_PI + 1;

    // 
    Shader_Begin();

    // 
    D3D11_MAPPED_SUBRESOURCE msr;
    g_pContext->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

    // 
    Vertex* v = (Vertex*)msr.pData;

    // 
    const float rad = XM_2PI / numVertex;

    for (int i = 0; i < numVertex; i++) {
        v[i].position.x = cosf(rad * i) * circle.radius + circle.center.x - camera_offset.x;
        v[i].position.y = sinf(rad * i) * circle.radius + circle.center.y - camera_offset.y;
        v[i].position.z = 0.0f;
        v[i].color = color;
        v[i].texcoord = { 0.0f,0.0f };
    }

    // 
    g_pContext->Unmap(g_pVertexBuffer, 0);

    // 
    Shader_SetWorldMatrix(XMMatrixIdentity());

    // 
    UINT stride = sizeof(Vertex);
    UINT offset = 0;
    g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

    Texture_SetTexture(g_WhiteTexId);

    const float SCREEN_WIDTH = (float)Direct3D_GetBackBufferWidth();
    const float SCREEN_HEIGHT = (float)Direct3D_GetBackBufferHeight();

    // 
    Shader_SetProjectionMatrix(XMMatrixOrthographicOffCenterLH(0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 0.0f, 1.0f));

    // 
    g_pContext->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_POINTLIST);

    // 
    g_pContext->Draw(numVertex, 0);
}

void Collision_DebugDraw(const Box& box)
{
    
}

void Collision_DebugDraw(const Box& box, const DirectX::XMFLOAT2& camera_offset)
{
    
}
