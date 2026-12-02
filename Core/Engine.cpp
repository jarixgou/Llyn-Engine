#include "Engine.h"

#include <iostream>

#include "Clock.h"
#include "Scene.h"
#include "Asset/RessourceManager.h"
#include "Component/MeshFIlterPooler.h"
#include "Render/Vulkan/VK_Render.h"
#include "Render/UniformManager.h"
#include "Asset/Model.h"
#include "Entities/ECS.h"

#include "Component/Transform.h"
#include "Component/Camera.h"
#include "Component/Light/LightManager.h"
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_glfw.h"
#include "ImGui/imgui_impl_vulkan.h"
#include "ImGui/imgui_internal.h"

#include "Interface/HierarchyInterface.h"
#include "Interface/InspectorInterface.h"
#include "Interface/AssetExplorerInterface.h"

void Engine::Init()
{
	m_scene = new Scene;
	m_scene->Init();

	m_render = new VK_Render;
	m_render->Init(&m_uniformManager);

	m_lightManager = new LightManager;
	m_lightManager->Init();

	m_hierarchyInterface = new HierarchyInterface;
	m_hierarchyInterface->Init(m_scene);

	m_assetExplorerInterface = new AssetExplorerInterface;
	m_assetExplorerInterface->Init();

	m_clock = new Clock;
	m_clock->Restart();

	MeshFilterPooler::Get().Init();
	RessourceManager::Get().Init();

	m_cameraEditor = new Camera;
	m_cameraTransform = new Transform;
	m_cameraTransform->position.z = -10;
	m_cameraEditor->UpdateMatrices(*m_cameraTransform);

	Entity entity;
	entity.id = m_scene->ecs->CreateEntity();

	//Model* model = RessourceManager::Get().GetRessource<Model>("Assets/Core/Models/Sponza/Sponza.gltf");
	//Model* model = RessourceManager::Get().GetRessource<Model>("Assets/Core/Models/DamagedHelmet/DamagedHelmet.gltf");
	Model* model = RessourceManager::Get().GetRessource<Model>("Assets/Core/Models/Backpack/scene.gltf");
	model->SetModel(m_scene->ecs, &entity);

	Entity dirLight;
	dirLight.name = "Dir Light";
	dirLight.id = m_scene->ecs->CreateEntity();
	Transform dirLightTransform;
	DirLight dirLightComponent;
	m_scene->ecs->AddComponents(dirLight.id, dirLightComponent, dirLightTransform);

	m_scene->hierarchy.emplace_back(dirLight);
	m_scene->hierarchy.emplace_back(entity);
}

void Engine::Update()
{
	const float dt = m_clock->Restart();
	//m_render->Update(m_scene, m_cameraEditor, m_lightManager, m_uniformManager);

	ImGui_ImplGlfw_NewFrame();
	ImGui_ImplVulkan_NewFrame();

	ImGui::NewFrame();
	ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

	m_render->Update(m_scene, m_cameraEditor, m_lightManager, m_uniformManager);

	m_hierarchyInterface->Update();
	InspectorInterface::Update(m_hierarchyInterface->GetSelectedEntity(), m_scene->ecs);
	m_assetExplorerInterface->Update();

	bool demo = false;
	ImGui::ShowDemoWindow(&demo);

	ImGui::Render();

	m_cameraEditor->Update(m_cameraTransform, dt);

#ifndef _NEDITOR
	m_render->DrawEditor(m_scene, m_cameraEditor, m_cameraTransform, m_lightManager, m_uniformManager);
#else
	m_render->Draw(m_scene, m_cameraEditor, m_cameraTransform, m_lightManager, m_uniformManager);
#endif
}

void Engine::Cleanup()
{
	delete m_scene;
	m_scene = nullptr;

	delete m_uniformManager;
	m_uniformManager = nullptr;

	m_render->Cleanup();
	delete m_render;
	m_render = nullptr;
}
