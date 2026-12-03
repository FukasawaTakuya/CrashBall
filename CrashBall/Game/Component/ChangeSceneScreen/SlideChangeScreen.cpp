/*****************************************************************//**
 * \file   SlideChangeScreen.cpp
 * \brief  スライド遷移スクリーン
 *
 * \author 深沢拓矢
 * \date   September 2026
 *********************************************************************/

#include "pch.h"
#include "SlideChangeScreen.h"

#include "Game/Framework/Time.h"
#include "Game/Framework/SceneManegement.h"

RegisterComponent(SlideChangeScreen)

using namespace DirectX;

/**
 * \brief コンストラクタ
 * 
 * \param gameObejct コンポーネントを所有するゲームオブジェクト
 * \return 
 */
SlideChangeScreen::SlideChangeScreen(IGameObject* gameObejct)
	: ChangeSceneScreen(gameObejct)
{
}

/**
 * \brief アタッチ時の処理
 * 
 */
void SlideChangeScreen::Awake()
{
	ChangeSceneScreen::Awake();
	m_easeFillAmount.Initialize([](float start, float end, float t) { return std::lerp(start, end, t); });
}

/**
 * \brief 開始処理
 * 
 * \param gameContext ゲーム用のコンテキスト
 */
void SlideChangeScreen::Start(const GameContext& gameContext)
{
	ChangeSceneScreen::Start(gameContext);
}

/**
 * \brief 更新
 * 
 * \param gameContext ゲーム用のコンテキスト
 */
void SlideChangeScreen::Update(const GameContext& gameContext)
{
	m_easeFillAmount.DoEase(Time::GetUnscaleElapsedTime());

	m_spriteRenderer->SetFillAmount(m_easeFillAmount.GetValue());

	if (!m_easeFillAmount.IsEase())
	{
		if (m_isIn)
		{
			m_isIn = false;
		}
		else if (m_isOut)
		{
			m_isOut = false;
			SceneMamegement::RequestChangeScene(m_nextScene);
		}
	}
}

/**
 * \brief シーンに入る
 *
 */
void SlideChangeScreen::SceneIn()
{
	if (!m_isIn && !m_isOut)
	{
		m_isIn = true;
		m_easeFillAmount.Set(Ease::OutCubic, 1.0f, 0.0f, 0.5f);
	}
}

/**
 * \brief シーンから出る
 *
 */
void SlideChangeScreen::SceneOut(const std::string& nextScene)
{
	if (!m_isIn && !m_isOut)
	{
		m_isOut = true;
		m_easeFillAmount.Set(Ease::OutCubic, 0.0f, 1.0f, 0.5f);
		m_nextScene = nextScene;
	}
}
