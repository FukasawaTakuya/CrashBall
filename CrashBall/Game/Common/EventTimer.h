/*****************************************************************//**
 * \file   EventTimer.h
 * \brief  イベントタイマー
 * 
 * \author 深沢拓矢
 * \date   December 2026
 *********************************************************************/

#pragma once

 /**
  * \brief 
  */
class  EventTimer {

	// メンバ変数の宣言 -----------------------------------------------
private:

	float m_extuteTime;

	float m_timer;

	std::function<void(void)> m_event;

	bool m_isExecute = false;

	bool m_isTrigger = false;

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	EventTimer();

	// デストラクタ
	~EventTimer() = default;

	// 操作
public:

	// 更新
	void Tick(float elapsedTime);

	// イベントの発火
	void TriggerEvent();

	// リセット
	void Reset();

	// 取得/設定
public:

	// イベントの設定
	void SetEvent(std::function<void(void)> event, float executeTime)
	{
		m_event = event;
		m_extuteTime = executeTime;
	}

	// 内部実装
private:

};
