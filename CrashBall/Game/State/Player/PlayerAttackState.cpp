/*****************************************************************//**
 * \file   PlayerAttackState.cpp
 * \brief  プレイヤー攻撃ステート 
 * 
 * \author 深沢拓矢
 * \date   May 2026
 *********************************************************************/

#include "pch.h"
#include "PlayerAttackState.h"
#include "PlayerMoveState.h"
#include "Game/Component/Enemy/EnemyController.h"
#include "Game/Framework/Time.h"

using namespace DirectX;

/**
 * \brief コンストラクタ
 * 
 */
PlayerAttackState::PlayerAttackState(PlayerController* owner)
	: PlayerStateBase(owner)
	, m_timer{ 0.0f }
{
	// ターゲットカメラ操作コンポーネントを取得
	m_targetCameraController
		= m_owner->GetCamera()->GetGameObject()->GetComponent<TargetCameraController>();

	IGameObject* ownerObj = m_owner->GetGameObject();

	m_rigidbody = ownerObj->GetComponent<Rigidbody>();
	m_transform = ownerObj->GetComponent<Transform>();
	m_ballController = ownerObj->GetComponent<BallController>();
	m_playerStatusController = ownerObj->GetComponent<PlayerStatusController>();

	// 初期化
	m_hitStopTimer.Initialize([](float start, float end, float t) { return std::lerp(start, end, t); });

	// 衝突した瞬間の処理
	m_owner->GetGameObject()->GetComponent<Sphere>()->SetOnCollisionEnterCmd([&, this](Collider* other)
		{
			// 敵のコライダーと衝突したとき攻撃ステートなら
			if (other->GetGameObject()->GetTag() == ObjectTag::Enemy &&
				m_pStateMachine->GetCurrentStateType() == typeid(PlayerAttackState))
			{
				EnemyController* enemyController = other->GetGameObject()->GetComponent<EnemyController>();
				// ダメージ処理
				enemyController->Damage(m_playerStatusController->GetAttackPower());
				// 攻撃フラグを設定
				m_playerStatusController->SetIsAttack(false);
				// 効果音
				//m_stateContext.gameContext->soundManager->RegisterPlaySeCommand("Crash");
				// ヒットフラグを上げる
				m_isHit = true;

				SimpleMath::Vector3 hitDire = XMVector3Normalize(m_rigidbody->GetVelocity());
				other->GetGameObject()->GetComponent<Rigidbody>()->AddVelocity(
					SimpleMath::Vector3(
						hitDire.x * 3.0f,
						10.0f,
						hitDire.z * 3.0f));

				// 敵の体力が残っているならヒットストップ
				if (enemyController->GetHp() > 0)
				{
					// タイマーをセット
					m_hitStopTimer.Set(Ease::Linear, 0.0f, 1.0f, m_owner->GetHitStopTime());
					Time::SetTimeScale(0.0f);

					// カメラをズーム
					m_targetCameraController->SetZoomRate(0.6f);
				}
			}
		});

}

/**
 * \brief デストラクタ
 * 
 */
PlayerAttackState::~PlayerAttackState()
{
}

/**
 * \brief 開始処理
 * 
 */
void PlayerAttackState::OnEnter()
{
	m_timer = 0.0f;
	m_isHit = false;
}

/**
 * \brief 更新処理
 * 
 * \param gameContext ゲーム用のコンテキスト
 */
void PlayerAttackState::Update(const GameContext& gameContext)
{
	// プレイヤー操作
	PlayerController* playerController = m_owner;

	// 命中していなければ
	if (!m_isHit)
	{
		// 攻撃方向
		SimpleMath::Vector3 attackDirection
			= playerController->GetEnemyTransform()->GetWorldPosition() - m_transform->GetWorldPosition();
		attackDirection.Normalize();

		// 速度の設定
		m_rigidbody->SetVelocity(attackDirection * playerController->GetAttackSpeed());
	}

	// 空中でも回転させる
	if (!m_ballController->GetIsGround())
	{
		m_ballController->AddRotate();
	}

	// タイマーの更新
	m_timer += Time::GetUnscaleElapsedTime();
	// イージングの実行
	m_hitStopTimer.DoEase(Time::GetUnscaleElapsedTime());

	// ヒットストップ時間が経過するか攻撃継続時間が経過するか
	if ((!m_hitStopTimer.IsEase() && m_isHit) ||
		(m_timer >= playerController->GetAttackDuration() && !m_isHit))
	{		
		Time::SetTimeScale(1.0f);
		// 攻撃フラグを下げる
		m_playerStatusController->SetIsAttack(false);
		// ステート遷移
		m_pStateMachine->ChangeState<PlayerMoveState>();
	}
}

/**
 * \brief 終了処理
 */
void PlayerAttackState::OnExit()
{
}
