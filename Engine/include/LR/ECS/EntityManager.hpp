#ifndef LRENTITYMANAGER_HPP
#define LRENTITYMANAGER_HPP

#include "ComponentRegistry.hpp"
#include "Entity.hpp"

#include <memory>

namespace LR {

	class EntityManager {
	public:
		template <typename T> requires std::derived_from<T, Components::Component>
		ComponentPointer<T> AddComponent(Entity& entity) {
			entity.AddComponent(ComponentRegistry::NormalizeName(typeid(T).name()));
			entity.SetArchitectureID(m_ComponentRegistry.CalculateArchitectureID(entity));

			if (entity.GetIndex() == UINT64_MAX) {

			} else {
				// Object has been initialized, need to remove it from the other architecture.
			}

			return m_ComponentRegistry.AddComponent<T>(entity);
		}

		template <typename T> requires std::derived_from<T, Components::Component>
		ComponentPointer<T> GetComponent(Entity& entity) {
			return m_ComponentRegistry.GetComponent<T>(entity);
		}

		template <typename T> requires std::derived_from<T, Components::Component>
		bool RemoveComponent(Entity& entity) {
			entity.RemoveComponent(ComponentRegistry::NormalizeName(typeid(T).name()));
			entity.SetArchitectureID(m_ComponentRegistry.CalculateArchitectureID(entity));

			uint64_t newIndex = m_ComponentRegistry.RemoveComponent<T>(entity);
			if (newIndex == UINT64_MAX) return false;

			entity.SetIndex(newIndex);

			return true;
		}

	private:
		ComponentRegistry m_ComponentRegistry;
	};
}


#endif