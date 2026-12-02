/*****************************************************************//**
 * \file   PlayerStateBase.h
 * \brief  基底プレイヤーステート
 * 
 * \author 深沢拓矢
 * \date   May 2026
 *********************************************************************/

#pragma once

#include "Game/State/StateBase.h"
#include "Game/Component/Player/PlayerController.h"
#include "PlayerStateContext.h"

/**
 * \brief 基底プレイヤーステート
 */
class  PlayerStateBase : public StateBase<PlayerController>{

	// データメンバの宣言 -----------------------------------------------
protected:

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	PlayerStateBase(PlayerController* owner) 
		: StateBase<PlayerController>(owner) {};

	// デストラクタ
	~PlayerStateBase() = default;

	// 操作
public:

	// 取得/設定
public:

	// 内部実装
private:

};
