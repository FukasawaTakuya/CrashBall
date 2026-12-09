/*****************************************************************//**
 * \file   TextRenderer.h
 * \brief  テキスト描画コンポーネント
 * 
 * \author 深沢拓矢
 * \date   June 2026
 *********************************************************************/

#pragma once

#include "Game/Component/Default/Component.h"
#include "Game/Component/Default/Physics/RectTransform.h"

#include "Game/Context/RenderContext.h"
#include "Game/Context/ResourceContext.h"

/**
 * @brief テキスト描画コンポーネント
 */
class  TextRenderer : public Component {

	// メンバ変数の宣言 -----------------------------------------------
private:

	DirectX::SpriteFont* m_pSpriteFont = nullptr;					// スプライトフォント
	std::wstring m_text;											// テキスト
	DirectX::SimpleMath::Color m_color = {1.0f, 1.0f, 1.0f, 1.0f };	// 色
	float m_fontScale = 1.0f;										// フォントのスケール
	float m_width = 0.0f;											// 横幅
	float m_height = 0.0f;											// 縦幅
	float m_layerDepth = 0.0f;										// 描画順

	std::unique_ptr<Shader> m_pixelShader;	// ピクセルシェーダー

	std::string m_fontKey;			// スプライトフォントのキー
	std::string m_pixelShaderKey;	// シェーダーのキー

	RectTransform* m_rectTransform = nullptr;	// トランスフォームのキャッシュ

	// プロパティの設定
	BeginProperty()
		AddProperty(m_text,				PropertyType::String)
		AddProperty(m_pixelShaderKey,	PropertyType::String)
		AddProperty(m_color,			PropertyType::Color)
		AddProperty(m_fontScale,		PropertyType::Float)
		AddProperty(m_layerDepth,		PropertyType::Float)
		AddProperty(m_fontKey,			PropertyType::String)
	EndProperty()

	// コンポーネント名の設定
	SetCompName("TextRenderer")


	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	TextRenderer(IGameObject* gameObject);

	// デストラクタ
	~TextRenderer() = default;

	// 操作
public:

	// アタッチ時の処理
	void Awake() override; 

	// 描画
	void Render(const RenderContext& renderContext) override;

	// リソースの設定
	void SetDeviceResource(const ResourceContext& resourceContext) override
	{
		m_pSpriteFont = resourceContext.textManager->GetSpriteFont(m_fontKey);

		// テキストサイズを求める
		CalcTextSize();

		// シェーダーの設定
		m_pixelShader->SetShader(resourceContext.shaderManager->GetShaderInfo(m_pixelShaderKey));
	}

	// 取得/設定
public:

	// スプライトフォントのキーの取得 
	std::string GetFontKey() const
	{
		return m_fontKey;
	}

	// スプライトフォントの設定
	void SetSpriteFont(const ITextManager* textManager)
	{
		m_pSpriteFont = textManager->GetSpriteFont(m_fontKey);

		// テキストサイズを求める
		CalcTextSize();
	}

	// 描画順の設定
	void SetLayerDepth(float layerDepth)
	{
		m_layerDepth = layerDepth;
	}

	// 色の設定
	void SetColor(const DirectX::SimpleMath::Color& color)
	{
		m_color = color;
	}

	// フォントのスケールの設定
	void SetFontScale(float fontScale)
	{
		m_fontScale = fontScale;
	}

	// テキストの設定
	void SetText(const std::wstring& text)
	{
		m_text = text;

		if (m_pSpriteFont == nullptr) return;

		CalcTextSize();
	}

	// 書式付のテキストの設定
	template<typename... Args>
	void SetText(
		std::wformat_string<Args...> format, 
		Args&&... args)
	{
		SetText(std::format(format, std::forward<Args>(args)...));
	}

	// スプライトフォントのキーの設定
	void SetFontKey(const std::string& fontKey)
	{
		m_fontKey = fontKey;
	}

	// 内部実装
private:

	// 変更されたとき実行する関数
	void EditedFunc(const ResourceContext& resourceContext) override
	{
		SetDeviceResource(resourceContext);
	}

	// テキストのサイズを求める
	void CalcTextSize()
	{
		if (m_pSpriteFont != nullptr)
		{
			DirectX::SimpleMath::Vector2 textSize = m_pSpriteFont->MeasureString(m_text.c_str());
			m_width = textSize.x;
			m_height = textSize.y;
		}
	}

	// プロパティの取得
	virtual const std::vector<PropertyInfo>& GetProperties() const override
	{
		return m_properties;
	}

	// コンポーネント名の取得
	virtual std::string GetCompName() const override
	{
		return m_compName;
	}
};
