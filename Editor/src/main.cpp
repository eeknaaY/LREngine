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

	auto transform = obj.AddComponent<LR::Components::Transform>();
	auto texture = obj.AddComponent<LR::Components::Texture>();

	auto transform2 = obj.GetComponent<LR::Components::Transform>();
	auto texture2 = obj.GetComponent<LR::Components::Texture>();

	if (!obj.GetComponent<LR::Components::Texture>()) LR::Core::Debug::Log("Component Not Loaded (Destroyed probably)");

	LR::SubScene subScene = LR::SubScene();
	subScene.AddGameObject(obj);			// Eventually AddGameObject() to a Scene?
	
	// TODO: ComponentStorage isnt freeing memory on destroy (mem leak)
	// TODO: Vulkan buffer pre-write buffer thingies

	while (engine.IsActive()) {
		engine.Draw(subScene);



		engine.Update();
	}

	return 0;
}