#ifndef DEVICE_UTILS_HPP
#define DEVICE_UTILS_HPP

#include "base_device.hpp"
#include <memory>
#include <string_view>
#include <vector>

namespace smarthome {

using DeviceRegistry = std::vector<std::unique_ptr<BaseDevice>>;

/// <summary>
/// Перегрузка 1: поиск устройства в реестре по названию.
/// </summary>
[[nodiscard]] inline const BaseDevice* FindDevice(const DeviceRegistry& registry, std::string_view name) {
    for (const auto& device : registry) {
        if (device && device->GetName() == name) {
            return device.get();
        }
    }
    return nullptr;
}

/// <summary>
/// Перегрузка 2: поиск устройства в реестре по числовому идентификатору (ID).
/// </summary>
[[nodiscard]] inline const BaseDevice* FindDevice(const DeviceRegistry& registry, int id) {
    for (const auto& device : registry) {
        if (device && device->GetId() == id) {
            return device.get();
        }
    }
    return nullptr;
}

} // namespace smarthome

#endif // DEVICE_UTILS_HPP
