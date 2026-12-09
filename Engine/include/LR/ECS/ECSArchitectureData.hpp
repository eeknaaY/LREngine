#ifndef LRECSARCHITECTUREDATA_HPP
#define LRECSARCHITECTUREDATA_HPP

#include "ComponentStorage.hpp"
#include "ComponentPointer.hpp"

#include <algorithm>
#include <vector>

namespace LR {
    class ECSArchitectureData {
    public:
        ECSArchitectureData(uint64_t architecture);
        ~ECSArchitectureData();

        ECSArchitectureData(ECSArchitectureData&& other) noexcept
            : ArchitectureSignature(other.ArchitectureSignature),    
            _Storage(std::move(other._Storage)),
            m_FreeIndices(std::move(other.m_FreeIndices))
        {
            m_MaximumObjects = other.m_MaximumObjects;
            m_CurrentObjects = other.m_CurrentObjects;
        }

        ECSArchitectureData& operator=(ECSArchitectureData&& other) noexcept
        {
            if (this == &other)
                return *this;

            ArchitectureSignature = other.ArchitectureSignature;
            _Storage = std::move(other._Storage);
            m_FreeIndices = std::move(other.m_FreeIndices);

            m_MaximumObjects = other.m_MaximumObjects;
            m_CurrentObjects = other.m_CurrentObjects;

            return *this;
        }

        void Register(const uint64_t& componentSize, const uint64_t& componentID) {
            if (!(componentID & ArchitectureSignature)) {
                Core::Debug::LogMinor("Attempted to add component to wrong architecture.");
            }

            auto it = std::find_if(_Storage.begin(), _Storage.end(),
                [componentID](const Components::ComponentStorage& a) {
                    return a.ComponentID > componentID;
                }
                );

            m_MaximumObjects = 16;
            if (it != _Storage.end()) {
                size_t index = std::distance(_Storage.begin(), it);
                _Storage.emplace(it, componentSize, m_MaximumObjects, componentID);
            }
            else {
                _Storage.emplace_back(componentSize, m_MaximumObjects, componentID);
            }

        }

        uint64_t GetFreeIndex() {
            if (!m_FreeIndices.empty()) {
                uint64_t val = m_FreeIndices.back();
                m_FreeIndices.pop_back();
                return val;
            }

            if (m_CurrentObjects >= m_MaximumObjects) {
                m_MaximumObjects *= 2;
                for (Components::ComponentStorage& storage : _Storage) {
                    storage.AllocateMemory(storage.GetTotalSize() * 2);
                }
            }


            return m_CurrentObjects++;
        }

        template <typename T> requires std::derived_from<T, Components::Component>
        T* GetFromIndex(uint64_t vectorindex, uint64_t index) {
            if (index > m_MaximumObjects) {
                ::LR::Core::Debug::LogError("Attempted to index outside of ComponentStorage");
            }

            return _Storage[vectorindex].GetFromIndex<T>(index);
        }

        void* GetFromIndex(uint64_t vectorindex, uint64_t index) {
            if (index > m_MaximumObjects) {
                ::LR::Core::Debug::LogError("Attempted to index outside of ComponentStorage");
            }

            return _Storage[vectorindex].GetFromIndex(index);
        }

        template <typename T> requires std::derived_from<T, Components::Component>
        std::span<T> GetAll(uint64_t vectorindex) {
            return _Storage[vectorindex].GetAll<T>();
        }

        void SetStorageValue(uint64_t componentID, uint64_t index, void* componentptr) {
            if (!(componentID & ArchitectureSignature)) return;

            auto it = std::find_if(_Storage.begin(), _Storage.end(),
                [componentID](Components::ComponentStorage& p) {
                    return p.ComponentID == componentID;
                });

            if (it != _Storage.end()) {
                Components::ComponentStorage& storage = *it; // Object found
                storage.SetValue(index, componentptr);
            }
        }

        void Free(uint64_t index) {
            m_FreeIndices.push_back(index);
        }

        uint64_t ArchitectureSignature = 0;
        std::vector<Components::ComponentStorage> _Storage;
    private:
        std::vector<uint64_t> m_FreeIndices;

        size_t m_CurrentObjects = 0;
        size_t m_MaximumObjects = 0;

    };
}


#endif