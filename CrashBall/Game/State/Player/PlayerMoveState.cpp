/*****************************************************************//**
 * \file   PlayerMoveState.cpp
 * \brief  プレイヤー移動ステート 
 * 
 * \author 深沢拓矢
 * \date   April 2026
 *********************************************************************/

#include "pch.h"
#include "PlayerMoveState.h"
#include "PlayerAttackState.h"

#include "Game/Framework/Input.h"
#include "Game/Framework/Time.h"
#include "Game/Component/Enemy/EnemyController.h"

using namespace DirectX;

/**
 * \brief コンストラクタ.
 * 
 */
PlayerMoveState::PlayerMoveState(PlayerController* owner)
    : PlayerStateBase(owner)
{
    m_targetCameraController
        = m_owner->GetCamera()->GetGameObject()->GetComponent<TargetCameraController>();

    IGameObject* ownerObj = m_owner->GetGameObject();

    // コンポーネント取得
    m_rigidbody = ownerObj->GetComponent<Rigidbody>();
    m_playerStatusController = ownerObj->GetComponent<PlayerStatusController>();
    m_modelRenderer = ownerObj->GetComponent<ModelRenderer>();
    m_ballController = ownerObj->GetComponent<BallController>();
}

/**
 * \brief デストラクタ.
 * 
 */
PlayerMoveState::~PlayerMoveState()
{
}

/**
 * \brief 開始処理.
 * 
 */
void PlayerMoveState::OnEnter()
{
    using namespace SimpleMath;
    // イージングの初期化
    m_easeTint.Initialize([&](const Color& start, const Color& end, float t) { return Color::Lerp(start, end, t); });
    // イージングの設定
    m_easeTint.Set(
        Ease::Linear,
        m_modelRenderer->GetTintColor(),
        m_playerStatusController->GetDefaultColor(),
        0.5f);

    // 攻撃実行フラグを下げる
    m_playerStatusController->SetGoAttack(false);

    m_targetCameraController->SetZoomRate(1.0f);

    Time::SetTimeScale(1.0f);
}

/**
 * \brief 更新処理
 * 
 * \param gameContext ゲーム用のコンテキスト
 */
void PlayerMoveState::Update(const GameContext& gameContext)
{
    // プレイヤー操作コンポーネント
    PlayerController* playerController = m_owner;

    if (!m_playerStatusController->GetGoAttack())
    {
        // 敵の探索
        FindTargetEnemy();
    }

    SimpleMath::Vector3 moveValue = SimpleMath::Vector3(
        Input::GetInputState(InputAction::MoveX).value,
        0.0f,
        Input::GetInputState(InputAction::MoveY).value);

    moveValue.Normalize();

    // 地上にいる場合
    if (m_ballController->GetIsGround())
    {
        // 入力方向に加速
        m_rigidbody->Accel(playerController->GetCamera()->GetHorizontalRight() * 
            moveValue.x * playerController->GetAcceleration());
        m_rigidbody->Accel(playerController->GetCamera()->GetHorizontalForward() * 
            moveValue.z * playerController->GetAcceleration());

        if (Input::GetKeyTrigger(Keyboard::LeftShift))
        {
            m_rigidbody->AddVelocity(
                SimpleMath::Vector3(0.0f, 16.0f, 0.0f));
        }
    }

    // 攻撃ボタンが押されたとき攻撃が可能なら攻撃ステートに遷移
    if (Input::GetInputState(InputAction::Attack).isTrigger &&
        m_playerStatusController->GetCanAttack() && !m_playerStatusController->GetGoAttack())
    {
        if (playerController->GetTargetEnemyTransform())
        {
            // 面消費
            playerController->GetPaintConsumer()->ErasePaint(0, m_playerStatusController->GetEraseCount());

            // イージングの設定
            m_easeTint.Set(
                Ease::Linear,
                m_modelRenderer->GetTintColor(),
                m_playerStatusController->GetAttackColor(),
                0.5f);

            m_playerStatusController->SetGoAttack(true);
        }
    }


    // 固有色の設定
    m_easeTint.DoEase(Time::GetElapsedTime());
    m_modelRenderer->SetTintColor(m_easeTint.GetValue());

    if (m_playerStatusController->GetGoAttack())
    {
        if (!m_easeTint.IsEase())
        {
            // ステートの遷移
            m_pStateMachine->ChangeState<PlayerAttackState>();
            // 音の再生
            gameContext.soundManager->RegisterPlaySeCommand("Attack");
            // 攻撃フラグを設定
            m_playerStatusController->SetIsAttack(true);
        }
        else
        {
            m_rigidbody->SetVelocity(SimpleMath::Vector3::Zero);
        }
    }

    // 速度制限
	if (m_rigidbody->GetVelocity().Length() > playerController->GetMaxSpeed())
		m_rigidbody->SetVelocity(XMVector3Normalize(m_rigidbody->GetVelocity()) * playerController->GetMaxSpeed());
}

/**
 * \brief 終了処理.
 * 
 */
void PlayerMoveState::OnExit()
{
}

/**
 * \brief 敵の探索
 * 
 */
void PlayerMoveState::FindTargetEnemy()
{
    // プレイヤー操作コンポーネント
    PlayerController* playerController = m_owner;

    playerController->SetTargetEnemyTransform(nullptr);

    // カメラ
    const Camera* camera = playerController->GetCamera();
    // 位置
    SimpleMath::Vector3 position = m_owner->GetGameObject()->
        GetComponent<Transform>()->GetWorldPosition();
    // 敵との距離
    float distanceSquared = 10000.0f;
    // 敵が視界内にいるか判定
    for (auto enemy : playerController->GetEnemies())
    {
        if (enemy == nullptr) continue;
        // 睡眠状態ならcontinue
        if (enemy->GetComponent<EnemyController>()->GetIsSleep()) continue;

        BoundingFrustum frustum;
        BoundingSphere sphere;

        // 敵のトランスフォーム
        Transform* enemyTransform = enemy->GetComponent<Transform>();

        // 半径の設定
        sphere.Radius = enemy->GetComponent<Sphere>()->GetRadius();
        // 位置の設定
        sphere.Center = enemyTransform->GetWorldPosition();

        // 視錐台
        BoundingFrustum::CreateFromMatrix(frustum, camera->GetProj(), true);
        frustum.Transform(frustum, camera->GetView().Invert());

        // 距離
        float distSquared = (position - enemyTransform->GetWorldPosition()).LengthSquared();
        // 敵が視錐台内にいるか判定
        if (frustum.Contains(sphere) && distanceSquared > distSquared)
        {
            playerController->SetTargetEnemyTransform(enemyTransform);
            distanceSquared = distSquared;
        }
    }
}
