/*****************************************************************//**
 * \file   EventTimer.cpp
 * \brief  イベントタイマー
 * 
 * \author 深沢拓矢
 * \date   December 2026
 *********************************************************************/

#include "pch.h"
#include "EventTimer.h"

/**
 * \brief コンストラクタ
 * 
 */
EventTimer::EventTimer()
{
}

/**
 * \brief 更新
 * 
 * \param elapsedTime 経過時間
 */
void EventTimer::Tick(float elapsedTime)
{
	if (m_isTrigger)
	{
		m_timer += elapsedTime;

		if (m_timer >= m_extuteTime && !m_isExecute)
		{
			m_isExecute = true;

			// イベント実行
			m_event();
		}
	}
}

/**
 * \brief イベントの発火
 * 
 */
void EventTimer::TriggerEvent()
{
	if (!m_isTrigger)
	{
		m_isTrigger = true;	
		m_timer = 0.0f;
	}
}

/**
 * \brief リセット
 * 
 */
void EventTimer::Reset()
{
	m_timer = 0.0f;
	m_isExecute = false;
	m_isTrigger = false;
}
