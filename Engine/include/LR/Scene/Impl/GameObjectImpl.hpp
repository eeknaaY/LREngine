
namespace LR {
	template <typename T> requires std::derived_from<T, Components::Component>
	ComponentPointer<T> GameObject::AddComponent() {
		if (GetComponent<T>()) return nullptr;

		T* ptr = m_EntityManager.AddComponent<T>(m_Entity);
		m_ComponentChangeGeneration++;
		return ComponentPointer<T>(this, ptr);
	}

	template <typename T> requires std::derived_from<T, Components::Component>
	ComponentPointer<T> GameObject::GetComponent() {
		T* ptr = m_EntityManager.GetRawComponent<T>(m_Entity);
		return ComponentPointer<T>(this, ptr);
	}
}