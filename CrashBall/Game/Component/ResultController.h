/*****************************************************************//**
 * \file   ResultController.h
 * \brief  リザルトパネル
 * 
 * \author 深沢拓矢
 * \date   September 2026
 *********************************************************************/

#pragma once

#include "Game/Component/Default/Component.h"
#include "Game/Component/Default/Renderer/TextRenderer.h"
#include "Game/Component/Default/Renderer/SpriteRenderer.h"

#include "Game/Common/Easing.h"
#include "Game/Common/EventTimer.h"

/**
 * @brief リザルトパネル
 */
class  ResultController : public Component {

	// メンバ変数の宣言 -------------------------------------------------

	bool m_isResult = false;

	RectTransform* m_pMinimapTrans = nullptr;			// ミニマップのトランスフォーム
	SpriteRenderer* m_pResultPanelRenderer = nullptr;	// リザルトパネルのスプライトレンダラー

	DirectX::SimpleMath::Vector2 m_minimapPos;	
	DirectX::SimpleMath::Vector2 m_minimapScale;
	float m_resultPanelAlpha;
	float m_minimapEaseTime;

	float m_eventTriggerTime;

	Easing<DirectX::SimpleMath::Vector2> m_easeMinimapPos;
	Easing<DirectX::SimpleMath::Vector2> m_easeMinimapScale;
	Easing<float>						 m_easePanelAlpha;

	// イベントタイマー
	EventTimer m_resultEvent;

	// プロパティの設定
	BeginProperty()
		AddProperty(m_pMinimapTrans,		PropertyType::Component)
		AddProperty(m_minimapPos,			PropertyType::Vector2)
		AddProperty(m_minimapScale,			PropertyType::Vector2)
		AddProperty(m_pResultPanelRenderer, PropertyType::Component)
		AddProperty(m_resultPanelAlpha,		PropertyType::Float)
		AddProperty(m_minimapEaseTime,		PropertyType::Float)
		AddProperty(m_eventTriggerTime,		PropertyType::Float)
	EndProperty()

		// コンポーネント名の設定
	SetCompName("ResultController")

		// メンバ関数の宣言 -------------------------------------------------
		// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	ResultController(IGameObject* gameObject);

	// デストラクタ
	~ResultController() = default;

	// 操作
public:

	// 更新
	void Awake() override;

	// 更新
	void Start(const GameContext& gameContext) override;

	// 更新
	void Update(const GameContext& gameContext) override;

	// リザルトの有効化
	void ActiveResult();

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