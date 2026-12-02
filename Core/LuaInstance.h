#ifndef LUA_INSTANCE__H
#define LUA_INSTANCE__H

#include "sol/sol.hpp"

#include "Scene.h"
#include "Entities/ECS.h"

struct Entity;

class LuaInstance
{
private:
	sol::state m_state;

	std::unordered_map<std::string, std::function<sol::object(Entity&, sol::this_state)>> m_components;
public:
	static LuaInstance& Get();

	void Init(Scene* _scene);

	sol::state* GetState();

private:
	template<typename T, typename... Args>
	void RegisterComponent(Scene* _scene, sol::state& _state, const std::string& _name, Args&&... _members)
	{
		m_state.new_usertype<T>(_name, std::forward<Args>(_members)...);

		m_components[_name] = [&](Entity& _entity, sol::this_state _s)
			{
				if (_scene->ecs->HasComponent<T>(_entity.id))
				{
					return sol::make_object(_s, sol::lua_nil);
				}

				return sol::make_object(_s, _scene->ecs->GetComponent<T>(_entity.id));
			};
	}
};

#endif