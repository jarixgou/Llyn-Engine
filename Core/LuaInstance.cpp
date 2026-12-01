#include "LuaInstance.h"

#include "../Math/Vector/Vec3.h"

LuaInstance& LuaInstance::Get()
{
	static LuaInstance instance;
	return instance;
}

void LuaInstance::Init()
{
	m_state.open_libraries(sol::lib::base, sol::lib::package, sol::lib::coroutine, sol::lib::string,
		sol::lib::table, sol::lib::math);

	m_state.new_usertype<Vec3f>("Vec3f",
		sol::constructors<Vec3f(), Vec3f(float, float, float)>(),
		"x", &Vec3f::x, "y", &Vec3f::y, "z", &Vec3f::z,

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
