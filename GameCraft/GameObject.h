#pragma once

#include "glc2d.h"
#include "Component.h"
#include <vector>
#include <memory>
#include <utility>

using std::vector;

struct Transform
{
	VEC2  position { 0.0f, 0.0f };
	VEC2  scale	   { 1.0f, 1.0f };
	float rotation {};
};

class GameObject
{
public:
	virtual ~GameObject();

	virtual int Init();
	virtual int Destroy();
	virtual int Update();
	virtual int Render(const VEC2& viewOffset);

	template<typename T>
	T* AddComponent()
	{
		if (auto* check = GetComponent<T>())
			return check;

		auto component = std::make_unique<T>();
		T* result = component.get();

		m_Components.push_back(std::move(component));

		return result;
	}

	template<typename T>
	T* GetComponent()
	{
		for (const auto& component : m_Components)
		{
			if (auto* result = dynamic_cast<T*>(component.get()))
				return result;
		}

		return nullptr;
	}

public:
	Transform m_Transform;
	bool      m_IsActive { true };

protected:
	vector<std::unique_ptr<Component>> m_Components;
};