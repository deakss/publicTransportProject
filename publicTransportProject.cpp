// publicTransportProject.cpp
#include <iostream>
#include <Windows.h>
#include <stdio.h>
#include <vector>
#include <typeinfo>
#include <string>
#include <sstream>
#include <memory>       // unique_ptr
#include <limits>       // numeric_limits

// подключаем все заголовки классов
#include "PublicTransport.h"
#include "Bus.h"
#include "EBus.h"
#include "Trolleybus.h"
#include "Tram.h"
#include "ETram.h"
#include "MetroTrain.h"
#include "ElectricVehicle.h"

using namespace std;

// --- Утилиты ---
bool tryParseInt(const string& str1, int& output);

// --- Меню (вывод) ---
void printMainMenu();
void printCreateTypeMenu();
void printListMenu();
void printTransportChooseMenuPrompt();
void printTransportActionsMenu(const PublicTransport* item);
void printTransportEditMenuPrompt();
void printTransportDeleteMenuPrompt();
void printTransportPassMenuPrompt();

// --- Обработчики ---
void handleCreate(vector<unique_ptr<PublicTransport>>& transports);
void handleList(const vector<unique_ptr<PublicTransport>>& transports);
void handleChoose(vector<unique_ptr<PublicTransport>>& transports);
void handleFindByRoute(const vector<unique_ptr<PublicTransport>>& transports);

// --- Вспомогательные для работы с выбранным элементом ---
void actionsMenu(vector<unique_ptr<PublicTransport>>& transports, size_t index);
void editMenu(vector<unique_ptr<PublicTransport>>& transports, size_t index);
void deleteMenu(vector<unique_ptr<PublicTransport>>& transports, size_t index);
void passMenu(vector<unique_ptr<PublicTransport>>& transports, size_t index);

// --- Вывод всех / найденных элементов ---
void printAllTransport(const vector<unique_ptr<PublicTransport>>& pubTrans);
void printAllTransport(const vector<PublicTransport*>& pubTransPtrList); // перегрузка для отображения результатов поиска

// --- Поиск ---
vector<PublicTransport*> findByRoute(const vector<unique_ptr<PublicTransport>>& pubTrans, const string& route);

bool tryParseInt(const string& str1, int& output)
{
    stringstream ss(str1);
    if (!(ss >> output)) return false;
    char c;
    if (ss >> c) return false;
    return true;
}

// ----------------- Меню -----------------

void printMainMenu()
{
    cout << "Меню:" << endl;
    cout << "1. Создать транспорт" << endl;
    cout << "2. Вывести весь транспорт" << endl;
    cout << "3. Выбрать транспорт" << endl;
    cout << "4. Поиск по маршруту" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите действие: ";
}

// Меню выбора типа транспорта при создании
void printCreateTypeMenu()
{
    cout << "Выберите тип транспорта для создания:" << endl;
    cout << "1. Автобус" << endl;
    cout << "2. Электробус" << endl;
    cout << "3. Троллейбус" << endl;
    cout << "4. Трамвай" << endl;
    cout << "5. Автономный трамвай" << endl;
    cout << "6. Поезд метро" << endl;
    cout << "0. Отмена" << endl;
    cout << "Выберите тип: ";
}

void printListMenu()
{
    // вспомогательная: просто место для расширения
    cout << "Список всего транспорта:" << endl << endl;
}

void printTransportChooseMenuPrompt()
{
    cout << "Введите номер транспорта для выбора или 0 для выхода: ";
}

void printTransportActionsMenu(const PublicTransport* item)
{
    if (item)
    {
        item->printTransportInfo();
    }
    cout << endl;
    cout << "Выберите действие:" << endl;
    cout << "1. Отредактировать данные" << endl;
    cout << "2. Удалить транспорт" << endl;
    cout << "3. Изменить количество пассажиров" << endl;
    cout << "0. Назад" << endl;
    cout << "Выберите действие: ";
}

