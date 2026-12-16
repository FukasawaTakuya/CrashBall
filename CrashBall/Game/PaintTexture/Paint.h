#pragma once

#include "Game/ServiceLocator/ServiceLocator.h"
#include "Game/ServiceLocator/IPaintTexture.h"

namespace Paint
{
	// 色を塗る
	inline void Paint(
		const DirectX::SimpleMath::Vector2& position,
		const DirectX::SimpleMath::Color& color,
		float scale,
		int id)
	{
		IPaintTexture* paintTexture = ServiceLocator::Get<IPaintTexture>();
		if (paintTexture != nullptr)
		{
			paintTexture->RegisterRenderCommnad(position, color, scale, id);
		}
	}

	// ペイントのクリア
	inline void ClearPaint()
	{
		IPaintTexture* paintTexture = ServiceLocator::Get<IPaintTexture>();
		if (paintTexture != nullptr)
		{
			paintTexture->ClearPaint();
		}
	}

	// ペイントテクスチャのの取得
	inline ID3D11ShaderResourceView* GetPaintTexture()
	{
		IPaintTexture* paintTexture = ServiceLocator::Get<IPaintTexture>();
		if (paintTexture != nullptr)
		{
			return paintTexture->GetPaintTexture();
		}
		else return nullptr;
	}

	// レンダーターゲットの取得
	inline ID3D11Texture2D* GetPaintRenderTarget()
	{
		IPaintTexture* paintTexture = ServiceLocator::Get<IPaintTexture>();
		if (paintTexture != nullptr)
		{
			return paintTexture->GetRenderTarget();
		}
		else return nullptr;

	}
}
