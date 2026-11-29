#ifndef DEVICE_GROUP_HPP
#define DEVICE_GROUP_HPP

#include "icontrollable.hpp"
#include <concepts>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace smarthome {

/// <summary>
/// Шаблонный класс группы управляемых устройств умного дома.
/// Концепт std::derived_from<T, IControllable> гарантирует на этапе компиляции,
/// что в группу можно поместить только типы, реализующие интерфейс IControllable.
/// </summary>
template <typename T>
    requires std::derived_from<T, IControllable>
class DeviceGroup {
private:
    std::string m_groupName{};
    std::vector<std::unique_ptr<T>> m_devices{};

public:
    explicit DeviceGroup(std::string_view groupName)
        : m_groupName{ groupName } {
    }

    // Обычные (нешаблонные) методы: используют параметр класса T
    [[nodiscard]] std::string_view GetGroupName() const noexcept {
        return m_groupName;
    }

    void Add(std::unique_ptr<T> device) {
        if (device) {
            m_devices.push_back(std::move(device));
        }
    }

    [[nodiscard]] std::size_t Size() const noexcept {
        return m_devices.size();
    }

    [[nodiscard]] T& operator[](std::size_t index) {
        return *m_devices.at(index);
    }

    [[nodiscard]] const T& operator[](std::size_t index) const {
        return *m_devices.at(index);
    }

    [[nodiscard]] std::size_t CountActive() const {
        std::size_t count = 0;
        for (const auto& device : m_devices) {
            if (device->IsActive()) {
                ++count;
            }
        }
        return count;
    }

    void BroadcastCommand(std::string_view command) {
        std::cout << "  [DeviceGroup '" << m_groupName << "'] Рассылка команды '" << command
                  << "' (" << m_devices.size() << " устройств):" << std::endl;
        for (const auto& device : m_devices) {
            device->ExecuteCommand(command);
        }
    }

    std::vector<std::unique_ptr<T>> ReleaseAll() {
        return std::exchange(m_devices, {});
    }

    // Шаблонный метод со своим параметром U (помимо параметра класса T):
    // позволяет перенести все устройства из более специализированной группы U в группу T.
    template <typename U>
        requires std::derived_from<U, T>
    void MergeFrom(DeviceGroup<U>& other) {
        for (auto& device : other.ReleaseAll()) {
            m_devices.push_back(std::move(device));
        }
    }
};

} // namespace smarthome

#endif // DEVICE_GROUP_HPP
