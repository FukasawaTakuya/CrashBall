#include "pch.h"
#include "SpriteRendererManager.h"
#include <Game/Common/Screen.h>

using namespace DirectX;

/**
 * \brief コンストラクタ
 * 
 */
SpriteRendererManager::SpriteRendererManager()
{
}

/**
 * \brief デストラクタ
 * 
 */
SpriteRendererManager::~SpriteRendererManager()
{
}

/**
 * \brief 描画
 * 
 */
void SpriteRendererManager::Render(DirectX::SpriteBatch* spriteBatch)
{
	// 描画命令のソート
	std::ranges::sort(m_renderCommand, 
		[](SpriteRenderCommand& cmd1, SpriteRenderCommand& cmd2)
		{
			return cmd1.layerDepth < cmd2.layerDepth;
		});

	for (auto& renderCommand : m_renderCommand)
	{
		if (renderCommand.pSprite == nullptr) continue;

		spriteBatch->Draw(
			renderCommand.pSprite,
			renderCommand.position * Screen::GetScreenRate(),
			&renderCommand.srcRect,
			renderCommand.color,
			renderCommand.rotate,
			renderCommand.origin,
			renderCommand.scale * Screen::GetScreenRate(),
			renderCommand.spriteEffects,
			renderCommand.layerDepth
		);
	}
}

/**
 * \brief 描画命令の登録
 * 
 * \param pSprite スプライト
 * \param pixelShader ピクセルシェーダー
 * \param position 描画位置
 * \param color 色
 * \param rotate 回転
 * \param scale スケール
 * \param origin 基準位置
 * \param layerDepth 描画順
 */
void SpriteRendererManager::RegisterRenderCommand(
	ID3D11ShaderResourceView* pSprite,
	Shader* pixelShader,
	const DirectX::SimpleMath::Vector2& position,
	const RECT& srcRect,
	const DirectX::SimpleMath::Color& color,
	float rotate,
	float scale,
	const DirectX::SimpleMath::Vector2& origin,
	DirectX::SpriteEffects spriteEffects,
	float layerDepth)
{
	RegisterRenderCommand(
		pSprite,
		pixelShader,
		position, 
		srcRect,
		color, 
		rotate, 
		SimpleMath::Vector2(scale, scale), 
		origin, 
		spriteEffects,
		layerDepth);
}

/**
 * \brief 描画命令の登録
 *
 * \param pSprite スプライト
 * \param pixelShader ピクセルシェーダー
 * \param position 描画位置
 * \param color 色
 * \param rotate 回転
 * \param scale スケール
 * \param origin 基準位置
 * \param layerDepth 描画順
 */
void SpriteRendererManager::RegisterRenderCommand(
	ID3D11ShaderResourceView* pSprite, 
	Shader* pixelShader,
	const DirectX::SimpleMath::Vector2& position,
	const RECT& srcRect,
	const DirectX::SimpleMath::Color& color,
	float rotate, 
	const DirectX::SimpleMath::Vector2& scale, 
	const DirectX::SimpleMath::Vector2& origin, 
	DirectX::SpriteEffects spriteEffects,
	float layerDepth)
{
	m_renderCommand.emplace_back(
		pSprite, 
		pixelShader,
		position,
		srcRect,
		color, 
		rotate, 
		scale, 
		origin, 
		spriteEffects,
		layerDepth);
}

void SpriteRendererManager::ClearRenderCommand()
{
	m_renderCommand.clear();
}

/**
 * \brief スプライトバッチの作成
 * 
 * \param context デバイスコンテキスト
 */
void SpriteRendererManager::Create(ID3D11DeviceContext1* context)
{
	m_spriteBatch = std::make_unique<SpriteBatch>(context);
}
