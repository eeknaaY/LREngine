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
		ComponentPointer() {
			
		}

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

		void Nullify(){
			m_Storage = nullptr;
			m_Offset = 0;
		}

	private:
		T* GetPtr() const {
			if (!m_Storage) return nullptr;

			void* raw = static_cast<std::byte*>(m_Storage->GetRawPtr()) + m_Offset;
			return static_cast<T*>(raw);
		}

		Components::ComponentStorage* m_Storage = nullptr;
		size_t m_Offset = 0;
	};
}

#include "../../../src/ECS/ComponentPointer.cpp"

#endif