/*****************************************************************//**
 * \file   Shader.h
 * \brief  シェーダー操作クラス
 * 
 * \author 深沢拓矢
 * \date   October 2026
 *********************************************************************/

#pragma once
#include "d3d11shader.h"
#include <d3dcompiler.h>
#include <variant>

#include "Game/ResourceManager/Interface/IShaderManager.h"
#include "Game/Shader/ShaderResourcesPtr.h"

 /**
  * \brief シェーダー操作クラス
  */
class  Shader {

	// メンバ変数の宣言 -----------------------------------------------
private:

	ShaderVariant m_shader;										// シェーダー
	ID3DBlob* m_blob = nullptr;									// バイナリ情報
	std::vector<ConstantBufferPtr> m_constantBuffer;			// 定数バッファ
	std::vector<ShaderTextrueResource> m_shaderTextrueInfo;			// シェーダに渡すテクスチャ情報
	std::vector<RWStructuredBufferResourcePtr> m_rwStructuredBuffer;	// 書き込み可能構造化バッファ情報
	std::vector<RWShaderTextrueResourcePtr> m_rwStructuredTexture;		// 書き込み可能シェーダーテクスチャ
	ID3D11InputLayout* m_inputLayout;							// 入力レイアウト

	// メンバ関数の宣言 -------------------------------------------------
	// コンストラクタ/デストラクタ
public:

	// コンストラクタ
	Shader();

	// デストラクタ
	~Shader() = default;

	// 操作
public:

	// サブリソースの更新
	void UpdateSubResources(ID3D11DeviceContext1* conetxt);

	// バインド
	void Bind(ID3D11DeviceContext1* context);

	// バインド解除
	void ReleaseBind(ID3D11DeviceContext1* context);

	// UAVをCPUにコピー
	void CopyResource(ID3D11DeviceContext1* context);

	// RWStructuredのUAVの作成
	void CreateRWStructuredUAV(const std::string& uavName, int uavCount);

	// RWTextrueのUAVの作成
	void CreateRWTextureUAV(const std::string& rwTexName, ID3D11Texture2D* texture);

	// レンダーターゲットをコピーしてRWTextrueのUAVを作成
	void CreateRWTextureUAVWithCopy(const std::string& rwTexName, ID3D11Texture2D* texture);

	// CPU側のUAVデータの格納先の設定
	void SetCpuData(const std::string& uavName, void* cpudata);

	// 実体を持っているかどうか
	bool IsHasShader()
	{
		return m_blob != nullptr;
	}

	// 取得/設定
public:

	// バイナリ情報の取得
	ID3DBlob* GetBlob() const { return m_blob; }

	// 定数バッファ情報の取得
	ConstantBufferInfo* GetConstatntBufferInfo(const std::string& name)
	{
		auto it = std::ranges::find_if(m_constantBuffer,
			[&](ConstantBufferPtr& cbuffer)
			{
				return name == cbuffer.info.name;
			});

		if (it != m_constantBuffer.end())
		{
			return &it->info;
		}
		else
		{
			return nullptr;
		}
	}

	// シェーダに渡すテクスチャ情報の取得
	ShaderTextrueResource* GetShaderTextrueInfo(const std::string& name)
	{
		auto it = std::ranges::find_if(m_shaderTextrueInfo,
			[&](ShaderTextrueResource& info)
			{
				return name == info.name;
			});

		if (it != m_shaderTextrueInfo.end())
		{
			return it._Ptr;
		}
		else
		{
			return nullptr;
		}
	}

	// 入力レイアウトの取得
	ID3D11InputLayout* GetInputLayOut() const
	{
		return m_inputLayout;
	}

	// シェーダの設定
	void SetShader(ShaderInfo* shaderInfo);

	// 内部実装
private:
};
