/*****************************************************************//**
 * \file   EnemyWanderState.h
 * \brief  敵の徘徊ステート 
 * 
 * \author 深沢拓矢
 * \date   May 2026
 *********************************************************************/

#pragma once

#include "Game/State/StateBase.h"
#include "EnemyStateBase.h"

class Enemy;

/**
 * \brief 敵徘徊ステート
 */
class  EnemyWanderState : public EnemyStateBase {

	// クラス定数の宣言 -------------------------------------------------
private:


	// データメンバの宣言 -----------------------------------------------
private:

	Transform* m_transform;
	Rigidbody* m_rigidbody;

	float m_directionCircleRadian = 0.0f;	// 加速方向を決めるための円の角度

	float m_timer = 0.0f;					// 加速方向決定用のタイマー

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	EnemyWanderState(EnemyController* owner);

	// デストラクタ
	~EnemyWanderState();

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
