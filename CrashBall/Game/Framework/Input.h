/*****************************************************************//**
 * \file   Input.h
 * \brief  入力状態を取得するためのグローバル関数一覧
 * 
 * \author 深沢拓矢
 * \date   May 2026
 *********************************************************************/

#pragma once

#include <GamePad.h>

#include "Game/ServiceLocator/ServiceLocator.h"
#include "Game/ServiceLocator/IInputService.h"
#include "ImGui/imgui.h"

namespace Input
{
	// 入力評価の有効化
	inline void EnableInputBind(AcviveInput activeInput)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば有効化
		if (input != nullptr)
		{
			input->EnableInputBind(activeInput);
		}

	}

	// キーの状態を取得
	inline bool GetKeyDown(DirectX::Keyboard::Keys key)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば結果を返す
		if (input != nullptr)
		{
			return input->GetKeyDown(key);
		}
		// なければfalse
		else return false;
	}

	// キートリガーの取得
	inline bool GetKeyTrigger(DirectX::Keyboard::Keys key)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば結果を返す
		if (input != nullptr)
		{
			return input->GetKeyTrigger(key);
		}
		// なければfalse
		else return false;
	}

	// キーリリースの取得 
	inline bool GetKeyRelease(DirectX::Keyboard::Keys key)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば結果を返す
		if (input != nullptr)
		{
			return input->GetKeyRelease(key);
		}
		// なければfalse
		else return false;
	}

	// マウスボタンの状態を取得
	inline bool GetMouseDown(MouseButton mouseButton)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば結果を返す
		if (input != nullptr)
		{
			return input->GetMouseDown(mouseButton);
		}
		// なければfalse
		else return false;
	}

	// マウスボタンのトリガーを取得
	inline bool GetMouseTrigger(MouseButton mouseButton)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば結果を返す
		if (input != nullptr)
		{
			return input->GetMouseTrigger(mouseButton);
		}
		// なければfalse
		else return false;

	}

	// マウスボタンのリリースを取得
	inline bool GetMouseRelease(MouseButton mouseButton)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば結果を返す
		if (input != nullptr)
		{
			return input->GetMouseRelease(mouseButton);
		}
		// なければfalse
		else return false;
	}

	// マウス座標の取得
	inline DirectX::SimpleMath::Vector2 GetMousePos()
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば結果を返す
		if (input != nullptr)
		{
			return input->GetMousePos();
		}
		// なければ(0.0f, 0.0f)
		else return DirectX::SimpleMath::Vector2::Zero;
	}

	// 前フレームのマウス座標の取得
	inline DirectX::SimpleMath::Vector2 GetPrevMousePos()
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば結果を返す
		if (input != nullptr)
		{
			return input->GetPrevMousePos();
		}
		// なければ(0.0f, 0.0f)
		else return DirectX::SimpleMath::Vector2::Zero;
	}

	// ホイール値の取得
	inline int GetWheelValue()
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば結果を返す
		if (input != nullptr)
		{
			return input->GetWheelValue();
		}
		// なければ0
		else return 0;
	}

	// ゲームパッドのトリガーを取得
	inline bool GetGamePadTrigger(PadButton padButton)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば返す
		if (input != nullptr)
		{
			return input->GetGamePadTrigger(padButton);
		}
		else return false;
	}

	// ゲームパッドのリリースを取得
	inline bool GetGamePadRelease(PadButton padButton)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば返す
		if (input != nullptr)
		{
			return input->GetGamePadRelease(padButton);
		}
		else return false;
	}

	// ゲームパッドの状態を取得
	inline bool GetGamePadDown(PadButton padButton)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば返す
		if (input != nullptr)
		{
			return input->GetGamePadDown(padButton);
		}
		else return false;
	}

	// ゲームパッドの押し込み量を取得
	inline float GetGamePadValue(PadButton padButton)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば返す
		if (input != nullptr)
		{
			return input->GetGamePadValue(padButton);
		}
		else return 0.0f;
	}

	// 入力の取得
	inline InputActionState GetInputState(InputAction inpitAction)
	{
		// 入力システム
		static IInputService* input = ServiceLocator::Get<IInputService>();
		// 入力システムが存在すれば返す
		if (input != nullptr)
		{
			return input->GetInputState(inpitAction);
		}
		else return InputActionState{};
	}
}
