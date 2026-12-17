/*****************************************************************//**
 * \file   TitleManager.h
 * \brief  タイトルマネージャ
 *
 * \author 深沢拓矢
 * \date   September 2026
 *********************************************************************/

#include "pch.h"
#include "TitleManager.h"

#include "Game/Framework/Input.h"
#include "Game/Framework/SceneManegement.h"

using namespace DirectX;

RegisterComponent(TitleManager);

/**
 * \brief コンストラクタ
 *
 * \param gameObject コンポーネントを所有するゲームオブジェクト
 */
TitleManager::TitleManager(IGameObject* gameObject)
	: Component(gameObject)
{
}

/**
 * \brief 開始処理
 *
 * \param gameContext ゲーム用のコンテキスト
 */
void TitleManager::Start(const GameContext& gameContext)
{
	gameContext.soundManager->RegisterPlayBgmCommand("Title");
	m_changeSceneScreen->SceneIn();

	Input::EnableInputBind(AcviveInput::UI);
}

/**
 * \brief 更新
 *
 * \param gameContext ゲーム用のコンテキスト
 */
void TitleManager::Update(const GameContext& gameContext)
{
	if (Input::GetInputState(InputAction::Deside).isTrigger)
	{
		m_changeSceneScreen->SceneOut("GameScene");
	}

	if (Input::GetInputState(InputAction::Exit).isTrigger)
	{
		PostQuitMessage(0);
	}
}
