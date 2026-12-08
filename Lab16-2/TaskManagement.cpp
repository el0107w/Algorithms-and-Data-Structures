#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <windows.h> 

using namespace std;

// 1. АБСТРАКТНЫЙ БАЗОВЫЙ КЛАСС TASK (Задача)
class Task {
protected:
    int id;
    string title;      // Название
    string assignee;   // Исполнитель
    string deadline;   // Срок (формат: YYYY-MM-DD)

public:
    Task(int id, string t, string a, string d)
        : id(id), title(t), assignee(a), deadline(d) {
    }

    // Виртуальный деструктор (для полиморфизма!)
    virtual ~Task() = default;

    // Чисто виртуальные методы (делают класс абстрактным)
    virtual void print() const = 0;
    virtual string getType() const = 0;
    virtual string serialize() const = 0; // Для сохранения в файл

    // Геттеры
    int getId() const { return id; }
    string getAssignee() const { return assignee; }
    string getDeadline() const { return deadline; }
    string getTitle() const { return title; }
};

// 2. ПРОИЗВОДНЫЕ КЛАССЫ (Наследники)

// Баг (Ошибка)
class BugTask : public Task {
private:
    int severity; // Уровень критичности (1-5)
public:
    BugTask(int id, string t, string a, string d, int s)
        : Task(id, t, a, d), severity(s) {
    }

    void print() const override {
        cout << "[" << left << setw(8) << "БАГ" << "] ID: " << id
            << " | Срок: " << deadline << " | Исполнитель: " << assignee
            << " | Критичность: " << severity << "/5 | " << title << endl;
    }

    string getType() const override { return "Bug"; }

    string serialize() const override {
        return "Bug|" + to_string(id) + "|" + title + "|" + assignee + "|" + deadline + "|" + to_string(severity);
    }
};

// Фича (Новая функция)
class FeatureTask : public Task {
private:
    int storyPoints; // Оценка сложности (Story Points)
public:
    FeatureTask(int id, string t, string a, string d, int sp)
        : Task(id, t, a, d), storyPoints(sp) {
    }

    void print() const override {
        cout << "[" << left << setw(8) << "ФИЧА" << "] ID: " << id
            << " | Срок: " << deadline << " | Исполнитель: " << assignee
            << " | Story Points: " << storyPoints << " | " << title << endl;
    }

    string getType() const override { return "Feature"; }

    string serialize() const override {
        return "Feature|" + to_string(id) + "|" + title + "|" + assignee + "|" + deadline + "|" + to_string(storyPoints);
    }
};

// Рутина (Плановые работы)
class ChoreTask : public Task {
private:
    double hours; // Оценка в часах
public:
    ChoreTask(int id, string t, string a, string d, double h)
        : Task(id, t, a, d), hours(h) {
    }

    void print() const override {
        cout << "[" << left << setw(8) << "РУТИНА" << "] ID: " << id
            << " | Срок: " << deadline << " | Исполнитель: " << assignee
            << " | Часов: " << hours << " | " << title << endl;
    }

    string getType() const override { return "Chore"; }

    string serialize() const override {
        return "Chore|" + to_string(id) + "|" + title + "|" + assignee + "|" + deadline + "|" + to_string(hours);
    }
};

// 3. ПАТТЕРН "ФАБРИКА" (Factory Method)
class TaskFactory {
public:
    static unique_ptr<Task> createTask(const string& type, int id, string t, string a, string d, double extra) {
        if (type == "Bug") {
            return make_unique<BugTask>(id, t, a, d, static_cast<int>(extra));
        }
        else if (type == "Feature") {
            return make_unique<FeatureTask>(id, t, a, d, static_cast<int>(extra));
        }
        else if (type == "Chore") {
            return make_unique<ChoreTask>(id, t, a, d, extra);
        }
        return nullptr;
    }
};

// 4. КЛАСС МЕНЕДЖЕРА (Управление проектом)
class ProjectManager {
private:
    vector<unique_ptr<Task>> tasks;
    int nextId;

public:
    ProjectManager() : nextId(1) {}

    void addTask() {
        cout << "\nВыберите тип задачи:" << endl;
        cout << "1. Баг (Bug)\n2. Фича (Feature)\n3. Рутина (Chore)\nВаш выбор: ";
        int choice;
        cin >> choice;
        cin.ignore();

        string title, assignee, deadline;
        cout << "Название задачи: "; getline(cin, title);
        cout << "Исполнитель: "; getline(cin, assignee);
        cout << "Срок (YYYY-MM-DD): "; getline(cin, deadline);

        if (choice == 1) {
            int sev;
            cout << "Критичность (1-5): "; cin >> sev;
            tasks.push_back(make_unique<BugTask>(nextId++, title, assignee, deadline, sev));
            cout << "Баг успешно добавлен!" << endl;
        }
        else if (choice == 2) {
            int sp;
            cout << "Story Points: "; cin >> sp;
            tasks.push_back(make_unique<FeatureTask>(nextId++, title, assignee, deadline, sp));
            cout << "Фича успешно добавлена!" << endl;
        }
        else if (choice == 3) {
            double hrs;
            cout << "Оценка в часах: "; cin >> hrs;
            tasks.push_back(make_unique<ChoreTask>(nextId++, title, assignee, deadline, hrs));
            cout << "Рутина успешно добавлена!" << endl;
        }
        else {
            cout << "Неверный тип!" << endl;
        }
    }

    void showAll() const {
        if (tasks.empty()) {
            cout << "Список задач пуст." << endl;
            return;
        }
        cout << "\nСПИСОК ЗАДАЧ" << endl;
        for (const auto& task : tasks) {
            task->print(); // Полиморфный вызов
        }
        cout << "--------------------" << endl;
    }

    void saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Ошибка открытия файла для записи!" << endl;
            return;
        }
        for (const auto& task : tasks) {
            file << task->serialize() << "\n"; // Полиморфная сериализация
        }
        file.close();
        cout << "Задачи успешно сохранены в " << filename << endl;
    }

    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Файл не найден. Начинаем с пустого списка." << endl;
            return;
        }

        tasks.clear();
        string line;
        nextId = 1; // Сбрасываем ID

        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string type, sId, title, assignee, deadline, sExtra;

            getline(ss, type, '|');
            getline(ss, sId, '|');
            getline(ss, title, '|');
            getline(ss, assignee, '|');
            getline(ss, deadline, '|');
            getline(ss, sExtra, '|');

            int id = stoi(sId);
            double extra = stod(sExtra);

            tasks.push_back(TaskFactory::createTask(type, id, title, assignee, deadline, extra));
            if (id >= nextId) nextId = id + 1;
        }
        file.close();
        cout << "Загружено задач: " << tasks.size() << endl;
    }
};

// 5. ГЛАВНОЕ МЕНЮ
int main() {
    SetConsoleCP(1251);      
    SetConsoleOutputCP(1251);
    ProjectManager manager;
    string filename = "tasks_db.txt";
    int choice;

    do {
        cout << "\nСИСТЕМА УПРАВЛЕНИЯ ЗАДАЧАМИ" << endl;
        cout << "1. Добавить новую задачу" << endl;
        cout << "2. Показать все задачи" << endl;
        cout << "3. Сохранить задачи в файл" << endl;
        cout << "4. Загрузить задачи из файла" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
        case 1: manager.addTask(); break;
        case 2: manager.showAll(); break;
        case 3: manager.saveToFile(filename); break;
        case 4: manager.loadFromFile(filename); break;
        case 0: cout << "Выход из программы..." << endl; break;
        default: cout << "Неверный выбор!" << endl;
        }
    } while (choice != 0);

    return 0;
}