/*****************************************************************//**
 * \file   EnemyController.cpp
 * \brief  敵操作コンポーネント
 *
 * \author 深沢拓矢
 * \date   May 2026
 *********************************************************************/


#include "pch.h"
#include "EnemyController.h"
#include "Game/State/Enemy/EnemyWanderState.h"
#include "Game/Component/Ball/BallController.h"

#include "Game/ScriptableObject/Scriptable.h"
#include "Game/Framework/Time.h"

using namespace DirectX;

RegisterComponent(EnemyController)


/**
 * \brief コンストラクタ
 * 
 * \param gameObject コンポーネントを所有するゲームオブジェクト
 */
EnemyController::EnemyController(IGameObject* gameObject)
	: Component(gameObject)
	, m_stateMachine{ std::make_unique<StateMachine<EnemyController>>(this) }
{
}


/**
 * \brief アタッチ時の処理
 * 
 */
void EnemyController::Awake()
{
	// 敵ステート用のコンテキスト
	EnemyStateContext stateContext{
			GetGameObject()->GetComponent<Transform>(),
			GetGameObject()->GetComponent<Rigidbody>(),
			this
	};

	// ステートの生成
	m_stateMachine->CreateState<EnemyWanderState>();

	// 初期ステートの設定
	m_stateMachine->ChangeState<EnemyWanderState>();

	// コンポーネントのキャッシュ
	m_transform = GetGameObject()->GetComponent<Transform>();
	m_rigidbody = GetGameObject()->GetComponent<Rigidbody>();
	m_modelRenderer = GetGameObject()->GetComponent<ModelRenderer>();
	m_ballController = GetGameObject()->GetComponent<BallController>();

	//GetGameObject()->GetComponent<ModelRenderer>()->SetDiffuseColor(
	//	Scriptable::GetScriptableObject<GameColor>()->m_enemyColor);

	// イージングンの初期化
	using namespace DirectX::SimpleMath;
	m_easeDiffuse.Initialize([&](const Color& start, const Color& end, float t) { return Color::Lerp(start, end, t); });
	m_easeDiffuse.Set(
		Ease::Linear,
		Scriptable::GetScriptableObject<GameColor>()->m_enemyColor[0],
		Scriptable::GetScriptableObject<GameColor>()->m_enemyColor[0], 0.0f);
}

/**
 * \brief 初期化
 * 
 */
void EnemyController::Start(const GameContext& gameContext)
{
	// HPの初期化
	m_hp = m_maxHp;
	// 移動速度を0に設定
	m_rigidbody->SetVelocity(SimpleMath::Vector3::Zero);

	m_isSleep = false;
}

/**
 * \brief 更新
 * 
 * \param gameContext ゲーム用のコンテキスト
 */
void EnemyController::Update(const GameContext& gameContext)
{
	// 睡眠状態ではないとき
	if (!m_isSleep)
	{
		// ステートの更新
		if (m_stateMachine != nullptr)
			m_stateMachine->Update(gameContext);

		// 地上にいるとき
		if (m_ballController->GetIsGround())
		{
			// 壁回避
			AvoidWall();
			// 加速
			m_rigidbody->Accel(m_accelDirection * m_acceleration);
		}
	}
	else
	{
		m_revivalTimer += Time::GetElapsedTime();
		// 復帰時間が過ぎたら
		if (m_revivalTimer >= m_revivalTime)
		{
			// 色を元に戻す
			SimpleMath::Color enemyColor =
				Scriptable::GetScriptableObject<GameColor>()->m_enemyColor[0];
			m_easeDiffuse.Set(Ease::Linear, m_modelRenderer->GetDiffuseColor(), enemyColor, 1.0f);

			// 睡眠状態フラグを下げる
			m_isSleep = false;

			// 体力回復
			m_hp = m_maxHp;
		}

	}

	m_easeDiffuse.DoEase(Time::GetElapsedTime());
	m_modelRenderer->SetDiffuseColor(m_easeDiffuse.GetValue());
}

/**
 * \brief ダメージ処理
 * 
 * \param damage ダメージ
 */
void EnemyController::Damage(float damage)
{
	m_hp--;
	if (m_hp <= 0)
	{
		m_isSleep = true;
		m_revivalTimer = 0.0f;

		// イージングのセット
		m_easeDiffuse.Set(
			Ease::Linear, 
			m_modelRenderer->GetDiffuseColor(), 
			m_sleepDiffuse, 1.0f);
	}
}

/**
 * \brief 壁回避
 * 
 */
void EnemyController::AvoidWall()
{
	SimpleMath::Vector3 pos = m_transform->GetWorldPosition();
	pos.y = 0.0f;
	// ドームの外周との距離が指定距離以下なら回避行動
	if (m_pDoom->GetRadius() - pos.Length() <= m_avoidDoomDistance)
	{
		// ドームの中心に向かうベクトル
		SimpleMath::Vector3 doomDire 
			= -(m_transform->GetWorldPosition() - m_pDoom->GetTransform()->GetWorldPosition());
		// 水平方向に直す
		doomDire.y = 0.0f;
		doomDire.Normalize();

		// ドームの外に向かって加速しているなら速度を補正
		if (m_accelDirection.Dot(-doomDire) > 0.0f)
		{
			// 加速度のドームの外方向のベクトル成分
			SimpleMath::Vector3 vn = -doomDire.Dot(m_accelDirection) * -doomDire;
			// 接線ベクトルを求める
			SimpleMath::Vector3 vt = m_accelDirection - vn;

			// 加速方向に接線ベクトルを設定
			m_accelDirection = vt;
			m_accelDirection.Normalize();
		}

		// 進行方向
		SimpleMath::Vector3 direction = XMVector3Normalize(m_rigidbody->GetVelocity());
		// ドームの外に向かって移動しているなら強い力で速度を補正
		if (direction.Dot(-doomDire) > 0.0f)
		{
			m_rigidbody->Accel(doomDire * m_avoidDoomStrongForce);
		}
		// 弱い力で速度を補正
		else
		{
			m_rigidbody->Accel(doomDire * m_avoidDoomWeakForce);
		}
	}
}
