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
    m_easeDiffuse.Initialize([&](const Color& start, const Color& end, float t) { return Color::Lerp(start, end, t); });
    // イージングの設定
    m_easeDiffuse.Set(
        Ease::Linear,
        m_modelRenderer->GetDiffuseColor(),
        m_playerStatusController->GetDefaultDiffuse(),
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
    }

    // スペースキーが押されたとき攻撃が可能なら攻撃ステートに遷移
    if (Input::GetInputState(InputAction::Attack).isTrigger &&
        m_playerStatusController->GetCanAttack() && !m_playerStatusController->GetGoAttack())
    {
        // 面消費
        playerController->GetPaintConsumer()->ErasePaint(0, m_playerStatusController->GetEraseCount());

        // イージングの設定
        m_easeDiffuse.Set(
            Ease::Linear,
            m_modelRenderer->GetDiffuseColor(),
            m_playerStatusController->GetAttackDiffuse(),
            0.5f);

        m_playerStatusController->SetGoAttack(true);
    }

    // アンビエントカラーの設定
    m_easeDiffuse.DoEase(Time::GetElapsedTime());
    m_modelRenderer->SetDiffuseColor(m_easeDiffuse.GetValue());

    if (m_playerStatusController->GetGoAttack())
    {
        if (!m_easeDiffuse.IsEase())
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

    BoundingFrustum frustum; 
    BoundingSphere sphere;

    frustum.Intersects(sphere);
}

/**
 * \brief 終了処理.
 * 
 */
void PlayerMoveState::OnExit()
{
}
