/*****************************************************************//**
 * \file   PaintGaugeController.h
 * \brief  床メッシュゲージ操作コンポーネント
 * 
 * \author 深沢拓矢
 * \date   June 2026
 *********************************************************************/

#pragma once

#include "Game/Component/Default/Component.h"

#include "Game/Component/Default/Renderer/SpriteRenderer.h"
#include "Game/Component/Default/Physics/RectTransform.h"
#include "Game/Component/Default/Renderer/TextRenderer.h"

#include "Game/Common/Screen.h"
#include "Game/Component/Default/UI/SliderController.h"
#include "Game/Component/Stage/StageController.h"


/**
 * @brief 床メッシュゲージ操作コンポーネント
 */
class  PaintGaugeController : public Component {

	// メンバ変数の宣言 -----------------------------------------------
private:

	const StageController* m_pStageController = nullptr;	// 面の数取得用

	SpriteRenderer*		m_spriteRenderer	= nullptr;	// コンポーネントのキャッシュ
	Shader*				m_pixelShader		= nullptr;	// ピクセルシェーダーのキャッシュ
	ConstantBufferInfo* m_paintInfoCbuffer	= nullptr;	// 定数バッファ情報のキャッシュ

	std::array<float, 4> m_gaugeThreshold;	// ゲージの割合

	// プロパティの設定
	BeginProperty()
		AddProperty(m_pStageController	, PropertyType::Component)
	EndProperty()

	// コンポーネント名の設定
	SetCompName("PaintGaugeController")


	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	PaintGaugeController(IGameObject* gameObject);

	// デストラクタ
	~PaintGaugeController() = default;

	// 操作
public:

	// アタッチ時の処理
	void Awake() override;

	// 開始処理
	void Start(const GameContext& gameContext) override;

	// 更新
	void Update(const GameContext& gameContext) override;


	// 取得/設定
public:

	// 内部実装
private:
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