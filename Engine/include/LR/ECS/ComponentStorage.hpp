#ifndef LRCOMPONENTSTORAGE_HPP
#define LRCOMPONENTSTORAGE_HPP

#include "Components/Transform.hpp"
#include "LR/Core/Debug.hpp"

#include <span>

namespace LR::Components {
	class ComponentStorage {
	public:
		ComponentStorage(const size_t& componentsize, const uint64_t startingAllocationCount, const uint64_t& componentID);
		~ComponentStorage();

		ComponentStorage(ComponentStorage&& other) noexcept
			: m_Storage(other.m_Storage),
			m_IndividualSize(other.m_IndividualSize),
			m_TotalSize(other.m_TotalSize),
			ComponentID(other.ComponentID)
		{
			other.m_Storage = nullptr;
		}

		ComponentStorage& operator=(ComponentStorage&& other) noexcept {
			if (this != &other) {
				m_Storage = other.m_Storage;
				m_IndividualSize = other.m_IndividualSize;
				m_TotalSize = other.m_TotalSize;
				ComponentID = other.ComponentID;

				other.m_Storage = nullptr;
			}

			return *this;
		}

		template <typename T> requires std::derived_from<T, Components::Component>
		T* GetFromIndex(uint64_t index) {
			void* ptr = static_cast<std::byte*>(m_Storage) + index * m_IndividualSize;
			return static_cast<T*>(ptr);
		}

		void* GetFromIndex(uint64_t index) {
			void* ptr = static_cast<std::byte*>(m_Storage) + index * m_IndividualSize;
			return ptr;
		}

		template <typename T> requires std::derived_from<T, Components::Component>
		std::span<T> GetAll() {
			T* data = static_cast<T*>(m_Storage);
			return std::span<T>(data, m_TotalSize / m_IndividualSize);
		}

		LR_API void SetValue(uint64_t index, void* ptr);
		void AllocateMemory(size_t size);

		size_t GetTotalSize() const { return m_TotalSize; }
		void* GetRawPtr() const { return m_Storage; }

		uint64_t ComponentID;

	private:

		void* m_Storage = nullptr;

		size_t m_IndividualSize = 0;
		size_t m_TotalSize = 0;

	};
}


#endif