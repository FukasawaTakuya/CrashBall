/*****************************************************************//**
 * \file   RigidBody.h
 * \brief  物理演算コンポーネントクラス
 * 
 * \author 深沢拓矢
 * \date   April 2026
 *********************************************************************/

#pragma once

#include "Game/Component/Default/Component.h"
#include "Game/Component/Default/Physics/Transform.h"

/**
 * \brief 物理演算コンポーネント
 */
class  Rigidbody : public Component {

	// メンバ変数の宣言 -----------------------------------------------
private:

	DirectX::SimpleMath::Vector3 m_velocity;	// 速度

	DirectX::SimpleMath::Vector3 m_accel;		// 加速度

	float m_gravityAcceleration = 0.0f;			// 重力加速度

	float m_friction = 0.0f;					// 摩擦係数

	float m_mass = 1.0f;						// 質量

	bool m_isDynamic = 1.0f;					// 動的か

	Transform* m_transform = nullptr;

	// プロパティの設定
	BeginProperty()
		AddProperty(m_gravityAcceleration, PropertyType::Float)
		AddProperty(m_friction, PropertyType::Float)
		AddProperty(m_mass, PropertyType::Float)
		AddProperty(m_isDynamic, PropertyType::Bool)
	EndProperty()

	// コンポーネント名の設定
	SetCompName("Rigidbody")


	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	Rigidbody(IGameObject* gameObject);

	// デストラクタ
	~Rigidbody() = default;


	// 操作
public:

	// アタッチ時の処理
	void Awake() override;

	// 更新
	void Update(const GameContext& gameContext) override;

	// 加速
	void Accel(DirectX::SimpleMath::Vector3 accel);

	// 加速度の適用
	void ApplyAccel();

	// 重力の適用
	void ApplyGravity();

	// 摩擦
	void ApplyFriction();

	// 取得/設定
public:

	// 速度の取得
	DirectX::SimpleMath::Vector3 GetVelocity() const { return m_velocity; }

	// 動的フラグの取得
	bool GetIsDynamic() const { return m_isDynamic; }

	// 速度の設定
	void SetVelocity(DirectX::SimpleMath::Vector3 velo) { m_velocity = velo; }

	// 速度の加算
	void AddVelocity(const DirectX::SimpleMath::Vector3& velo) { m_velocity += velo; }

	// 加速度のリセット
	void ResetAccel() { m_accel = DirectX::SimpleMath::Vector3::Zero; }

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
