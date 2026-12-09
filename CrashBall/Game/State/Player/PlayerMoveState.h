/*****************************************************************//**
 * \file   PlayerMoveState.h
 * \brief  プレイヤー移動ステート 
 * 
 * \author 深沢拓矢
 * \date   April 2026
 *********************************************************************/

#pragma once

#include "PlayerStateBase.h"
#include "Game/Common/Easing.h"

/**
 * \brief プレイヤー移動ステート
 */
class  PlayerMoveState : public PlayerStateBase {

	// メンバ変数の宣言 -----------------------------------------------
private:

	Easing<DirectX::SimpleMath::Color> m_easeDiffuse;

	// ターゲットカメラ操作
	TargetCameraController* m_targetCameraController;
	// 物理演算
	Rigidbody* m_rigidbody;
	// プレイヤーステータス操作
	PlayerStatusController* m_playerStatusController;
	// モデル描画
	ModelRenderer* m_modelRenderer;
	// ボール操作
	BallController* m_ballController;

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	PlayerMoveState(PlayerController* owner);

	// デストラクタ
	~PlayerMoveState();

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

	// 敵の探索
	void FindTargetEnemy();

};
