/*****************************************************************//**
 * \file   ReticleController.h
 * \brief  照準操作クラス
 * 
 * \author 深沢拓矢
 * \date   December 2026
 *********************************************************************/

#pragma once

#include "Game/Component/Default/Component.h"

#include "Game/Component/Player/PlayerController.h"
#include "Game/Component/Default/Physics/RectTransform.h"
#include "Game/Component/Default/Renderer/SpriteRenderer.h"

/**
 * @brief　照準操作クラス
 */
class  ReticleController : public Component {

	// メンバ変数の宣言 -------------------------------------------------
private:

	PlayerController* m_pPlayerController	= nullptr;
	Camera* m_pCamera						= nullptr;

	RectTransform* m_rectTransform;
	SpriteRenderer* m_spriteRenderer;

	// プロパティの設定
	BeginProperty()
		AddProperty(m_pPlayerController,	PropertyType::Component)
		AddProperty(m_pCamera,				PropertyType::Component)
	EndProperty()

	// コンポーネント名の設定
	SetCompName("ReticleController")

		// メンバ関数の宣言 -------------------------------------------------
		// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	ReticleController(IGameObject* gameObject);

	// デストラクタ
	~ReticleController() = default;

	// 操作
public:

	// アタッチ時の処理
	void Awake() override;
	// 開始処理
	void Start(const GameContext& gameContext) override;
	// 更新
	void Update(const GameContext& gameContext) override;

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