#ifndef LRCOMPONENTPOINTER_HPP
#define LRCOMPONENTPOINTER_HPP

#include <concepts>

namespace LR {
	namespace Components {
		class Component;
		class ComponentStorage;
	}

	template <typename T> requires std::derived_from<T, Components::Component>
	class ComponentPointer {
	public:
		ComponentPointer(Components::ComponentStorage* storageptr, size_t offset) {
			m_Storage = storageptr;
			m_Offset = offset;
		}

		T* operator->() {
			return GetPtr();
		}

		explicit operator bool() const {
			return GetPtr() != nullptr;
		}

	private:
		T* GetPtr() const {
			void* raw = static_cast<std::byte*>(m_Storage->GetRawPtr());
			return static_cast<T*>(raw);
		}

		Components::ComponentStorage* m_Storage;
		size_t m_Offset = 0;
	};
}

#include "../../../src/ECS/ComponentPointer.cpp"

#endif