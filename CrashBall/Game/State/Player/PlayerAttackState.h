/*****************************************************************//**
 * \file   PlayerAttackState.h
 * \brief  プレイヤー攻撃ステート 
 * 
 * \author 深沢拓矢
 * \date   May 2026
 *********************************************************************/

#pragma once

#include "PlayerStateBase.h"

#include "Game/Common/Easing.h"

/**
 * \brief プレイヤー攻撃ステート
 */
class  PlayerAttackState : public PlayerStateBase
{

	// データメンバの宣言 -----------------------------------------------
private:

	float m_timer;		// タイマー

	Easing<float> m_hitStopTimer;

	bool m_isHit = false;	// ヒットフラグ

	// ターゲットカメラ操作
	TargetCameraController* m_targetCameraController;
	// 物理演算
	Rigidbody* m_rigidbody;
	// トランスフォーム
	Transform* m_transform;
	// ボール操作
	BallController* m_ballController;
	// プレイヤーステータス操作
	PlayerStatusController* m_playerStatusController;

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	PlayerAttackState(PlayerController* owner);

	// デストラクタ
	~PlayerAttackState();

	// 操作
private:

	// 開始処理
	void OnEnter() override;

	// 更新処理
	void Update(const GameContext& gameContext) override;

	// 終了処理
	void OnExit() override;

	// 内部実装
private:

};
