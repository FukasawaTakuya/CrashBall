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
#include "Game/Component/Stage/StageController.h"

#include "Game/Common/Easing.h"
#include "Game/Common/EventTimer.h"

/**
 * @brief リザルトパネル
 */
class  ResultController : public Component {

	// メンバ変数の宣言 -------------------------------------------------

	bool m_isResult = false;	// 有効フラグ

	RectTransform* m_pMinimapTrans				= nullptr;	// ミニマップのトランスフォーム
	SpriteRenderer* m_pResultPanelRenderer		= nullptr;	// リザルトパネルのスプライトレンダラー
	const StageController* m_pStageController	= nullptr;	// ステージ操作コンポーネント

	SpriteRenderer* m_pPlayerGauge = nullptr;
	SpriteRenderer* m_pEnemyGauge1 = nullptr;
	SpriteRenderer* m_pEnemyGauge2 = nullptr;
	SpriteRenderer* m_pEnemyGauge3 = nullptr;

	DirectX::SimpleMath::Vector2 m_minimapPos;	// ミニマップの移動先
	DirectX::SimpleMath::Vector2 m_minimapScale;// ミニマップのスケール
	float m_resultPanelAlpha;	// パネルの透明度
	float m_minimapEaseTime;	// イージング時間

	float m_eventTriggerTime;	// イベント発火時間

	Easing<DirectX::SimpleMath::Vector2> m_easeMinimapPos;		// ミニマップの位置のイージング
	Easing<DirectX::SimpleMath::Vector2> m_easeMinimapScale;	// ミニマップのスケールのイージング
	Easing<float>						 m_easePanelAlpha;		// パネルの透明度のイージング
	Easing<float>						 m_easeGauge;			// ゲージのイージング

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
		AddProperty(m_pStageController,		PropertyType::Component)
		AddProperty(m_pPlayerGauge,			PropertyType::Component)
		AddProperty(m_pEnemyGauge1,			PropertyType::Component)
		AddProperty(m_pEnemyGauge2,			PropertyType::Component)
		AddProperty(m_pEnemyGauge3,			PropertyType::Component)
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