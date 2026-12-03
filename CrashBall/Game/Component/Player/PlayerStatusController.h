/*****************************************************************//**
 * \file   PlayerStatusController.h
 * \brief  プレイヤーステータス管理コンポーネント
 * 
 * \author 深沢拓矢
 * \date   June 2026
 *********************************************************************/

#pragma once

#include "Game/Component/Default/Component.h"
#include "Game/Component/Stage/StageController.h"

/**
 * @brief プレイヤーステータス管理コンポーネント
 */
class  PlayerStatusController: public Component {

	// メンバ変数の宣言 -----------------------------------------------
private:

	float m_attackPower = 0;	// 攻撃力
	bool m_canAttack = false;	// 攻撃可能フラグ
	bool m_isAttack  = false;	// 攻撃中フラグ
	bool m_goAttack = false;	// 攻撃実行フラグ

	DirectX::SimpleMath::Color m_defaultDiffuse;	// デフォルトのアンビエントカラー
	DirectX::SimpleMath::Color m_attackDiffuse;		// 攻撃中の時のアンビエントカラー

	int m_attackCost;		// 攻撃コスト
	int m_eraseCount;		// ペイント消去数
	float m_minAttackPower;	// 最低攻撃力
	float m_powerUpRate;	// 強化倍率

	const StageController* m_pFloorMeshGetter = nullptr;	// 床メッシュ取得コンポーネント

	// プロパティの設定
	BeginProperty()
		AddProperty(m_attackCost, PropertyType::Int)
		AddProperty(m_eraseCount, PropertyType::Int)
		AddProperty(m_minAttackPower, PropertyType::Float)
		AddProperty(m_powerUpRate, PropertyType::Float)
		AddProperty(m_pFloorMeshGetter, PropertyType::Component)
		AddProperty(m_attackDiffuse, PropertyType::Color)
	EndProperty()

	// コンポーネント名の設定
	SetCompName("PlayerStatusController")

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	PlayerStatusController(IGameObject* gameObject);

	// デストラクタ
	~PlayerStatusController() = default;

	// 操作
public:

	// アタッチ時の処理
	void Awake() override;

	// 更新
	void Update(const GameContext& gameContext) override;

	// 取得/設定
public:

	// 攻撃力の取得
	float GetAttackPower() const { return m_attackPower; }

	// 攻撃可能フラグを取得
	bool GetCanAttack() const { return m_canAttack; }

	// 攻撃実行フラグを取得
	bool GetGoAttack() const { return m_goAttack; }

	// 攻撃コストを取得
	int GetAttacckCost() const { return m_attackCost; }

	// ペイント消去数を取得
	int GetEraseCount() const { return m_eraseCount; }

	// デフォルトのアンビエントカラーの取得
	DirectX::SimpleMath::Color GetDefaultDiffuse() const
	{
		return m_defaultDiffuse;
	}

	// 攻撃中のアンビエントカラーの取得
	DirectX::SimpleMath::Color GetAttackDiffuse() const
	{
		return m_attackDiffuse;
	}

	// 攻撃中フラグを設定
	void SetIsAttack(bool isAttack)
	{
		m_isAttack = isAttack;
	}

	// 攻撃実行フラグを設定
	void SetGoAttack(bool goAttack)
	{
		m_goAttack = goAttack;
	}

	// 内部実装
private:

	// プロパティの取得
	virtual const std::vector<PropertyInfo>& GetProperties() const override
	{
		return m_properties;
	}

	// コンポーネント名の取得
	virtual std::string GetCompName() const override
	{
		return m_compName;
	}
};