void printTransportEditMenuPrompt()
{
    cout << "Выберите, какие данные хотите изменить:" << endl;
    cout << "1. Маршрут" << endl;
    cout << "2. Вместимость" << endl;
    cout << "0. Назад" << endl;
    cout << "Выберите действие: ";
}

void printTransportDeleteMenuPrompt()
{
    cout << "Вы точно хотите удалить выбранный транспорт?" << endl;
    cout << "1. Да" << endl;
    cout << "0. Нет" << endl;
    cout << "Выберите действие: ";
}

void printTransportPassMenuPrompt()
{
    cout << "Введите кол-во пассажиров (положительное - зашли, отрицательное - вышли). Введите 0 для выхода." << endl;
    cout << "Ввод: ";
}

// ----------------- Обработчики -----------------

// Создать транспорт: сначала выбор типа -> ввод маршрута -> ввод вместимости -> дополнительные параметры при необходимости
void handleCreate(vector<unique_ptr<PublicTransport>>& transports)
{
    system("cls");
    string line;
    int choice = -1;

    while (true)
    {
        printCreateTypeMenu();
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, choice))
        {
            cout << "Неверный ввод. Нажмите Enter, чтобы повторить...";
            getline(cin, line);
            system("cls");
            continue;
        }
        break;
    }

    if (choice == 0) return;

    // ввод маршрута
    string route;
    cout << "Введите номер маршрута: ";
    getline(cin, route);
    if (route.empty()) route = "0";

    // ввод вместимости
    int cap = 0;
    while (true)
    {
        cout << "Введите вместимость транспорта: ";
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, cap))
        {
            cout << "Неверный ввод, введите число. Нажмите Enter...";
            getline(cin, line);
            system("cls");
            continue;
        }
        break;
    }

    // в зависимости от выбранного типа создаём соответствующий объект
    switch (choice)
    {
    case 1: // Bus
    {
        int doors = 0;
        cout << "Введите количество дверей: ";
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, doors)) doors = 2;
        // Bus(const string& type = "Автобус", const string& route = "0", int cap = 0, int doors = 2);
        transports.push_back(make_unique<Bus>(string("Автобус"), route, cap, doors));
        break;
    }
    case 2: // EBus (спросим запас хода)
    {
        int rangeKm = 0;
        int doors = 0;
        cout << "Введите запас хода электробуса (км): ";
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, rangeKm)) rangeKm = 0;
        cout << "Введите количество дверей: ";
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, doors)) doors = 2;
        transports.push_back(make_unique<EBus>("Электробус", route, cap, doors, rangeKm));
        break;
    }
    case 3: // Trolleybus
    {
        int doors = 0;
        bool psu = false;
        string ans;

        cout << "Введите количество дверей: ";
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, doors)) doors = 2;

        cout << "Имеется ли система ПШУ (Введите 'Да' или 'Нет'): ";
        if (!getline(cin, ans)) return;

        for (char& c : ans) c = tolower(c);

        if (ans == "да" || ans == "yes" || ans == "y")
            psu = true;
        else if (ans == "нет" || ans == "no" || ans == "n")
            psu = false;
        else
            psu = false;

        transports.push_back(
            make_unique<Trolleybus>("Троллейбус", route, cap, doors, psu)
        );
        break;
    }

    case 4: // Tram
    {
        int cars = 1;

        cout << "Введите количество вагонов трамвая: ";
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, cars) || cars <= 0) cars = 1;

        transports.push_back(make_unique<Tram>("Трамвай", route, cap, cars));
        break;
    }

    case 5: // ETram (autonomous tram)
    {
        int cars = 1;
        int rangeKm = 0;

        cout << "Введите количество вагонов трамвая: ";
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, cars) || cars <= 0) cars = 1;

        cout << "Введите запас хода автономного трамвая (км): ";
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, rangeKm) || rangeKm < 0) rangeKm = 0;

        transports.push_back(make_unique<ETram>("Автономный трамвай", route, cap, cars, rangeKm));
        break;
    }

    case 6: // MetroTrain
    {
        int cars = 4;
        cout << "Введите количество вагонов в составе: ";
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, cars)) cars = 4;
        transports.push_back(make_unique<MetroTrain>(route, cap, cars));
        break;
    }
    default:
        cout << "Неверный выбор типа транспорта." << endl;
        cout << "Нажмите Enter, чтобы вернуться...";
        getline(cin, line);
        return;
    }

    cout << "Транспорт создан успешно." << endl;
}

