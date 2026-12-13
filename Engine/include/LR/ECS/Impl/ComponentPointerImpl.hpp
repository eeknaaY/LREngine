#include "../../Scene/GameObject.hpp"

namespace LR {
	template <typename T> requires std::derived_from<T, Components::Component>
	ComponentPointer<T>::ComponentPointer(GameObject* obj) : m_GameObject(obj) {

	}

	template <typename T> requires std::derived_from<T, Components::Component>
	ComponentPointer<T>::ComponentPointer(GameObject* obj, T* ptr) : m_GameObject(obj),
		m_CachedPointer(ptr) {

	}

	template <typename T> requires std::derived_from<T, Components::Component>
	T* ComponentPointer<T>::GetPtr() {
		if (!m_GameObject) return nullptr;
		uint64_t componentchangeID = m_GameObject->GetComponentChangeGeneration();
		if (m_ComponentChangeID != componentchangeID) {
			m_CachedPointer = m_GameObject->GetRawComponent<T>();
			m_ComponentChangeID = componentchangeID;
		}

		return m_CachedPointer;
	}
}