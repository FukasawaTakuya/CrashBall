/*****************************************************************//**
 * \file   EnemyWanderState.cpp
 * \brief  敵の徘徊ステート 
 * 
 * \author 深沢拓矢
 * \date   May 2026
 *********************************************************************/

#include "pch.h"
#include "EnemyWanderState.h"
#include "Game/Common/Random.h"
#include "Game/Framework/Time.h"

using namespace DirectX;

/**
 * \brief コンストラクタ
 * 
 */
EnemyWanderState::EnemyWanderState(EnemyController* owner)
	: EnemyStateBase(owner)
{
}

/**
 * \brief デストラクタ
 * 
 */
EnemyWanderState::~EnemyWanderState()
{
}

/**
 * \brief 開始処理
 * 
 */
void EnemyWanderState::OnEnter()
{
	IGameObject* ownerObj = m_owner->GetGameObject();

	m_rigidbody = ownerObj->GetComponent<Rigidbody>();
	m_transform = ownerObj->GetComponent<Transform>();

	m_timer = m_owner->GetDirectionChangeInterval();
}

/**
 * \brief 更新処理
 * 
 * \param gameContext ゲーム用のコンテキスト
 */
void EnemyWanderState::Update(const GameContext& gameContext)
{
	const EnemyController* enemyController = m_owner;

	m_timer += Time::GetElapsedTime();

	// 加速度のリセット
	m_rigidbody->ResetAccel();

	// 水平移動のみを正規化して取得
	SimpleMath::Vector3 direction = m_rigidbody->GetVelocity();
	direction.y = 0.0f;
	direction.Normalize();

	// 加速度方向を取得
	SimpleMath::Vector3 accelDirection = m_owner->GetAccelDirection();

	if (m_timer >= enemyController->GetDirectionChangeInterval())
	{
		// 円の中心
		SimpleMath::Vector3 circleCenter =
			m_transform->GetWorldPosition() + direction * enemyController->GetDirectionCircleDistance();

		// 円の角度を更新
		float circleRadian = Random::Range(0.0f, XM_2PI);

		// 円周上の点
		SimpleMath::Vector3 circlePoint = circleCenter +
			SimpleMath::Vector3(std::cos(circleRadian), 0.0f, std::sin(circleRadian)) * enemyController->GetDirectionCircleRadius();

		// 進行方向を更新
		accelDirection = XMVector3Normalize(circlePoint - m_transform->GetWorldPosition());

		// 進行方向を水平移動のみにする
		accelDirection.y = 0.0f;
		accelDirection.Normalize();

		m_timer = 0.0f;
	}
	
	// 加速方向を設定
	m_owner->SetAccelDirection(accelDirection);
}

/**
 * \brief 終了処理
 * 
 */
void EnemyWanderState::OnExit()
{
}