#include <iostream>
#include <string>
#include <limits>
#include <clocale>
#include "Route.h"
#include "RouteArray.h"
#include "FileProcessor.h"
#include "Exceptions.h"

int readInt(const std::string& prompt) {
    std::cout << prompt;
    int value;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw InvalidInputException("ожидалось целое число");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s))
        throw InvalidInputException("не удалось прочитать строку");
    return s;
}

void printMenu() {
    std::cout << "\n=== Лабораторная работа №2. Вариант 11 (ROUTE) ===\n";
    std::cout << "1. Ввести 8 маршрутов с клавиатуры (с очисткой текущего списка)\n";
    std::cout << "2. Добавить маршрут на заданную позицию\n";
    std::cout << "3. Удалить маршрут по позиции\n";
    std::cout << "4. Редактировать маршрут по позиции\n";
    std::cout << "5. Показать все маршруты\n";
    std::cout << "6. Сортировать маршруты по номеру\n";
    std::cout << "7. Найти маршруты по пункту отправления/назначения\n";
    std::cout << "8. Скопировать существующий маршрут (демонстрация копирования)\n";
    std::cout << "9. Задание 2: обработать файл (строки без двузначных чисел)\n";
    std::cout << "10. Создать файл с текстом (ввод с клавиатуры)\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите пункт: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    RouteArray routes;
    bool running = true;

    while (running) {
        printMenu();
        try {
            int choice = readInt("");
            switch (choice) {
            case 1: {
                routes.clear();
                std::cout << "Введите данные для 8 маршрутов.\n";
                for (int i = 0; i < 8; ++i) {
                    std::cout << "\nМаршрут #" << (i + 1) << ":\n";
                    ROUTE* r = new ROUTE();
                    try {
                        std::cin >> *r;
                    } catch (...) {
                        delete r;
                        throw;
                    }
                    routes.addAt(routes.getSize(), r);
                }
                routes.sortByNumber();
                std::cout << "\nВведённые маршруты упорядочены по возрастанию номеров:\n";
                for (int i = 0; i < routes.getSize(); ++i)
                    std::cout << routes.getAt(i) << "\n";
                break;
            }
            case 2: {
                int pos = readInt("Позиция для вставки (0.." + std::to_string(routes.getSize()) + "): ");
                ROUTE* r = new ROUTE();
                try {
                    std::cin >> *r;
                } catch (...) {
                    delete r;
                    throw;
                }
                try {
                    routes.addAt(pos, r);
                } catch (...) {
                    delete r;
                    throw;
                }
                std::cout << "Маршрут добавлен.\n";
                break;
            }
            case 3: {
                if (routes.isEmpty()) throw EmptyArrayException();
                int idx = readInt("Индекс для удаления (0.." + std::to_string(routes.getSize() - 1) + "): ");
                routes.removeAt(idx);
                std::cout << "Маршрут удалён.\n";
                break;
            }
            case 4: {
                if (routes.isEmpty()) throw EmptyArrayException();
                int idx = readInt("Индекс для редактирования (0.." + std::to_string(routes.getSize() - 1) + "): ");
                ROUTE& r = routes.getAt(idx);
                std::cout << "Текущие данные: " << r << "\n";
                std::cout << "Введите новые данные:\n";
                std::cin >> r;
                std::cout << "Данные обновлены.\n";
                break;
            }
            case 5: {
                if (routes.isEmpty()) {
                    std::cout << "Список маршрутов пуст.\n";
                } else {
                    std::cout << "Список маршрутов:\n";
                    for (int i = 0; i < routes.getSize(); ++i)
                        std::cout << i << ": " << routes.getAt(i) << "\n";
                }
                break;
            }
            case 6: {
                if (routes.isEmpty()) throw EmptyArrayException();
                routes.sortByNumber();
                std::cout << "Маршруты отсортированы по возрастанию номеров.\n";
                break;
            }
            case 7: {
                if (routes.isEmpty()) throw EmptyArrayException();
                std::string point = readLine("Введите название пункта: ");
                routes.printRoutesByPoint(point);
                break;
            }
            case 8: {
                if (routes.isEmpty()) throw EmptyArrayException();
                int src = readInt("Индекс копируемого маршрута (0.." + std::to_string(routes.getSize() - 1) + "): ");
                int dst = readInt("Позиция для копии (0.." + std::to_string(routes.getSize()) + "): ");
                ROUTE* copy = new ROUTE(routes.getAt(src));
                try {
                    routes.addAt(dst, copy);
                } catch (...) {
                    delete copy;
                    throw;
                }
                std::cout << "Копия маршрута добавлена.\n";
                break;
            }
            case 9: {
                std::string fname = readLine("Имя файла для обработки (например, input.txt): ");
                if (fname.empty()) fname = "input.txt";
                processFile(fname, std::cout);
                break;
            }
            case 10: {
                std::string fname = readLine("Имя создаваемого файла (например, input.txt): ");
                if (fname.empty()) fname = "input.txt";
                createFileInteractive(fname, std::cin, std::cout);
                break;
            }
            case 0:
                running = false;
                std::cout << "Завершение работы программы.\n";
                break;
            default:
                std::cout << "Неверный пункт меню. Попробуйте снова.\n";
                break;
            }
        } catch (const std::exception& e) {
            std::cout << "\n[ОШИБКА] " << e.what() << "\n";
        }
    }
    return 0;
}