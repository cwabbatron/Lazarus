#pragma once

#include <unordered_map>
#include <any>
#include <string>
#include <optional>
#include <typeinfo>
#include <print>    
using Registry = std::unordered_map<std::string,std::any>;
class RegistryManager {
    public:
        RegistryManager();
        
        template <class T>
        void add_registry(const std::string& registry_name);

        void remove_registry(const std::string& registry_name);

        template <class T>
        std::optional<T> get(const std::string& registry_name, const std::string& key_name);

        template <class T>
        std::optional<std::unordered_map<std::string,T>> get_registry_reference(const std::string& registry_name);
        
        template <class T>
        void set(const std::string& registry_name, const std::string& key_name, T value);

        bool has(const std::string& registry_name, const std::string& key_name);
    private:
        std::unordered_map<std::string,Registry> m_registry;
        std::unordered_map<std::string,std::reference_wrapper<const std::type_info>> m_registry_value_types;

};

template <class T>
inline void RegistryManager::add_registry(const std::string &registry_name)
{
    m_registry[registry_name] = {};
    m_registry_value_types.insert({registry_name,std::cref(typeid(T))});
}

template <class T>
inline std::optional<T> RegistryManager::get(const std::string &registry_name, const std::string &key_name)
{  
    try {
        return std::any_cast<T>(m_registry.at(registry_name).at(key_name));
    } catch(const std::bad_any_cast& casterror) {
        std::println("Error getting value at registry {} at key {}, value is not type specified.",registry_name,key_name);
    } catch (const std::out_of_range& rangeerror) {
        std::println("Error getting value at registry {} at key {}, value does not exist.",registry_name,key_name);
    }

    return std::nullopt;
}

template <class T>
inline std::optional<std::unordered_map<std::string, T>> RegistryManager::get_registry_reference(const std::string &registry_name)
{
    try {
        return m_registry.at(registry_name);
    } catch (const std::out_of_range& error) {
        return std::nullopt;
    }
}

template <class T>
inline void RegistryManager::set(const std::string &registry_name, const std::string &key_name, T value)
{
    if (typeid(T) != m_registry_value_types.at(registry_name).get()) {
        throw std::runtime_error(std::format("Error! type that was passed in ({}) does not match type of registry {} ({})",typeid(T).name(),registry_name,m_registry_value_types.at(registry_name).get().name()));
    }
}
