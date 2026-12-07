#include "RegistryManager.h"

void RegistryManager::remove_registry(const std::string &registry_name)
{
    m_registry.erase(registry_name);
    m_registry_value_types.erase(registry_name);
}