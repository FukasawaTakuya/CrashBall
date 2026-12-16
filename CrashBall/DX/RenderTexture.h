//--------------------------------------------------------------------------------------
// File: RenderTexture.h
//
// Helper for managing offscreen render targets
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//-------------------------------------------------------------------------------------

/*****************************************************************//**
 * \brief 深度ステンシルビューやフラグ、関連処理を追加
 *
 * \author 深沢拓矢
 * \date   December 2026
 *********************************************************************/

#pragma once

#include <cstddef>

#include <wrl/client.h>

#include <DirectXMath.h>

namespace DX
{
    class RenderTexture
    {
    public:
        explicit RenderTexture(DXGI_FORMAT format, bool isForward, bool isDepth, bool isNormal) noexcept;

        RenderTexture(RenderTexture&&) = default;
        RenderTexture& operator= (RenderTexture&&) = default;

        RenderTexture(RenderTexture const&) = delete;
        RenderTexture& operator= (RenderTexture const&) = delete;

        void SetDevice(_In_ ID3D11Device* device);

        void SizeResources(size_t width, size_t height);

        void ReleaseDevice() noexcept;

        void SetWindow(const RECT& rect);

        ID3D11Texture2D* GetRenderTarget() const noexcept { return m_renderTarget.Get(); }
        ID3D11RenderTargetView* GetRenderTargetView() const noexcept { return m_renderTargetView.Get(); }
        ID3D11ShaderResourceView* GetShaderResourceView() const noexcept { return m_shaderResourceView.Get(); }
        ID3D11DepthStencilView* GetDepthStencilView() const noexcept { return m_depthSetncilView.Get(); }
        ID3D11ShaderResourceView* GetDepthStencilSrv() const noexcept { return m_depthStencilSrv.Get(); }

        DXGI_FORMAT GetFormat() const noexcept { return m_format; }

    private:
        Microsoft::WRL::ComPtr<ID3D11Device>                m_device;
        Microsoft::WRL::ComPtr<ID3D11Texture2D>             m_renderTarget;
        Microsoft::WRL::ComPtr<ID3D11RenderTargetView>      m_renderTargetView;
        Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>    m_shaderResourceView;
        Microsoft::WRL::ComPtr<ID3D11Texture2D>             m_depthStencil;
        Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>    m_depthStencilSrv;
        Microsoft::WRL::ComPtr<ID3D11DepthStencilView>      m_depthSetncilView;

        Microsoft::WRL::ComPtr<ID3D11Texture2D>             m_normalRenderTarget;
        Microsoft::WRL::ComPtr<ID3D11RenderTargetView>      m_normalRenderTagetView;


        DXGI_FORMAT                                         m_format;

        size_t                                              m_width;
        size_t                                              m_height;

        bool m_isForward = false;	// フォワードレンダリング情報
        bool m_isDepth = false;	    // 深度情報
        bool m_isNormal = false;	// 法線情報

    };
}