// Вывод всего транспорта
void printAllTransport(const vector<unique_ptr<PublicTransport>>& pubTrans)
{
    system("cls");
    if (pubTrans.empty())
    {
        cout << "Список транспорта пуст." << endl;
        return;
    }

    for (size_t i = 0; i < pubTrans.size(); ++i)
    {
        cout << "Транспорт номер " << i + 1 << ":" << endl;
        pubTrans[i]->printTransportInfo();
        cout << endl;
    }
}

// Печать найденного транспорта
void printAllTransport(const vector<PublicTransport*>& pubTransPtrList)
{
    system("cls");
    if (pubTransPtrList.empty())
    {
        cout << "Ничего не найдено." << endl;
        return;
    }

    for (size_t i = 0; i < pubTransPtrList.size(); ++i)
    {
        cout << "Найденный транспорт " << i + 1 << ":" << endl;
        pubTransPtrList[i]->printTransportInfo();
        cout << endl;
    }
}

// Поиск — возвращает указатели на элементы в оригинальном векторе (не копии)
vector<PublicTransport*> findByRoute(const vector<unique_ptr<PublicTransport>>& pubTrans, const string& route)
{
    vector<PublicTransport*> result;
    for (const auto& uptr : pubTrans)
    {
        if (uptr && uptr->isRoute(route))
            result.push_back(uptr.get());
    }
    return result;
}

// Обработчик поиска
void handleFindByRoute(const vector<unique_ptr<PublicTransport>>& transports)
{
    system("cls");
    string route;
    cout << "Введите номер маршрута, по которому нужно найти транспорт: ";
    if (!getline(cin, route)) return;

    vector<PublicTransport*> found = findByRoute(transports, route);
    printAllTransport(found);

    cout << endl << "Нажмите Enter, чтобы вернуться в меню...";
    string dummy; getline(cin, dummy);
    system("cls");
}

// Выбор транспорта (показываем список и просим индекс)
void handleChoose(vector<unique_ptr<PublicTransport>>& transports)
{
    if (transports.empty())
    {
        cout << "Список транспорта пуст, сначала добавьте его в меню '1.'";
        return;
    }

    printAllTransport(transports);
    string line;
    int choice = -1;

    while (true)
    {
        printTransportChooseMenuPrompt();
        if (!getline(cin, line)) return;
        if (!tryParseInt(line, choice))
        {
            cout << "Неверный ввод: введите, пожалуйста, число" << endl;
            cout << "Нажмите Enter, чтобы продолжить...";
            getline(cin, line);
            system("cls");
            printAllTransport(transports);
            continue;
        }
        if (choice < 0 || static_cast<size_t>(choice) > transports.size())
        {
            cout << "Неверный ввод: транспорта с таким номером не существует" << endl;
            cout << "Нажмите Enter, чтобы продолжить...";
            getline(cin, line);
            system("cls");
            printAllTransport(transports);
            continue;
        }
        break;
    }

    if (choice == 0) return;
    size_t idx = static_cast<size_t>(choice - 1);
    actionsMenu(transports, idx);
}

// actionsMenu: работа с конкретным транспортом (по индексу)
void actionsMenu(vector<unique_ptr<PublicTransport>>& transports, size_t index)
{
    if (index >= transports.size()) return;
    string line;
    int choice = -1;

    while (true)
    {
        system("cls");
        printTransportActionsMenu(transports[index].get());

        if (!getline(cin, line)) return;
        if (!tryParseInt(line, choice))
        {
            cout << "Неверный ввод: введите, пожалуйста, число" << endl;
            cout << "Нажмите Enter, чтобы продолжить...";
            getline(cin, line);
            continue;
        }

        switch (choice)
        {
        case 1:
            editMenu(transports, index);
            break;
        case 2:
            deleteMenu(transports, index);
            return; // если удалили — выходим в главное меню
        case 3:
            passMenu(transports, index);
            break;
        case 0:
            return;
        default:
            cout << "Пожалуйста, выберите одно из действий." << endl;
            cout << "Нажмите Enter, чтобы продолжить...";
            getline(cin, line);
            break;
        }
    }
}

