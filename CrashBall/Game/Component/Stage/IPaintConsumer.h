/*****************************************************************//**
 * \file   IPaintEraser.h
 * \brief  面の消費のインターフェース 
 * 
 * \author 深沢拓矢
 * \date   June 2026
 *********************************************************************/

#pragma once

/**
 * \brief 面の消費のインターフェース 
 */
class  IPaintEraser {

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	IPaintEraser() = default;

	// デストラクタ
	~IPaintEraser() = default;

	// 操作
public:

	// 面の消費
	virtual void ErasePaint(int id, int eraseNum) = 0;

	// 取得/設定
public:

	// 内部実装
private:

};
