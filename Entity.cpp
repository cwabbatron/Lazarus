#include "Entity.h"
#include <iostream>
#include "LuaManager.h"


void Entity::add_component_name(std::unordered_map<std::string, std::function<std::unique_ptr<Component>()>> &registry, const std::string &name)
{
    
    
    
    std::unique_ptr<Component> comp = registry.at(name)();

    
    Component* ptr = comp.get();
    add_component_unique_ptr(std::move(comp));
    ptr->on_attach(*this);
}

bool Entity::has_component_name(const std::string &name)
{
    bool found = std::ranges::any_of(m_components,[name](const std::unique_ptr<Component>& comp){
        return comp->get_name() == name;
    });

    return found;
}

void Entity::update(LuaManager &luamanager,EntityManager& entmanager)
{
    for (auto& comp : m_components) {
        comp->update(*this);
    }

    const std::vector<std::string> lua_components = m_lua_components;
    for (const auto& luacomp : lua_components) {
        if (has_lua_component(luacomp)) {
            luamanager.execute_lua_update_on_entity(*this, luacomp,entmanager);
        }
    } 
}

void Entity::add_component_unique_ptr(std::unique_ptr<Component> component)
{
    component->on_attach(*this);
    m_components.push_back(std::move(component));
}

void Entity::add_lua_component(const std::string &file)
{
    if (!has_lua_component(file)) {
        m_lua_components.push_back(file);
    }
}

bool Entity::has_lua_component(const std::string &file)
{
    bool exists = std::ranges::contains(m_lua_components,file);

    return exists;
}

void Entity::remove_lua_component(const std::string &file)
{
    if (!has_lua_component(file)) { return; };

    std::erase(m_lua_components,file);
}

void Entity::remove_component_name(const std::string &name)
{
    
    std::erase_if(
        m_components,
        [name](const std::unique_ptr<Component>& comp) {
            return comp->get_name() == name;
        }
    );
}