// editMenu: редактирование маршрута/вместимости + уникальных параметров
void editMenu(vector<unique_ptr<PublicTransport>>& transports, size_t index)
{
    if (index >= transports.size()) return;

    string line;
    int choice = -1;

    while (true)
    {
        system("cls");

        cout << "Текущие данные выбранного транспорта:" << endl;
        transports[index]->printTransportInfo();
        cout << endl;

        cout << "Выберите параметр для редактирования:\n"
            << "1. Маршрут\n"
            << "2. Вместимость\n"
            << "3. Уникальные параметры (специфичные для типа)\n"
            << "0. Назад\n"
            << "> ";

        if (!getline(cin, line)) return;
        if (!tryParseInt(line, choice))
        {
            cout << "Ошибка: нужно число. Enter...";
            getline(cin, line);
            continue;
        }

        switch (choice)
        {
        case 1: // маршрут
        {
            cout << "Введите новый маршрут: ";
            if (!getline(cin, line)) return;
            transports[index]->setRoute(line);
            cout << "Маршрут обновлён.\n";
            break;
        }

        case 2: // вместимость
        {
            cout << "Введите новую вместимость: ";
            if (!getline(cin, line)) return;
            int newCap;
            if (!tryParseInt(line, newCap))
            {
                cout << "Ошибка: требуется число. Enter...";
                getline(cin, line);
                continue;
            }
            transports[index]->setCapacity(newCap);
            cout << "Вместимость обновлена.\n";
            break;
        }

        case 3: // уникальные параметры
        {
            system("cls");
            cout << "Редактирование уникальных параметров\n\n";

            PublicTransport* base = transports[index].get();

            // Tram
            if (auto tram = dynamic_cast<Tram*>(base))
            {
                int newCars = 0;
                cout << "Текущее количество вагонов (трамвай): "
                    << tram->getCarriageCount() << endl;
                cout << "Введите новое количество вагонов: ";

                if (!getline(cin, line)) return;
                if (tryParseInt(line, newCars) && newCars > 0)
                {
                    tram->setCarriageCount(newCars);
                    cout << "Количество вагонов обновлено.\n";
                }
                else cout << "Неверное число.\n";
            }

            // MetroTrain
            if (auto metro = dynamic_cast<MetroTrain*>(base))
            {
                int newCars = 0;
                cout << "\nТекущее количество вагонов (метро): "
                    << metro->getCarCount() << endl;
                cout << "Введите новое количество вагонов: ";

                if (!getline(cin, line)) return;
                if (tryParseInt(line, newCars) && newCars > 0)
                {
                    metro->setCarCount(newCars);
                    cout << "Количество вагонов обновлено.\n";
                }
                else cout << "Неверное число.\n";
            }

            // ElectricVehicle
            if (auto ev = dynamic_cast<ElectricVehicle*>(base))
            {
                int newRange = 0;
                cout << "\nТекущий запас хода: " << ev->getBatteryRange() << endl;
                cout << "Введите новый запас хода: ";

                if (!getline(cin, line)) return;
                if (tryParseInt(line, newRange) && newRange >= 0)
                {
                    ev->setBatteryRange(newRange);
                    cout << "Запас хода обновлён.\n";
                }
                else cout << "Неверное число.\n";
            }

            // Bus
            if (auto bus = dynamic_cast<Bus*>(base))
            {
                int doors = 0;
                cout << "\nТекущее количество дверей: " << bus->getDoorCount() << endl;
                cout << "Введите новое количество дверей: ";

                if (!getline(cin, line)) return;
                if (tryParseInt(line, doors) && doors > 0)
                {
                    bus->setDoorCount(doors);
                    cout << "Количество дверей обновлено.\n";
                }
                else cout << "Неверное число.\n";
            }

            // Trolleybus
            if (auto tro = dynamic_cast<Trolleybus*>(base))
            {
                cout << "\nЕсть ли ПШУ? (да/нет): ";
                string ans;
                if (!getline(cin, ans)) return;

                bool psu = false;
                if (ans == "да" || ans == "Да" || ans == "yes" || ans == "Yes")
                    psu = true;

                tro->setPPRS(psu);
                cout << "ПШУ обновлено.\n";
            }

            cout << "\nНажмите Enter...";
            getline(cin, line);
            break;
        }

        case 0:
            return;

        default:
            cout << "Неверный выбор. Enter...";
            getline(cin, line);
            break;
        }

        cout << "\nНажмите Enter, чтобы продолжить...";
        getline(cin, line);
    }
}

