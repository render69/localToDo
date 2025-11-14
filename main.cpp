#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

void PrintMenu();
void ClearScreen();
void LoadTasks(std::vector<std::string>& tasks);
void SaveTasks(const std::vector<std::string>& tasks);

int main() {
    std::cout << "Local To Do List\n";

    std::vector<std::string> ToDoList;
    LoadTasks(ToDoList);

    int move = 0;

    while (true) {
        PrintMenu();

        if (!(std::cin >> move)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            ClearScreen();
            std::cout << "Введите число!\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (move) {
            case 1: {
                ClearScreen();
                std::cout << "Задачи:\n";

                if (ToDoList.empty()) {
                    std::cout << "Нет задач\n";
                } else {
                    for (size_t i = 0; i < ToDoList.size(); i++) {
                        std::cout << i + 1 << ". " << ToDoList[i] << "\n";
                    }
                }

                std::cout << "-------\n";
                break;
            }

            case 2: {
                ClearScreen();
                std::cout << "Введите задачу: ";

                std::string task;
                std::getline(std::cin, task);

                if (!task.empty()) {
                    ToDoList.push_back(task);
                    SaveTasks(ToDoList);
                }

                std::cout << "Задача добавлена\n-------\n";
                break;
            }

            case 3: {
                ClearScreen();
                std::cout << "Введите номер задачи: ";

                int num;
                std::cin >> num;

                if (!std::cin.fail() && num > 0 && num <= (int)ToDoList.size()) {
                    ToDoList.erase(ToDoList.begin() + num - 1);
                    SaveTasks(ToDoList);
                    std::cout << "Удалено\n";
                } else {
                    std::cout << "Неверный номер\n";
                }

                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                std::cout << "-------\n";
                break;
            }

            case 4:
                return 0;

            default:
                ClearScreen();
                std::cout << "Неверное действие\n";
        }
    }
}

void PrintMenu() {
    std::cout << "\nВыберите действие:\n";
    std::cout << "1. Посмотреть задачи\n";
    std::cout << "2. Добавить задачу\n";
    std::cout << "3. Удалить задачу\n";
    std::cout << "4. Выход\n";
    std::cout << "Действие: ";
}

void ClearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void LoadTasks(std::vector<std::string>& tasks) {
    std::ifstream file("task.txt");

    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty())
            tasks.push_back(line);
    }
}

void SaveTasks(const std::vector<std::string>& tasks) {
    std::ofstream file("task.txt", std::ios::trunc);

    for (const auto& t : tasks) {
        file << t << "\n";
    }
}
