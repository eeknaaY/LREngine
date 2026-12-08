#include "LR/ECS/ComponentStorage.hpp"
#include "LR/Core/Debug.hpp"

namespace LR::Components {
	ComponentStorage::ComponentStorage(const size_t& component, const uint64_t startingAllocationCount, const uint64_t& componentID) {
		m_IndividualSize = component;
		ComponentID = componentID;
		AllocateMemory(m_IndividualSize * startingAllocationCount);

	}

	ComponentStorage::~ComponentStorage() {
		free(m_Storage);
	}

	void ComponentStorage::SetValue(uint64_t index, void* ptr) {
		assert(m_Storage != nullptr);
		assert(index < m_TotalSize / m_IndividualSize);

		void* offsetPtr = static_cast<char*>(m_Storage) + index * m_IndividualSize;
		memcpy(offsetPtr, ptr, m_IndividualSize);
	}

	void ComponentStorage::AllocateMemory(size_t totalSize) {
		void* newPtr = realloc(m_Storage, totalSize);

		if (!newPtr) {
			::LR::Core::Debug::LogError("Component malloc failed to allocate.");
			free(m_Storage);
			return;
		}

		m_Storage = newPtr;
		m_TotalSize = totalSize;
	}
}