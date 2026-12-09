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
        ComponentRegistry();
        ~ComponentRegistry();

        template<typename T> requires std::derived_from<T, Components::Component>
        uint64_t GetComponentID() {
            std::string name = typeid(T).name();
            return GetComponentID(name);
        }
        uint64_t GetComponentID(const std::string& name);
        uint64_t GetComponentID(const std::vector<std::string>& names);

        static std::string NormalizeName(const std::string& str);

        uint64_t CalculateArchitectureID(const Entity& entity);
        uint64_t LocalArchitectureIDIndex(uint64_t arcID, uint64_t componentID);

        ECSArchitectureData* GetArchitectureData(uint64_t arcid);
        ECSArchitectureData* CreateArchitectureData(uint64_t arcid);

        // Returns index of new position.
        uint64_t MoveComponents(Entity& entity, uint64_t fromarc, uint64_t toarc);

        template <typename T> requires std::derived_from<T, Components::Component>
        ComponentPointer<T> AddComponent(Entity& entity) {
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
            if (newIndex == UINT64_MAX) return ComponentPointer<T>();


            data->SetStorageValue(componentID, newIndex, &obj);

            Core::Debug::Log(std::format("{}", typeid(T).name()), "Added Component");

            entity.SetIndex(newIndex);
            uint64_t vectorindex = LocalArchitectureIDIndex(arcid, componentID);
            return ComponentPointer<T>(&data->_Storage[vectorindex], newIndex * sizeof(T));
        }

        template <typename T> requires std::derived_from<T, Components::Component>
        uint64_t RemoveComponent(Entity& entity){
            uint64_t toarc = entity.GetArchitectureID();
            uint64_t fromarc = toarc & GetComponentID<T>();

            uint64_t newIndex = MoveComponents(entity, fromarc, toarc);

            ECSArchitectureData* data = GetArchitectureData(toarc);
            data->Free(entity.GetIndex());

            Core::Debug::Log(std::format("{}", typeid(T).name()), "Removed Component");
            return newIndex;
        }

        template <typename T> requires std::derived_from<T, Components::Component>
        ComponentPointer<T> GetComponent(Entity& entity) {
            uint64_t arcid = entity.GetArchitectureID();
            uint64_t index = entity.GetIndex();
            uint64_t componentID = GetComponentID<T>();

            if (!(arcid & componentID)) return ComponentPointer<T>();

            // Just for testing, TODO: Error handling
            ECSArchitectureData* data = GetArchitectureData(arcid);

            return ComponentPointer<T>(&data->_Storage[LocalArchitectureIDIndex(arcid, componentID)], index * sizeof(T));
        }

    private:

        uint64_t m_NextID = 1;
        std::unordered_map<std::string, uint64_t> m_CachedComponentIDs;

        std::unordered_map<uint64_t, ECSArchitectureData> m_CachedComponents;
        std::unordered_map<uint64_t, size_t> m_ComponentSizes;
    };

}


#endif