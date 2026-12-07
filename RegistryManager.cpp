#include "RegistryManager.h"
#include <functional>
#include <memory>
#include "Component.h"
RegistryManager::RegistryManager()
{
    add_registry<int>("m_component_table_references");
    add_registry<std::function<std::unique_ptr<Component>>>("m_component_registry");
    add_registry<std::string>("m_component_name_registry");

}

void RegistryManager::remove_registry(const std::string &registry_name)
{
    m_registry.erase(registry_name);
    m_registry_value_types.erase(registry_name);
}

bool RegistryManager::has(const std::string &registry_name, const std::string &key_name)
{
    return m_registry.at(registry_name).find(key_name) != m_registry.at(registry_name).end();
}
