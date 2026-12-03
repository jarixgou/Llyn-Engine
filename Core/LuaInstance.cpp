#include "LuaInstance.h"

#include "../Math/Vector/Vec3.h"
#include "Scene.h"
#include "Asset/Material.h"
#include "Component/MeshFilter.h"
#include "Component/MeshRender.h"
#include "Component/Transform.h"
#include "Component/Light/DirLight.h"
#include "Component/Light/PointLight.h"
#include "Component/Light/SpotLight.h"
#include "Entities/ECS.h"
#include "Entities/Entity.h"

LuaInstance& LuaInstance::Get()
{
	static LuaInstance instance;
	return instance;
}

void LuaInstance::Init(Scene* _scene)
{
	m_state.open_libraries(sol::lib::base, sol::lib::package, sol::lib::coroutine, sol::lib::string,
		sol::lib::table, sol::lib::math);

	// Init component
	RegisterComponent<Transform>(_scene, m_state, "Transform",
		"rotation", &Transform::rotation,
		"position", &Transform::position,
		"scale", &Transform::scale
	);

	RegisterComponent<MeshRender>(_scene, m_state, "MeshRender",
		"GetMaterial", &MeshRender::GetMaterial,
		"SetMaterial", sol::overload(
			[](MeshRender& _meshRender, const std::string& _name) { _meshRender.SetMaterial(_name); },
			[](MeshRender& _meshRender, Material* _material) { _meshRender.SetMaterial(_material); })
	);

	RegisterComponent<MeshFilter>(_scene, m_state, "MeshFilter",
		"name", &MeshFilter::name
	);

	RegisterComponent<DirLight>(_scene, m_state, "DirectionalLight",
		"direction", &DirLight::dir,
		"ambient", &DirLight::ambient,
		"diffuse", &DirLight::diffuse,
		"specular", &DirLight::specular
	);

	RegisterComponent<PointLight>(_scene, m_state, "PointLight",
		"position", &PointLight::pos,
		"ambient", &PointLight::ambient,
		"diffuse", &PointLight::diffuse,
		"specular", &PointLight::specular,
		"constant", &PointLight::constant,
		"linear", &PointLight::linear,
		"quadratic", &PointLight::quadratic,
		"radius", &PointLight::radius
		);

	RegisterComponent<SpotLight>(_scene, m_state, "SpotLight",
		"position", &SpotLight::pos,
		"direction", &SpotLight::dir,
		"ambient", &SpotLight::ambient,
		"diffuse", &SpotLight::diffuse,
		"specular", &SpotLight::specular,
		"cutOff", &SpotLight::cutOff,
		"outerCutOff", &SpotLight::outerCutOff
		);

	m_state.new_usertype<Entity>("Entity",
		"name", &Entity::name,
		"id", &Entity::id,
		"childs", &Entity::childs,
		"GetComponent", [&](Entity& _entity, const std::string& _componentName, sol::this_state _state)
		{
			if (!m_components.contains(_componentName))
			{
				return sol::make_object(_state, sol::lua_nil);
			}

			return m_components[_componentName](_entity, _state);
		}
	);

	// Init asset
	m_state.new_usertype<Texture>("Texture", 
		);

	// Define math lib in lua
	m_state.new_usertype<Vec3f>("Vec3f",
		sol::constructors<Vec3f(), Vec3f(float, float, float)>(),
		"x", &Vec3f::x, "y", &Vec3f::y, "z", &Vec3f::z,

		"x", &Vec3f::x,
		"y", &Vec3f::y,
		"z", &Vec3f::z,

		sol::meta_function::addition, [](const Vec3f& _a, const Vec3f& _b) { return _a + _b; },
		sol::meta_function::subtraction, [](const Vec3f& _a, const Vec3f& _b) { return _a - _b; },
		sol::meta_function::unary_minus, [](const Vec3f& _a) { return -_a; },
		sol::meta_function::multiplication, sol::overload(
			[](const Vec3f& _a, const Vec3f& _b) { return _a * _b; },
			[](const Vec3f& _a, const float& _b) { return _a * _b; }),
		sol::meta_function::division, sol::overload(
			[](const Vec3f& _a, const Vec3f& _b) { return _a / _b; },
			[](const Vec3f& _a, const float& _b) { return _a / _b; }),
		sol::meta_function::equal_to, [](const Vec3f& _a, const Vec3f& _b) { return _a == _b; },
		"One", &Vec3f::One,
		"Zero", &Vec3f::Zero,
		"Up", &Vec3f::Up,
		"Down", &Vec3f::Down,
		"Right", &Vec3f::Right,
		"Left", &Vec3f::Left,
		"Forward", &Vec3f::Forward,
		"Back", &Vec3f::Back,
		"Length", sol::overload(
			static_cast<void (Vec3f::*)()>(&Vec3f::Normalize),
			static_cast<Vec3f(*)(const Vec3f&)>(&Vec3f::Normalize)
		),
		"Normalize", sol::overload(
			static_cast<void (Vec3f::*)()>(&Vec3f::Normalize),
			static_cast<Vec3f(*)(const Vec3f&)>(&Vec3f::Normalize)
		)
	);
}

sol::state* LuaInstance::GetState()
{
	return &m_state;
}
