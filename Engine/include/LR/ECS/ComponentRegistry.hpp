#ifndef LRCOMPONENTREGISTRY_HPP
#define LRCOMPONENTREGISTRY_HPP

#include "Components/Component.hpp"
#include "Entity.hpp"
#include "../Core/Core.hpp"

#include "ECSArchitectureData.hpp"

#include "Components/Transform.hpp"
#include "Components/Texture.hpp"

#include <memory>
#include <type_traits>


namespace LR {

    class ComponentRegistry {
    public:
        LR_TEST ComponentRegistry();
        LR_TEST ~ComponentRegistry();

        template<typename T> requires std::derived_from<T, Components::Component>
        uint64_t GetComponentID() {
            std::string name = typeid(T).name();
            return GetComponentID(name);
        }

        LR_API uint64_t GetComponentID(const std::string& name);
        LR_API uint64_t GetComponentID(const std::vector<std::string>& names);

        LR_API static std::string NormalizeName(const std::string& str);

        LR_API uint64_t CalculateArchitectureID(const Entity& entity);
        LR_API uint64_t LocalArchitectureIDIndex(uint64_t arcID, uint64_t componentID);

        LR_API ECSArchitectureData* GetArchitectureData(uint64_t arcid);
        LR_API ECSArchitectureData* CreateArchitectureData(uint64_t arcid);

        // Returns index of new position.
        LR_API uint64_t MoveComponents(Entity& entity, uint64_t fromarc, uint64_t toarc);

        template <typename T> requires std::derived_from<T, Components::Component>
        T* AddComponent(Entity& entity) {
            T obj = T();

            uint64_t arcid = entity.GetArchitectureID();

            uint64_t componentID = GetComponentID<T>();
            m_ComponentSizes[componentID] = sizeof(T);

            ECSArchitectureData* data = GetArchitectureData(arcid);

            if (!data) {
                data = CreateArchitectureData(arcid);
            }
            
            uint64_t oldArcid = arcid & ~componentID;

            uint64_t newIndex = MoveComponents(entity, oldArcid, arcid);
            if (newIndex == UINT64_MAX) return nullptr;


            data->SetStorageValue(componentID, newIndex, &obj);

            Core::Debug::Log(std::format("{}", typeid(T).name()), "Added Component");

            entity.SetIndex(newIndex);
            void* compData = data->GetFromIndex(LocalArchitectureIDIndex(arcid, componentID), newIndex);
            return reinterpret_cast<T*>(compData);
        }

        template <typename T> requires std::derived_from<T, Components::Component>
        uint64_t RemoveComponent(Entity& entity){
            uint64_t toarc = entity.GetArchitectureID();
            uint64_t fromarc = toarc | GetComponentID<T>();

            uint64_t newIndex = MoveComponents(entity, fromarc, toarc);

            ECSArchitectureData* data = GetArchitectureData(toarc);
            data->Free(entity.GetIndex());

            Core::Debug::Log(std::format("{}", typeid(T).name()), "Removed Component");
            return newIndex;
        }

        template <typename T> requires std::derived_from<T, Components::Component>
        T* GetRawComponent(Entity& entity) {
            uint64_t arcid = entity.GetArchitectureID();
            uint64_t index = entity.GetIndex();
            uint64_t componentID = GetComponentID<T>();

            if (!(arcid & componentID)) return nullptr;

            // Just for testing, TODO: Error handling
            ECSArchitectureData* data = GetArchitectureData(arcid);
            if (!data) return nullptr;

            void* compData = data->GetFromIndex(LocalArchitectureIDIndex(arcid, componentID), index);
            return reinterpret_cast<T*>(compData);
        }

    private:

        uint64_t m_NextID = 1;
        std::unordered_map<std::string, uint64_t> m_CachedComponentIDs;

        std::unordered_map<uint64_t, ECSArchitectureData> m_CachedComponents;
        std::unordered_map<uint64_t, size_t> m_ComponentSizes;
    };

}


#endif