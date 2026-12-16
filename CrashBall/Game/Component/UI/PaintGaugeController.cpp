/*****************************************************************//**
 * \file   PaintGaugeController.cpp
 * \brief  床メッシュゲージ操作コンポーネント
 *
 * \author 深沢拓矢
 * \date   June 2026
 *********************************************************************/
#include "pch.h"
#include "PaintGaugeController.h"
#include "Game/Framework/Time.h"
#include "Game/Color/GameColor.h"
#include "Game/ScriptableObject/Scriptable.h"


using namespace DirectX;

RegisterComponent(PaintGaugeController)


/**
 * \brief コンストラクタ
 *
 * \param gameObject コンポーネントを所有するゲームオブジェクト
 */
PaintGaugeController::PaintGaugeController(IGameObject* gameObject)
	: Component(gameObject)
{
}


/**
 * \brief アタッチ時の処理
 * 
 */
void PaintGaugeController::Awake()
{
	m_spriteRenderer = GetGameObject()->GetComponent<SpriteRenderer>();
	m_pixelShader = m_spriteRenderer->GetPixelShader();
	m_paintInfoCbuffer = m_pixelShader->GetConstatntBufferInfo("GaugeCBuffer");

	m_paintInfoCbuffer->SetVariable(
		"gameColor", Scriptable::GetScriptableObject<GameColor>()->m_gameColor);
}

/**
 * \brief 開始処理
 * 
 * \param gameContext ゲーム用のコンテキスト
 */
void PaintGaugeController::Start(const GameContext& gameContext)
{
}

/**
 * \brief 更新
 * 
 * \param gameContext ゲーム用のコンテキスト
 */
void PaintGaugeController::Update(const GameContext& gameContext)
{
	const std::array<uint32_t, 4> pixelCount = m_pStageController->GetPixelCount();

	int totalPixelCount = 0;

	// 塗装ピクセルの合計
	for (auto& count : pixelCount)
	{
		totalPixelCount += count;
	}

	if (totalPixelCount > 0)
	{
		m_gaugeThreshold[0] = static_cast<float>(pixelCount[0]) / totalPixelCount;
		m_gaugeThreshold[3] = 1.0f;

		// それぞれの割合を求める
		for (int i = 1; i < m_gaugeThreshold.size() - 1; i++)
		{
			m_gaugeThreshold[i] = m_gaugeThreshold[i - 1] + 
				static_cast<float>(pixelCount[i]) / totalPixelCount;
		}
	}
	else
	{
		// それぞれの割合を求める
		for (int i = 0; i < m_gaugeThreshold.size(); i++)
		{
			m_gaugeThreshold[i] = 0.25f * (i + 1);
		}
	}

	m_paintInfoCbuffer->SetVariable("gaugeThreshold", m_gaugeThreshold);
}

