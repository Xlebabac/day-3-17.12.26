#include <iostream>
#include <string>
#include "Inventory.h"
#include "SearchModule.h"
#include "AuditModule.h"
#include "FileModule.h"

int main() {
    Inventory inv;
    inv.addDevice("Ноутбук Lenovo", "Бухгалтерия", 4, true);
    inv.addDevice("Принтер HP", "Отдел кадров", 7, false);

    std::string input;
    while (true) {
        std::cout << "\n=== InventoCPP ===\n"
                  << "1. Показать все | 2. Поиск | 3. Аудит износа | 4. Сохранить в файл | 0. Выход\n"
                  << "Выбор: ";
        if (!std::getline(std::cin, input)) break;

        if (input == "0") {
            break;
        } else if (input == "1") {
            for (const auto& d : inv.getAll()) {
                std::cout << "[" << d.id << "] " << d.name << " | " << d.department
                          << " | Лет: " << d.yearsInUse << " | Исправен: " << (d.isWorking ? "Да" : "Нет") << "\n";
            }
        } else if (input == "2") {
            std::cout << "1. По отделу | 2. Неисправные: ";
            std::string sub;
            std::getline(std::cin, sub);
            std::vector<Device> found;
            if (sub == "1") {
                std::cout << "Введите отдел: ";
                std::string dept;
                std::getline(std::cin, dept);
                found = SearchModule::findByDepartment(inv.getAll(), dept);
            } else if (sub == "2") {
                found = SearchModule::getBrokenDevices(inv.getAll());
            } else {
                std::cout << "Неверный выбор.\n";
                continue;
            }
            for (const auto& d : found) {
                std::cout << "[" << d.id << "] " << d.name << " (" << d.department << ")\n";
            }
        } else if (input == "3") {
            int toWriteOff = AuditModule::countForWriteOff(inv.getAll());
            std::cout << "Устройств на списание: " << toWriteOff << "\n";
            for (const auto& d : inv.getAll()) {
                if (AuditModule::needsReplacement(d)) {
                    std::cout << "  - [" << d.id << "] " << d.name << " (Лет: " << d.yearsInUse
                              << ", Исправен: " << (d.isWorking ? "Да" : "Нет") << ")\n";
                }
            }
        } else if (input == "4") {
            std::string filename = "devices.csv";
            if (FileModule::saveToFile(inv.getAll(), filename)) {
                std::cout << "Сохранено в " << filename << "\n";
                auto loaded = FileModule::loadFromFile(filename);
                std::cout << "Проверка чтения: загружено записей — " << loaded.size() << "\n";
            } else {
                std::cout << "Ошибка открытия файла.\n";
            }
        } else {
            std::cout << "Введите цифру от 0 до 4.\n";
        }
    }
    return 0;
}
