/*****************************************************************//**
 * \file   UIRendererManager.h
 * \brief  UI描画管理クラス
 * 
 * \author 深沢拓矢
 * \date   December 2026
 *********************************************************************/

#pragma once

#include "Interface/ISpriteRendererManager.h"
#include "Interface/ITextRendererManager.h"

enum RenderType
{
	Sprite,
	Text,
};

struct UIRenderCommand
{
	// スプライト用
	ID3D11ShaderResourceView* pSprite;		// スプライト
	RECT srcRect;							// 切り取り領域
	// テキスト用
	DirectX::SpriteFont* pSpriteFont;		// スプライトフォント
	std::wstring text;						// テキスト
	// 共通
	Shader* pixelShader;					// ピクセルシェーダー
	DirectX::SimpleMath::Vector2 position;	// 描画位置
	DirectX::SimpleMath::Color color;		// 色
	float rotate;							// 回転
	DirectX::SimpleMath::Vector2 scale;		// スケール
	DirectX::SimpleMath::Vector2 origin;	// 基準位置
	DirectX::SpriteEffects spriteEffects;	// 反転
	float layerDepth;						// 描画順
	RenderType type;
};

/**
 * \brief UI描画管理クラス
 */
class  UIRendererManager {

	// クラス定数の宣言 -------------------------------------------------
private:

	// データメンバの宣言 -----------------------------------------------
private:

	// 描画命令
	std::vector<UIRenderCommand> m_renderCommand;

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	UIRendererManager();

	// デストラクタ
	~UIRendererManager();

	// 操作
public:

	// 描画
	void Render(
		ID3D11DeviceContext1* context,
		DirectX::SpriteBatch* spriteBatch,
		DirectX::CommonStates* states);

	// スプライトとテキストをまとめた描画命令の構築
	void BuildRenderCommand(
		ISpriteRendererManager* spriteManager,
		ITextRendererManager* textManager);

	// 描画命令のクリア
	void ClearRenderCommnad();

	// 取得/設定
public:

	// 内部実装
private:

};
