#include "LR/ECS/ComponentRegistry.hpp"

// Forward decl.
#include "LR/ECS/ComponentPointer.hpp"

#include "LR/Core/EventSystem/EventHandler.hpp"

namespace LR {
    ComponentRegistry::ComponentRegistry() {
        
    }

    ComponentRegistry::~ComponentRegistry() {

    }

    uint64_t ComponentRegistry::GetComponentID(const std::string& name) {
        std::string normalizedName = NormalizeName(name);
        auto it = m_CachedComponentIDs.find(normalizedName);
        if (it != m_CachedComponentIDs.end()) {
            return it->second;
        }

        uint64_t id = m_NextID;
        m_NextID <<= 1;
        m_CachedComponentIDs[normalizedName] = id;
        Core::Debug::Log(std::format("Name: {}\t\tID: {}", ComponentRegistry::NormalizeName(normalizedName), id), "Caching Component");

        return id;
    }

    uint64_t ComponentRegistry::GetComponentID(const std::vector<std::string>& names) {
        uint64_t id = 0;

        for (const std::string& name : names) id += GetComponentID(name);

        return id;
    }

    std::string ComponentRegistry::NormalizeName(const std::string& str) {
        size_t pos = str.find_last_of(':');

        if (pos == std::string::npos)
            return str;

        return str.substr(pos + 1);
    }

    uint64_t ComponentRegistry::CalculateArchitectureID(const Entity& entity) {
        return GetComponentID(entity.GetComponents());
    }

    uint64_t ComponentRegistry::LocalArchitectureIDIndex(uint64_t arcID, uint64_t componentID) {
        uint64_t val = std::popcount(arcID << (64 - componentID)) - 1;
        return val;
    }

    ECSArchitectureData* ComponentRegistry::GetArchitectureData(uint64_t arcid) {
        auto it = m_CachedComponents.find(arcid);
        if (it != m_CachedComponents.end()) {
            return &it->second;
        }
        else {
            return nullptr;
        }
    }

    ECSArchitectureData* ComponentRegistry::CreateArchitectureData(uint64_t arcid) {
        ECSArchitectureData newData = ECSArchitectureData(arcid);
        uint64_t arcidcopy = arcid;
        while (arcidcopy) {
            uint64_t bit = arcidcopy & -arcidcopy;

            newData.Register(m_ComponentSizes[bit], bit);

            arcidcopy &= arcidcopy - 1;
        }

        m_CachedComponents.insert_or_assign(
            arcid,
            ECSArchitectureData(std::move(newData))
        );

        return GetArchitectureData(arcid);
    }

    uint64_t ComponentRegistry::MoveComponents(Entity& entity, uint64_t fromarc, uint64_t toarc) {
        bool removingComponent = fromarc > toarc;
        uint64_t changeComponentID = fromarc ^ toarc;
        
        ECSArchitectureData* moveFromData = GetArchitectureData(fromarc);

        ECSArchitectureData* moveToData = GetArchitectureData(toarc);
        if (!moveToData) moveToData = CreateArchitectureData(toarc);

        uint64_t freeIndex = moveToData->GetFreeIndex();
        if (moveFromData) {
            for (int i = 0; i < moveFromData->_Storage.size(); i++) {
                uint64_t _componentID = moveFromData->_Storage[i].ComponentID;
                if (_componentID == changeComponentID && removingComponent) continue;
                void* dataToMove = moveFromData->GetFromIndex(LocalArchitectureIDIndex(fromarc, _componentID), entity.GetIndex());
                moveToData->SetStorageValue(_componentID, freeIndex, dataToMove);
            }

            Core::Debug::Log(std::format("{}", moveFromData->_Storage.size()), "Amount of Components Moved");
        }

        return freeIndex;
    }
}