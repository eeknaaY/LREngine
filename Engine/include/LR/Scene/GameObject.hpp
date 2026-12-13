#ifndef LRGAMEOBJECT_HPP
#define LRGAMEOBJECT_HPP

#include "../Graphics/Mesh.hpp"
#include "../Graphics/Shader.hpp"
#include "../ECS/EntityManager.hpp"
#include "../ECS/ComponentPointer.hpp"

#include "../Core/Export.hpp"

namespace LR {

	class GameObject {
	public:
		LR_API GameObject();
		LR_API ~GameObject();

		LR_API void SetShader(const std::shared_ptr<Shader>& shader);
		LR_API void SetMesh(const std::shared_ptr<Mesh>& shader);

		LR_API std::shared_ptr<Shader> GetShader();
		LR_API std::shared_ptr<Mesh> GetMesh();

		template <typename T> requires std::derived_from<T, Components::Component>
		ComponentPointer<T> AddComponent();

		template <typename T> requires std::derived_from<T, Components::Component>
		ComponentPointer<T> GetComponent();

		template <typename T> requires std::derived_from<T, Components::Component>
		T* GetRawComponent() {
			return m_EntityManager.GetRawComponent<T>(m_Entity);
		}

		template <typename T> requires std::derived_from<T, Components::Component>
		bool RemoveComponent() {
			m_ComponentChangeGeneration++;
			return m_EntityManager.RemoveComponent<T>(m_Entity);
		}

		uint64_t GetComponentChangeGeneration() const { return m_ComponentChangeGeneration; }

	private:
		LR_API static EntityManager m_EntityManager;
		Entity m_Entity;

		uint64_t m_ComponentChangeGeneration = 0;

		std::shared_ptr<Mesh> m_Mesh;
		std::shared_ptr<Shader> m_Shader;
	};
}

#include "../ECS/Impl/ComponentPointerImpl.hpp"
#include "Impl/GameObjectImpl.hpp"

#endif