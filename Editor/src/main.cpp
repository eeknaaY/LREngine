#include <LR/Engine.hpp>

int main() {

	LR::Engine engine = LR::Engine(LR::Core::API_TYPE::VULKAN);
	engine.CreateWindow(glm::vec2(850, 800), "");

	std::shared_ptr<LR::Shader> shader = engine.LoadShader("../../Engine/shaders/shader.spv");

	LR::GameObject obj = LR::GameObject();
	obj.SetShader(shader);					// Eventually obj.SetComponent<Shader>() = shader;?
	
	const std::vector<LR::Vertex> vertices = {
		{{-0.5f, -0.5f, 0.0f}, {1.0f, 0.0f, 0.0f}},
		{{0.5f, -0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}},
		{{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}},
		{{-0.5f, 0.5f, 0.0f}, {1.0f, 1.0f, 1.0f}}
	};

	const std::vector<uint16_t> indices = {
		0, 1, 2, 2, 3, 0
	};

	std::shared_ptr<LR::Mesh> mesh = engine.LoadMesh(vertices, indices);

	obj.SetMesh(mesh);
	LR::ComponentPointer<LR::Components::Transform> t = obj.AddComponent<LR::Components::Transform>();
	//LR::ComponentPointer<LR::Components::Texture> te = obj.AddComponent<LR::Components::Texture>();
	t->Position.x = 100.45f;


	LR::ComponentPointer<LR::Components::Transform> _t = obj.GetComponent<LR::Components::Transform>();
	//LR::ComponentPointer<LR::Components::Texture> _te = obj.GetComponent<LR::Components::Texture>();
	if (t) LR::Core::Debug::Log("Component Loaded");

	for (int i = 0; i < 32; i++) {
		LR::GameObject _ = LR::GameObject();
		_.AddComponent<LR::Components::Transform>();
	}

	LR::Core::Debug::Log(std::format("{}", t->Position.x), "Cached Position");

	LR::SubScene subScene = LR::SubScene();
	subScene.AddGameObject(obj);			// Eventually AddGameObject() to a Scene?

	

	// TODO: Vulkan buffer pre-write buffer thingies

	while (engine.IsActive()) {
		engine.Draw(subScene);



		engine.Update();
	}

	return 0;
}