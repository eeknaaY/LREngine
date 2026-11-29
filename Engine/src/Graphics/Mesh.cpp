#include "LR/Graphics/Mesh.hpp"

namespace LR {
	Mesh::Mesh() {

	}

	Mesh::Mesh(const std::vector<Vertex>& Vertices, const std::vector<uint16_t>& Indicies) {
		Core::API_TYPE API = Core::settings.GetAPIUsage();
		
		switch (API) {
		case Core::API_TYPE::VULKAN:
			throw std::runtime_error("Vulkan shaders require the Renderer to be passed with.");
		case Core::API_TYPE::HEADLESS:
			Core::Debug::LogError("Mesh can't be loaded when run as Headless.");
			return;
		default:
			throw std::runtime_error("Invalid/Unsupported graphics API selected for LRMesh.");
		}
	}

	Mesh::Mesh(const std::vector<Vertex>& Vertices, const std::vector<uint16_t>& Indicies, VulkanAPI* api) {
		Core::API_TYPE API = Core::settings.GetAPIUsage();

		switch (API) {
		case Core::API_TYPE::VULKAN:
			m_Mesh = new VulkanMesh(api, Vertices, Indicies);
			break;

		case Core::API_TYPE::HEADLESS:
			Core::Debug::LogError("Mesh can't be loaded when run as Headless.");
			return;

		default:
			throw std::runtime_error("Invalid/Unsupported graphics API selected for LRMesh.");
		}
	}

	Mesh::~Mesh() {

	}

	void Mesh::Bind() {
		if (!m_Mesh) return;
		m_Mesh->Bind();
	}

	void Mesh::SetVertices(const std::vector<Vertex>& vertices) {
		if (!m_Mesh) return;
		m_Mesh->m_Vertices = std::move(vertices);
	}

	void Mesh::SetIndices(const std::vector<uint16_t>& indices) {
		if (!m_Mesh) return;
		m_Mesh->m_Indices = std::move(indices);
	}

	std::vector<Vertex> Mesh::GetVertices()
	{
		if (!m_Mesh) return std::vector<Vertex>();
		return m_Mesh->m_Vertices;
	}

	std::vector<uint16_t> Mesh::GetIndices()
	{
		if (!m_Mesh) return std::vector<uint16_t>();
		return m_Mesh->m_Indices;
	}
}