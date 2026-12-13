#ifndef LRCOMPONENTPOINTER_HPP
#define LRCOMPONENTPOINTER_HPP

#include <concepts>
#include "../Core/Export.hpp"

namespace LR {
	// Forward Decl.
	namespace Components {
		class Component;
	}
	class GameObject;
	//

	template <typename T> requires std::derived_from<T, Components::Component>
	class ComponentPointer {
	public:
		ComponentPointer();
		ComponentPointer(GameObject* obj);
		ComponentPointer(GameObject* obj, T* ptr);

		T* operator->() {
			return GetPtr();
		}

		explicit operator bool() {
			return GetPtr() != nullptr;
		}

	private:
		T* GetPtr();

		uint64_t m_ComponentChangeID = 0;
		T* m_CachedPointer = nullptr;
		GameObject* m_GameObject = nullptr;
	};
}

#endif