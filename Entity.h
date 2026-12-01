#pragma once

#include <algorithm>
#include <string>
#include <vector>

#include <functional>

#include "Component.h"

#include <memory>
#include <type_traits>
#include <ranges>
#define MAX_COMPONENTS 128
#define T_IS_COMPONENT(T) std::is_base_of_v<Component,T>

//TODO: use ranges for iterating over the component vector

class LuaManager;
class EntityManager;
class Entity {
    public:
        Entity() {
            m_id = -1;
        }
        Entity(unsigned int id) {
            m_id = id;
        }
        /// @brief Returns this entity's id
        /// @return the id
        int get_id() const { return m_id; };
        #pragma region C++ component functions
        

        
        /// @brief Construct a new component T
        /// @tparam T type of the component
        /// @return Pointer to the component, will be nullptr if adding the component failed
        /// @deprecated use the other function which returns std::optional<T>
        template <class T>
        T* add_component();

        /// @brief Construct a new component T
        /// @tparam T type of the component
        /// @return std::optional<T>
        /// @note to check wheter the function succedeed, you can use .has_value() or compare it against std::nullopt
        /// @note you can also get the value using the * operator
        template <class T>
        std::optional<T*> add_component();

        /// @brief Move a unique pointer component into the components vector
        /// @param component 
        /// @warning will invalidate the passed pointer
        void add_component_unique_ptr(std::unique_ptr<Component> component);

        

        
        /// @brief Remove a component of type T
        /// @tparam T Type of the component that will be removed
        template <class T>
        void remove_component();

        /// @brief Remove a component of type T
        /// @tparam T Type of the component that will be removed
        /// @return True if the component has been removed, false if not
        template <class T>
        bool remove_component();

        
        /// @brief Checks if this entity has a component of type T
        /// @tparam T Component to be checked
        /// @return True if the component exists, false if not
        template <class T>
        bool has_component();
        #pragma endregion

        
        #pragma region Lua component functions
        

        /// @brief Add a lua component from a file
        /// @param file The file which contains the component
        void add_lua_component(const std::string& file);

        /// @brief Check whether a lua component exists using its source
        /// @param file Source of the lua component
        /// @return True if the component exists, false if not
        bool has_lua_component(const std::string& file);

        /// @brief Remove a lua component using its source
        /// @param file Source of the lua component
        void remove_lua_component(const std::string& file);
        
        #pragma endregion
        

        #pragma region Component functions that in take in name argument

        /// @brief Remove a C++ component by name
        /// @param name Name of the component
        void remove_component_name(const std::string& name);

        /// @brief Add a component by name from the registry
        /// @param registry Registry that will be used to add the component
        /// @param name Name of the component
        void add_component_name(std::unordered_map<std::string,std::function<std::unique_ptr<Component>()>>& registry, const std::string& name);

        /// @brief Check if a component exists by name
        /// @param name Name of the component
        /// @return True if the component exists, false if not
        bool has_component_name(const std::string& name);
        #pragma endregion
        
        /// @brief Call the update function for all attached components
        /// @param luamanager LuaManager
        /// @param entmanager EntityManager
        void update(LuaManager& luamanager,EntityManager& entmanager);
    private:
        std::vector<std::unique_ptr<Component>> m_components;
        std::vector<std::string> m_lua_components;
        int m_id;
};

#pragma region Implmentations
template <class T>
inline T *Entity::add_component()
{
    
    static_assert(T_IS_COMPONENT(T), "T must be a Component");
    if (has_component<T>()) {
        return nullptr;
    }

    if (m_components.size() + 1 > MAX_COMPONENTS) {
        return nullptr;
    }
    std::unique_ptr<T> comp = std::make_unique<T>(this);
    
    T* ptr = comp.get();
    m_components.push_back(std::move(comp));
    comp->on_attach(*this);
    return ptr;
}

template <class T>
inline std::optional<T*> add_component() {
    static_assert(T_IS_COMPONENT(T), "T must be a component");
    
    if (has_component<T>()) {
        return std::nullopt;
    }

    if (m_components.size() + 1 > MAX_COMPONENTS) {
        return std::nullopt;
    }

    
    std::unique_ptr<T> comp = std::make_unique<T>(this);
    
    T* ptr = comp.get();
    m_components.push_back(std::move(comp));
    comp->on_attach(*this);
    return ptr;

};
template <class T>
inline void Entity::remove_component()
{
    static_assert(T_IS_COMPONENT(T), "T must be a Component");

    if (!has_component<T>()) {
        return;
    }
    std::erase_if(
        m_components,
        [this](const std::unique_ptr<Component>& comp){
            const bool should_remove = dynamic_cast<const T*>(comp.get()) != nullptr;
            if (should_remove) {
                comp->on_deattach(*this);
            }
            return should_remove;
        })
    
}

template <class T>
inline bool Entity::has_component()
{
    static_assert(T_IS_COMPONENT(T), "T must be a Component");
    
    bool found = std::any_of(m_components,
        [](const std::unique_ptr<Component>& comp){
            return dynamic_cast<T*>(comp.get()) != nullptr;
        }
    )
}
#pragma endregion