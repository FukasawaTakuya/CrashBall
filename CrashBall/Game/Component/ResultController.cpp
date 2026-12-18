/*****************************************************************//**
 * \file   ResultController.cpp
 * \brief  リザルトパネル
 *
 * \author 深沢拓矢
 * \date   September 2026
 *********************************************************************/

#include "pch.h"
#include "ResultController.h"

#include "Game/Framework/Time.h"

RegisterComponent(ResultController)

/**
 * \brief コンストラクタ
 * 
 * \param gameObject コンポーネントを所有するゲームオブジェクト
 */
ResultController::ResultController(IGameObject* gameObject)
	: Component(gameObject)
{
}

/**
 * \brief アタッチ時の処理
 * 
 */
void ResultController::Awake()
{
	// イージングの初期化
	using namespace DirectX::SimpleMath;
	m_easeMinimapPos.Initialize([](const Vector2& s, const Vector2& e, float t) { return Vector2::Lerp(s, e, t); });
	m_easeMinimapScale.Initialize([](const Vector2& s, const Vector2& e, float t) { return Vector2::Lerp(s, e, t); });
	m_easePanelAlpha.Initialize([](const float& s, const float& e, float t) { return std::lerp(s, e, t); });
	m_easeGauge.Initialize([](const float& s, const float& e, float t) { return std::lerp(s, e, t); });

	m_isResult = false;
}

/**
 * \brief 開始処理
 * 
 * \param gameContext ゲーム用のコンテキスト
 */
void ResultController::Start(const GameContext& gameContext)
{
	m_resultEvent.Reset();
}

/**
 * \brief 更新
 * 
 * \param gameContext
 */
void ResultController::Update(const GameContext& gameContext)
{
	if (m_isResult)
	{
		// イージングの実行
		m_easeMinimapPos.DoEase(Time::GetUnscaleElapsedTime());
		m_easeMinimapScale.DoEase(Time::GetUnscaleElapsedTime());
		m_easePanelAlpha.DoEase(Time::GetUnscaleElapsedTime());
		m_easeGauge.DoEase(Time::GetUnscaleElapsedTime());

		// イージングの適用
		m_pMinimapTrans->SetLocalPosition(m_easeMinimapPos.GetValue());
		m_pMinimapTrans->SetLocalScale(m_easeMinimapScale.GetValue());
		m_pResultPanelRenderer->SetAlpha(m_easePanelAlpha.GetValue());
		m_pPlayerGauge->SetFillAmount(m_easeGauge.GetValue());
	}

	// イベントの更新
	m_resultEvent.Tick(Time::GetUnscaleElapsedTime());
}

/**
 * \brief リザルトの有効化
 * 
 */
void ResultController::ActiveResult()
{
	// イベントの設定
	m_resultEvent.SetEvent([&]()
		{
			// 有効化
			m_isResult = true;

			// イージングの設定
			m_easeMinimapPos.Set(Ease::OutCubic, m_pMinimapTrans->GetLocalPosition(), m_minimapPos, m_minimapEaseTime);
			m_easeMinimapScale.Set(Ease::OutCubic, m_pMinimapTrans->GetLocalScale(), m_minimapScale, m_minimapEaseTime);
			m_easePanelAlpha.Set(Ease::OutCubic, m_pResultPanelRenderer->GetColor().w, m_resultPanelAlpha, m_minimapEaseTime);

			// ゲージのイージング設定
			int totalPixel = m_pStageController->GetTotalPixelCount();
			auto& pixelCount = m_pStageController->GetPixelCount();
			m_easeGauge.Set(Ease::OutCubic, 0.0f, (float)pixelCount[0] / totalPixel, m_minimapEaseTime);
		}, m_eventTriggerTime);

	// イベント発火
	m_resultEvent.TriggerEvent();
}
