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

        template <typename T> requires std::derived_from<T, Components::Component>
        ComponentPointer<T> AddComponent(Entity& entity) {
            T obj = T();

            uint64_t arcid = entity.GetArchitectureID();

            uint64_t componentID = GetComponentID<T>();
            m_ComponentSizes[componentID] = sizeof(T);

            int componentArcID = LocalArchitectureIDIndex(arcid, componentID);
            ECSArchitectureData* data = GetArchitectureData(arcid);

            if (!data) {
                // need to create architecturedata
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

                data = GetArchitectureData(arcid);
            }

            
            uint64_t freeIndex = data->GetFreeIndex();
            uint64_t oldArcid = arcid & ~componentID;
            ECSArchitectureData* oldData = GetArchitectureData(oldArcid);
            if (oldData) {
                for (int i = 0; i < oldData->_Storage.size(); i++) {
                    uint64_t _componentID = oldData->_Storage[i].ComponentID;
                    data->SetStorageValue(_componentID, freeIndex, oldData->GetFromIndex<T>(LocalArchitectureIDIndex(oldArcid, _componentID), entity.GetIndex()));
                }
            }

            data->SetStorageValue(componentID, freeIndex, &obj);



            entity.SetIndex(freeIndex);
            uint64_t vectorindex = LocalArchitectureIDIndex(arcid, componentID);
            return ComponentPointer<T>(&data->_Storage[vectorindex], freeIndex);
        }

        template <typename T> requires std::derived_from<T, Components::Component>
        void RemoveComponent(Entity& entity){
            // Move other components
            // Free indexe
        }

        template <typename T> requires std::derived_from<T, Components::Component>
        ComponentPointer<T> GetComponent(Entity& entity) {
            uint64_t arcid = entity.GetArchitectureID();
            uint64_t index = entity.GetIndex();
            uint64_t componentID = GetComponentID<T>();

            // Just for testing, TODO: Error handling
            ECSArchitectureData* data = GetArchitectureData(arcid);

            return ComponentPointer<T>(&data->_Storage[LocalArchitectureIDIndex(arcid, componentID)], index);
        }

    private:

        uint64_t m_NextID = 1;
        std::unordered_map<std::string, uint64_t> m_CachedComponentIDs;

        std::unordered_map<uint64_t, ECSArchitectureData> m_CachedComponents;
        std::unordered_map<uint64_t, size_t> m_ComponentSizes;
    };

}


#endif