/*****************************************************************//**
 * \file   CollisionManager.cpp
 * \brief  衝突管理クラス 
 * 
 * \author 深沢拓矢
 * \date   May 2026
 *********************************************************************/

#include "pch.h"
#include "CollisionManager.h"
#include "Collision.h"

/**
 * \brief コンストラクタ
 * 
 */
CollisionManager::CollisionManager()
	: m_isCollsionTable			{ std::make_unique<IsCollisionTable>() }
{
}

/**
 * \brief デストラクタ
 * 
 */
CollisionManager::~CollisionManager()
{
}

/**
 * \brief 更新
 * 
 */
void CollisionManager::Update()
{
	if (m_colliders.empty()) return;

	for (size_t i = 0; i < m_colliders.size() - 1; i++)
	{
		Collider* col1 = m_colliders[i];

		// レイヤーの取得
		auto layer = collisionLayerMask[static_cast<int>(col1->GetLayerMaskType())].layer;

		for (size_t j = i + 1; j < m_colliders.size(); j++)
		{
			Collider* col2 = m_colliders[j];


			// マスクの取得
			auto mask = collisionLayerMask[static_cast<int>(col2->GetLayerMaskType())].mask;

			if (layer & mask)
			{
				CollisionInfo collsionInfo = m_isCollsionTable->IsCollision(col1, col2);
				if (collsionInfo.isCollsion)
				{
					// どちらもトリガーフラグが立っていれば衝突解決
					if (col1->GetIsTrigger() && col2->GetIsTrigger())
					{
						// 衝突解決
						Collision::ResolveCollision(collsionInfo);
					}

					// 対象と衝突状態でなければEnter処理
					if (!col1->IsCollideObject(col2))
					{
						// Enter時処理
						col1->OnCollisionEnter(col2);
						col2->OnCollisionEnter(col1);
						// 衝突しているオブジェクトに追加
						col1->AddCollideObject(col2);
						col2->AddCollideObject(col1);
					}

					// 衝突中の処理
					col1->OnCollisionStay(col2);
					col2->OnCollisionStay(col1);
				}
				else 
				{
					// 対象と衝突状態ならExit処理
					if (col1->IsCollideObject(col2))
					{
						// Exit時処理
						col1->OnCollisionExit(col2);
						col2->OnCollisionExit(col1);
						// 衝突しているオブジェクトから削除
						col1->EraseCollideObject(col2);
						col2->EraseCollideObject(col1);
					}
				}
			}
		}
	}
}

/**
 * \brief 衝突時命令のクリア
 * 
 */
void CollisionManager::ClearCollisionCmd()
{
	for (auto& col : m_colliders)
	{
		col->ClearCollisionCmd();
	}
}

