/*****************************************************************//**
 * \file   Sphere.h
 * \brief  球コライダー
 * 
 * \author 深沢拓矢
 * \date   April 2026
 *********************************************************************/

#pragma once

#include "Game/Component/Default/Collider/Collider.h"


 /**
 * \brief 球コライダー
 */
class Sphere : public Collider
{

	// メンバ変数の宣言 -----------------------------------------------
private:

	float m_radius;	// 半径

	// プロパティの設定
	BeginProperty()
		AddProperty(m_isTrigger, PropertyType::Bool)
		AddProperty(m_radius, PropertyType::Float)
		AddProperty(m_layerMaskType, PropertyType::Enum)
	EndProperty()

	// コンポーネント名の設定
	SetCompName("Sphere")

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// デフォルトコンストラクタ
	Sphere() = default;

	// コンストラクタ
	Sphere(IGameObject* gameObject);

	// デストラクタ
	~Sphere();

	// 操作
public:

	// アタッチ時の処理
	void Awake() override;

	// コライダーの描画
	void DrawCollider() override {};

	// 取得/設定
public:

	// 半径の取得
	float GetRadius() const { return m_radius * m_transform->GetMaxScale(); }

	// 中心の取得
	DirectX::SimpleMath::Vector3 GetCenter() const { return m_transform->GetWorldPosition(); }

	// 半径の設定
	void SetRadius(float radius) { m_radius = radius; }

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

