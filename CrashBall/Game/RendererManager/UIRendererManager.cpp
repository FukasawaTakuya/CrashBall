/*****************************************************************//**
 * \file   UIRendererManager.cpp
 * \brief  UI描画管理クラス
 *
 * \author 深沢拓矢
 * \date   December 2026
 *********************************************************************/

#include "pch.h"
#include "UIRendererManager.h"

#include "Game/Common/Screen.h"

using namespace DirectX;

/**
 * \brief コンストラクタ
 * 
 */
UIRendererManager::UIRendererManager()
{
}

/**
 * \brief デストラクタ
 * 
 */
UIRendererManager::~UIRendererManager()
{
}

/**
 * \brief 描画
 * \param context コンテキスト
 * \param spriteBatch スプライトバッチ
 * \param states コモンステート
 */
void UIRendererManager::Render(
	ID3D11DeviceContext1* context,
	DirectX::SpriteBatch* spriteBatch,
	DirectX::CommonStates* states)
{
	Shader* pixelShader = nullptr;

	spriteBatch->Begin(
		DX11::SpriteSortMode_Immediate, 
		states->AlphaBlend(),
		nullptr,
		nullptr,
		nullptr,
		[&pixelShader, &context]()
		{
			//if (pixelShader != nullptr && pixelShader->IsHasShader())
			//{
			//	pixelShader->Bind(context);
			//}
		});

	for (auto& renderCommand : m_renderCommand)
	{
		// スプライト描画
		if (renderCommand.type == RenderType::Sprite)
		{
			if (renderCommand.pSprite == nullptr) continue;

			if (renderCommand.pixelShader->IsHasShader())
			{
				renderCommand.pixelShader->Bind(context);
			}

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
		else if (renderCommand.type == RenderType::Text)
		{
			if (renderCommand.pSpriteFont == nullptr) continue;

			if (renderCommand.pixelShader->IsHasShader())
			{
				renderCommand.pixelShader->Bind(context);
			}

			renderCommand.pSpriteFont->DrawString(
				spriteBatch,
				renderCommand.text.c_str(),
				renderCommand.position * Screen::GetScreenRate(),
				renderCommand.color.ToVector4(),
				renderCommand.rotate,
				renderCommand.origin,
				renderCommand.scale * Screen::GetScreenRate(),
				SpriteEffects_None,
				renderCommand.layerDepth
			);
		}
	}

	spriteBatch->End();
}

/**
 * \brief スプライトとテキストをまとめた描画命令の構築
 * 
 * \param spriteManager スプライト描画管理クラス
 * \param textManager テキスト描画管理クラス
 */
void UIRendererManager::BuildRenderCommand(
	ISpriteRendererManager* spriteManager, 
	ITextRendererManager* textManager)
{
	for (auto& renderCmd : spriteManager->GetRenderCommand())
	{
		m_renderCommand.emplace_back(
			renderCmd.pSprite,
			renderCmd.srcRect,
			nullptr,
			L"",
			renderCmd.pixelShader,
			renderCmd.position,
			renderCmd.color,
			renderCmd.rotate,
			renderCmd.scale,
			renderCmd.origin,
			renderCmd.spriteEffects,
			renderCmd.layerDepth,
			RenderType::Sprite);
	}

	for (auto& renderCmd : textManager->GetRenderCommand())
	{
		m_renderCommand.emplace_back(
			nullptr,
			RECT{},
			renderCmd.pSpriteFont,
			renderCmd.text,
			renderCmd.pixelShader,
			renderCmd.position,
			renderCmd.color,
			renderCmd.rotate,
			renderCmd.scale,
			renderCmd.origin,
			SpriteEffects_None,
			renderCmd.layerDepth,
			RenderType::Text);
	}

	// 昇順にソート
	std::ranges::sort(m_renderCommand,
		[](UIRenderCommand& cmd1, UIRenderCommand& cmd2)
		{
			return cmd1.layerDepth < cmd2.layerDepth;
		});
}

/**
 * \brief 描画命令のクリア
 * 
 */
void UIRendererManager::ClearRenderCommnad()
{
	m_renderCommand.clear();
}
