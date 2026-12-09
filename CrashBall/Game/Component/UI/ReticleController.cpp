#include "pch.h"
#include "ReticleController.h"

#include "Game/Common/Screen.h"

RegisterComponent(ReticleController)

using namespace DirectX;

/**
 * \brief コンストラクタ
 *
 * \param gameObejct コンポーネントを所有するゲームオブジェクト
 * \return
 */
ReticleController::ReticleController(IGameObject* gameObejct)
	: Component(gameObejct)
{
}

/**
 * \brief アタッチ時の処理
 *
 */
void ReticleController::Awake()
{
	m_rectTransform = GetGameObject()->GetComponent<RectTransform>();
	m_spriteRenderer = GetGameObject()->GetComponent<SpriteRenderer>();
}

/**
 * \brief 開始処理
 *
 * \param gameContext ゲーム用のコンテキスト
 */
void ReticleController::Start(const GameContext& gameContext)
{
}

/**
 * \brief 更新
 *
 * \param gameContext ゲーム用のコンテキスト
 */
void ReticleController::Update(const GameContext& gameContext)
{
	const Transform* targetEnemyTrans 
		= m_pPlayerController->GetTargetEnemyTransform();
	if (targetEnemyTrans != nullptr)
	{
		m_spriteRenderer->SetIsActive(true);

		SimpleMath::Vector3 clip;

		// クリップ座標に変換
		SimpleMath::Vector3::Transform(
			targetEnemyTrans->GetWorldPosition(),
			m_pCamera->GetView() * m_pCamera->GetProj(), clip);

		// スクリーン座標に変換
		SimpleMath::Vector2 screenPos = SimpleMath::Vector2(
			( clip.x + 1.0f) * Screen::FULL_WIDTH  * 0.5f,
			(-clip.y + 1.0f) * Screen::FULL_HEIGHT * 0.5f);

		m_rectTransform->SetWorldPosition(screenPos);	
	}
	else
	{
		m_spriteRenderer->SetIsActive(false);
	}
}
