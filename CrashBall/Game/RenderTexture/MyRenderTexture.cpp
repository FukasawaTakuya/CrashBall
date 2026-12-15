/*****************************************************************//**
 * \file   MyRenderTexture.cpp
 * \brief  レンダーテキスチャ生成クラス
 *
 * \author 深沢拓矢
 * \date   July 2026
 *********************************************************************/

#include "pch.h"
#include "MyRenderTexture.h"
#include "Game/Common/Screen.h"

using namespace DirectX;

/**
 * \brief コンストラクタ
 * 
 * \param format フォーマット
 * \param isForward フォワードレンダリングを行うか
 * \param isDepth 深度チェックを行うか
 * \param isNormal 法線情報を保存するか
 */
MyRenderTexture::MyRenderTexture(
    DXGI_FORMAT format 
    , bool isForward, bool isDepth, bool isNormal)
    : m_renderTexture(std::make_unique<DX::RenderTexture>(format, isForward, isDepth, isNormal))
    , m_isForward(isForward)
    , m_isDepth(isDepth)
    , m_isNormal(isNormal)
{
}

/**
 * \brief 描画開始
 * 
 * \param context コンテキスト
 */
void MyRenderTexture::Begin(ID3D11DeviceContext1* context)
{
    auto renderTargetView = m_renderTexture->GetRenderTargetView();
    auto depthStencil     = m_renderTexture->GetDepthStencilView();

    context->RSSetViewports(1, &m_viewport);

    float clearColor[] = { 0.0f, 0.0f, 0.0f, 0.0f };

    // フォワードレンダリングを行うときはクリア
    if (m_isForward)
    {
        context->ClearRenderTargetView(
            renderTargetView,
            clearColor);
    }
    else
    {
        renderTargetView = nullptr;
    }

    // 深度チェックを行うときはクリア
    if (m_isDepth)
    {
        context->ClearDepthStencilView(
            depthStencil,
            D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
            1.0f,
            0);
    }
    else
    {
        depthStencil = nullptr;
    }

    context->OMSetRenderTargets(
        1,
        &renderTargetView,
        depthStencil);
}

/**
 * \brief 描画終了
 * 
 * \param context デバイスコンテキスト
 * \param dsv 深度ステンシルビュー
 * \param backRtv バックレンダーターゲット
 */
void MyRenderTexture::End(
    ID3D11DeviceContext1* context,
    ID3D11DepthStencilView* dsv,
    ID3D11RenderTargetView* const backRtv)
{
    context->OMSetRenderTargets(
        1,
        &backRtv,
        dsv);
}

/**
 * \brief CreateWindowSizeDependentResourcesで呼ぶ用
 * 
 * \param rect
 */
void MyRenderTexture::SetWindowSizeDependend(const RECT& rect)
{
    if (m_isWindow)
    {
        SetWindow(rect);
    }
    else
    {
        SizeResources(m_width, m_height);
    }
}

// ====================== RenderTextureのラッパー ======================= //

void MyRenderTexture::SetDevice(ID3D11Device* device)
{
    m_renderTexture->SetDevice(device);
}

void MyRenderTexture::SizeResources(size_t width, size_t height)
{
    m_width  = width;
    m_height = height;

    m_renderTexture->SizeResources(m_width, m_height);

    // ビューポートの作成
    m_viewport.TopLeftX = 0.0f;
    m_viewport.TopLeftY = 0.0f;
    m_viewport.Width    = m_width;
    m_viewport.Height   = m_height;
    m_viewport.MinDepth = 0.0f;
    m_viewport.MaxDepth = 1.0f;

    m_isWindow = false;
}

void MyRenderTexture::ReleaseDevice()
{
    m_renderTexture->ReleaseDevice();
}

void MyRenderTexture::SetWindow(const RECT& rect)
{
    m_renderTexture->SetWindow(rect);

    // ビューポートの作成
    m_viewport.TopLeftX = 0.0f;
    m_viewport.TopLeftY = 0.0f;
    m_viewport.Width    = rect.right;
    m_viewport.Height   = rect.bottom;
    m_viewport.MinDepth = 0.0f;
    m_viewport.MaxDepth = 1.0f;

    m_isWindow = true;
}