// Удаление
void deleteMenu(vector<unique_ptr<PublicTransport>>& transports, size_t index)
{
    if (index >= transports.size()) return;
    string line;
    int choice = -1;

    while (true)
    {
        system("cls");
        cout << "Выбранный транспорт:" << endl;
        transports[index]->printTransportInfo();
        cout << endl;
        printTransportDeleteMenuPrompt();

        if (!getline(cin, line)) return;
        if (!tryParseInt(line, choice))
        {
            cout << "Неверный ввод. Нажмите Enter...";
            getline(cin, line);
            continue;
        }

        if (choice == 1)
        {
            transports.erase(transports.begin() + index);
            cout << "Транспорт удалён. Нажмите Enter...";
            getline(cin, line);
            system("cls");
            return;
        }
        else if (choice == 0)
        {
            return;
        }
        else
        {
            cout << "Неверный выбор. Нажмите Enter...";
            getline(cin, line);
        }
    }
}

// passMenu: изменить количество пассажиров
void passMenu(vector<unique_ptr<PublicTransport>>& transports, size_t index)
{
    if (index >= transports.size()) return;
    string line;
    int number = 0;

    while (true)
    {
        system("cls");
        transports[index]->printTransportInfo();
        transports[index]->printRemainedCap();
        cout << endl;
        printTransportPassMenuPrompt();

        if (!getline(cin, line)) return;
        if (!tryParseInt(line, number))
        {
            cout << "Неверный ввод: нужно число. Нажмите Enter...";
            getline(cin, line);
            continue;
        }

        if (number == 0) return;

        transports[index]->insertPassengers(number);
        cout << endl << "Операция выполнена. Нажмите Enter...";
        getline(cin, line);
    }
}

// handleList — вывод списка
void handleList(const vector<unique_ptr<PublicTransport>>& transports)
{
    printAllTransport(transports);
    cout << endl << "Нажмите Enter, чтобы вернуться в меню...";
    string dummy; getline(cin, dummy);
    system("cls");
}

// ------------------------------------------------------
// main
// ------------------------------------------------------
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<unique_ptr<PublicTransport>> transports;

    string line;
    int choice = -1;

    while (true)
    {
        printMainMenu();
        if (!getline(cin, line)) break;

        if (!tryParseInt(line, choice))
        {
            cout << "Неверный ввод: введите, пожалуйста, число" << endl;
            cout << "Нажмите Enter, чтобы продолжить...";
            getline(cin, line);
            system("cls");
            continue;
        }

        switch (choice)
        {
        case 1:
            handleCreate(transports);
            break;
        case 2:
            handleList(transports);
            break;
        case 3:
            handleChoose(transports);
            break;
        case 4:
            handleFindByRoute(transports);
            break;
        case 0:
            return 0;
        default:
            cout << "Пожалуйста, выберите одно из действий с помощью ввода соответствующего числа." << endl;
            cout << "Нажмите Enter, чтобы продолжить...";
            getline(cin, line);
            system("cls");
            break;
        }

        cout << endl << "Нажмите Enter, чтобы вернуться в меню...";
        getline(cin, line);
        system("cls");
    }

    return 0;
}
