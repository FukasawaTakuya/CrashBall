/*****************************************************************//**
 * \file   RenderTexture.h
 * \brief  レンダーテクスチャ管理関数をまとめたヘッダーファイル
 * 
 * \author 深沢拓矢
 * \date   October 2026
 *********************************************************************/

#pragma once

#include "Game/ServiceLocator/IRenderTargetManager.h"
#include "Game/ServiceLocator/ServiceLocator.h"

namespace RenderTexture
{
	// レンダーテクスチャの作成
	inline MyRenderTexture* CreateRenderTexture(
		DXGI_FORMAT format = DXGI_FORMAT_B8G8R8A8_UNORM, 
		bool isForward = false, bool isDepth = true, bool isNormal = false)
	{
		IRenderTargetManager* renderTargetManager = ServiceLocator::Get<IRenderTargetManager>();

		if (renderTargetManager != nullptr)
		{
			return renderTargetManager->CreateRenderTexture(format, isForward, isDepth, isNormal);
		}
		else
		{
			return nullptr;
		}
	}

	// カスタムレンダーテクスチャの作成
	inline MyRenderTexture* CreateCustomRenderTexture(
		DXGI_FORMAT format = DXGI_FORMAT_B8G8R8A8_UNORM, 
		bool isForward = false, bool isDepth = true, bool isNormal = false)
	{
		IRenderTargetManager* renderTargetManager = ServiceLocator::Get<IRenderTargetManager>();

		if (renderTargetManager != nullptr)
		{
			return renderTargetManager->CreateCustomRenderTexture(format, isForward, isDepth, isNormal);
		}
		else
		{
			return nullptr;
		}
	}

	// レンダーテクスチャの削除
	inline void DeleteRenderTexture(MyRenderTexture* renderTexture)
	{
		IRenderTargetManager* renderTargetManager = ServiceLocator::Get<IRenderTargetManager>();

		if (renderTargetManager != nullptr)
		{
			renderTargetManager->DeleteRenderTexture(renderTexture);
		}
	}
}
