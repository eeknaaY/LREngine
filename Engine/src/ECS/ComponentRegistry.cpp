#include "LR/ECS/ComponentRegistry.hpp"

// Forward decl.
#include "LR/ECS/ComponentPointer.hpp"

#include "LR/ECS/Events/OutOfSyncECS.hpp"
#include "LR/Core/EventSystem/EventHandler.hpp"

namespace LR {
    ComponentRegistry::ComponentRegistry() {
        
    }

    ComponentRegistry::~ComponentRegistry() {

    }

    uint64_t ComponentRegistry::GetComponentID(const std::string& name){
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

    uint64_t ComponentRegistry::GetComponentID(const std::vector<std::string>& names){
        uint64_t id = 0;

        for (const std::string& name : names) id += GetComponentID(name);

        return id;
    }

    std::string ComponentRegistry::NormalizeName(const std::string& str){
        size_t pos = str.find_last_of(':');

        if (pos == std::string::npos)
            return str;

        return str.substr(pos + 1);
    }

    uint64_t ComponentRegistry::CalculateArchitectureID(const Entity& entity){
        return GetComponentID(entity.GetComponents());
    }

    uint64_t ComponentRegistry::LocalArchitectureIDIndex(uint64_t arcID, uint64_t componentID){
        uint64_t val = std::popcount(arcID << (64 - componentID)) - 1;
        ::LR::Core::Debug::Log(std::format("{}, arcID: {}. componentID: {}.", val, arcID, componentID), "Local ArchID");
        return val;
    }

    ECSArchitectureData* ComponentRegistry::GetArchitectureData(uint64_t arcid){
        auto it = m_CachedComponents.find(arcid);
        if (it != m_CachedComponents.end()) {
            return &it->second;
        }
        else {
            return nullptr;
        }
    }
}