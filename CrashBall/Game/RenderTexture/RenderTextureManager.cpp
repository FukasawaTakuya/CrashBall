#include "pch.h"
#include "RenderTextureManager.h"

/**
 * \brief コンストラクタ
 * 
 */
RenderTextureMangaer::RenderTextureMangaer()
{
}

/**
 * \brief レンダーテクスチャの作成
 * 
 * \param format フォーマット
 * \param isForward フォワードレンダリングを行うか
 * \param isDepth 深度チェックを行うか
 * \param isNormal 法線情報を保存するか
 * \return 
 */
MyRenderTexture* RenderTextureMangaer::CreateRenderTexture(
	DXGI_FORMAT format, 
	bool isForward, 
	bool isDepth, 
	bool isNormal)
{
	auto renderTextrue = std::make_unique<MyRenderTexture>(format, isForward, isDepth, isNormal);
	renderTextrue->SetDevice(m_device);
	MyRenderTexture* ptr = renderTextrue.get();

	m_renderTextureList.push_back(std::move(renderTextrue));

	return ptr;
}

/**
 * \brief レンダーテクスチャの作成
 *
 * \param format フォーマット
 * \param isForward フォワードレンダリングを行うか
 * \param isDepth 深度チェックを行うか
 * \param isNormal 法線情報を保存するか
 */
MyRenderTexture* RenderTextureMangaer::CreateCustomRenderTexture(
	DXGI_FORMAT format, 
	bool isForward, 
	bool isDepth, 
	bool isNormal)
{
	auto renderTextrue = std::make_unique<MyRenderTexture>(format, isForward, isDepth, isNormal);
	renderTextrue->SetDevice(m_device);
	MyRenderTexture* ptr = renderTextrue.get();

	m_customRenderTextureList.push_back(std::move(renderTextrue));

	return ptr;
}

/**
 * \brief レンダーテクスチャの削除
 * 
 * \param renderTexture レンダーテクスチャ
 */
void RenderTextureMangaer::DeleteRenderTexture(MyRenderTexture* renderTexture)
{
	
	{
		auto it = std::ranges::find_if(m_renderTextureList, [&](const std::unique_ptr<MyRenderTexture>& rt)
			{
				return rt.get() == renderTexture;
			});

		if (it != m_renderTextureList.end())
		{
			m_renderTextureList.erase(it);
			return;
		}
	}

	{
		auto it = std::ranges::find_if(m_customRenderTextureList, [&](const std::unique_ptr<MyRenderTexture>& rt)
			{
				return rt.get() == renderTexture;
			});

		if (it != m_customRenderTextureList.end())
		{
			m_customRenderTextureList.erase(it);
			return;
		}
	}

}

/**
 * \brief CreateWindowSizeDependentResourcesで呼ぶ用
 * 
 * \param rect
 */
void RenderTextureMangaer::SetWindowSizeDependend(const RECT& rect)
{
	for (auto& renderTargetView : m_renderTextureList)
	{
		renderTargetView->SetWindowSizeDependend(rect);
	}
	for (auto& renderTargetView : m_customRenderTextureList)
	{
		renderTargetView->SetWindowSizeDependend(rect);
	}
}
