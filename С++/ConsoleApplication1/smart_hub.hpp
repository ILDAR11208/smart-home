#ifndef SMART_HUB_HPP
#define SMART_HUB_HPP

#include "isecurity_policy.hpp"
#include "icontrollable.hpp"
#include "base_device.hpp"
#include <memory>
#include <string>
#include <string_view>
#include <iostream>

namespace smarthome {

/// <summary>
/// Главный контроллер умного дома (SmartHub).
/// В ЛР 6 добавлена перегрузка метода RaiseAlarm по имени устройства и по ссылке на BaseDevice.
/// </summary>
class SmartHub {
private:
    std::string m_hubName;
    std::unique_ptr<ISecurityPolicy> m_policy;

public:
    SmartHub(std::string_view name, std::unique_ptr<ISecurityPolicy> policy)
        : m_hubName(name), m_policy(std::move(policy)) {
        std::cout << "[SmartHub] Хаб '" << m_hubName << "' запущен. Активная политика: "
                  << m_policy->GetPolicyName() << std::endl;
    }

    void SetSecurityPolicy(std::unique_ptr<ISecurityPolicy> newPolicy) {
        std::cout << "\n[SmartHub] Смена политики охраны: '" << m_policy->GetPolicyName()
                  << "' -> '" << newPolicy->GetPolicyName() << "'" << std::endl;
        m_policy = std::move(newPolicy);
    }

    // Версия 1: тревога по строковому имени источника
    void RaiseAlarm(std::string_view deviceName, int severity) const {
        std::cout << "[SmartHub] Тревога (по имени)! Передача объекту политики..." << std::endl;
        m_policy->OnAlarm(deviceName, severity);
    }

    // Версия 2 (перегрузка): тревога по объекту устройства из иерархии BaseDevice
    void RaiseAlarm(const BaseDevice& device, int severity) const {
        std::cout << "[SmartHub] Тревога от устройства [ID " << device.GetId()
                  << "]! Передача объекту политики..." << std::endl;
        m_policy->OnAlarm(device.GetName(), severity);
    }

    void SendEmergencyCommand(IControllable& device, std::string_view command) {
        std::cout << "  [SmartHub -> IControllable] Отправка команды через интерфейс..." << std::endl;
        device.ExecuteCommand(command);
    }

    void TryToggleDevice(BaseDevice& device) {
        std::cout << "  Проверка возможности управления '" << device.GetName() << "'..." << std::endl;
        if (auto* controllable = dynamic_cast<IControllable*>(&device)) {
            if (controllable->IsActive()) {
                controllable->TurnOff();
            } else {
                controllable->TurnOn();
            }
        } else {
            std::cout << "  -> Устройство не поддерживает интерфейс IControllable." << std::endl;
        }
    }
};

} // namespace smarthome

#endif // SMART_HUB_HPP
