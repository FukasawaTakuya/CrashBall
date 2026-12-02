/*****************************************************************//**
 * \file   StageController.h
 * \brief  ステージ操作コンポーネント
 * 
 * \author 深沢拓矢
 * \date   May 2026
 *********************************************************************/

#pragma once

#include "IWallMeshGetter.h"
#include "IFloorMeshGetter.h"
#include "IPaintConsumer.h"

#include "Game/Component/Default/Component.h"
#include "Game/Component/Default/Collider/Mesh.h"
#include "Game/Component/Default/Renderer/ModelRenderer.h"
#include "Game/Component/Default/Physics/Transform.h"
#include "Game/Component/Default/Other/ComputShaderController.h"

#include "Game/ScriptableObject/ScriptableObject.h"
#include "Game/ScriptableObject/GameColor.h"

/**
 * \brief ステージ操作コンポーネント
 */
class  StageController : 
	public Component,			// 基底コンポーネント
	public IFloorMeshGetter,	// 床メッシュ関連情報取得
	public IPaintEraser		// ペイント消費
{
	static constexpr int TEAM_NUM = 8;			// チーム数
	static constexpr int BIN_NUM = 128;			// ビン数
	static constexpr int BIN_WIDTH = 400;		// ビンの幅
	static constexpr int CONSUM_NUM = 70000;	// 消費ペイント数

	// メンバ変数の宣言 -----------------------------------------------
private:

	// ゲームカラー
	const GameColor* m_gameColor = nullptr;
	
	// コンポーネントのキャッシュ
	Mesh* m_meshCollider = nullptr;	
	Transform* m_transform = nullptr;
	ModelRenderer* m_modelRenderer;

	// モデル
	const MyModel* m_model = nullptr;

	// コンピュートシェーダーに渡す色情報
	DirectX::SimpleMath::Color m_colors[TEAM_NUM];

	// コンピュートシェーダーからデータを書き込む
	uint32_t m_pixelCount[TEAM_NUM] = { 0, 0, 0, 0, 0, 0, 0, 0 };

	// コンピュートシェーダー操作クラス
	ComputShaderController* m_computShaderController;

	// 時間打ち込みヒストグラム
	uint32_t m_hist[TEAM_NUM * BIN_NUM];

	// ヒストグラム計算バッファの定数バッファのポインタ
	ConstantBufferInfo* m_histCBufferInfo;

	// 消去ピクセルカウント用
	uint32_t m_partialCount[1];	

	std::vector<Triangle*> m_floorMesh;		// 床メッシュ

	std::unordered_map<Triangle*, DirectX::SimpleMath::Color> m_floorMeshColor;	// 床メッシュの色情報

	int m_playerMeshCount = 0;	// プレイヤーが塗った面の数
	int m_enemyMeshCount = 0;	// 敵が塗ったの面の数
	int m_normalMeshCount = 0;	// 何も塗られていない面の数
	float m_floorNormalY = 0.0f;// 床判定基準になる法線のY成分

	bool m_isCalculate = true;

	// プロパティの設定
	BeginProperty()
		AddProperty(m_isCalculate, PropertyType::Bool)
	EndProperty()

	// コンポーネント名の設定
	SetCompName("StageController")

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:
	// コンストラクタ
	StageController(IGameObject* gameObject);

	// デストラクタ
	~StageController() = default;

	// 操作
public:

	// アタッチ時の処理
	void Awake();

	// 開始処理
	void Start(const GameContext& gameContext) override;

	// 更新
	void Update(const GameContext& gameContext) override;

	// 描画
	void Render(const RenderContext& renderContext) override;

	// ペイント消去
	void ErasePaint(int id, int eraseNum) override;

	// 取得/設定
public:

	// プレイヤーが塗った面の数の取得
	int GetPlayerMeshCount() const override
	{
		return m_playerMeshCount;
	}

	// 敵が塗ったの面の数の取得
	int GetEnemyMeshCount() const override
	{
		return m_enemyMeshCount;
	}

	// 何も塗られていない面の数の取得
	int GetNormalMeshCount() const override
	{
		return m_normalMeshCount;
	}

	// 面の合計の取得
	int GetTotalMeshCount() const override
	{
		return 2048 * 2048;
	}

	// 内部実装
private:

	// 面に色を塗る
	void PaintFace(Triangle* face, const DirectX::SimpleMath::Color& color);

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

	// 面を塗る
	void PaintFace(const DirectX::SimpleMath::Color& color, int id);

	// 衝突点からUV座標を求める
	DirectX::SimpleMath::Vector2 CalcUV(
		const DirectX::SimpleMath::Vector3& p,
		const Vertex& a,
		const Vertex& b,
		const Vertex& c);

	DirectX::SimpleMath::Vector2 To2DPosition(
		const DirectX::SimpleMath::Vector3& axisX,
		const DirectX::SimpleMath::Vector3& axisY,
		const DirectX::SimpleMath::Vector3& origin,
		const DirectX::SimpleMath::Vector3& point);
};