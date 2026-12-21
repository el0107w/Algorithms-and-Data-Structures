# Отчет по лабораторной работе № 17

**Дисциплина:** Алгоритмы и структуры данных

**Выполнила:** студентка группы ПИЖ-б-о-25-1 (1), направление подготовки: 09.03.04 «Программная инженерия» Попова Виктория Романовна

**Проверила:** ассистент кафедры программной инженерии института информационных технологий и кибербезопасности Белик Ангелина Игоревна

**Тема:** Реализация мини-проекта с использованием алгоритмов и структур данных

*Ставрополь, 2026*

---

## Содержание

1. [Цель работы](#цель-работы)
2. [Теоретическое обоснование](#теоретическое-обоснование)
3. [Ход выполнения лабораторной работы](#ход-выполнения-лабораторной-работы)
4. [Контрольные вопросы](#контрольные-вопросы)
5. [Вывод](#вывод)

---

## Цель работы

Освоение методов обработки исключений, сериализации данных и алгоритмов сортировки/поиска при разработке прикладного программного обеспечения.

Для достижения этой цели необходимо решить следующие задачи:

1. Завершить разработку проекта **«Система учёта видов спорта»**, начатого в предыдущей лабораторной работе.
2. Реализовать методы, использующие изученные алгоритмы и структуры данных (добавить сортировку коллекции и поиск по заданным критериям).
3. Освоить текстовую сериализацию (сохранение и загрузку данных объектов в файл и из файла).
4. Освоить механизм обработки исключительных ситуаций (`try-catch-throw`) для защиты программы от аварийного завершения.
5. Создать удобный пользовательский интерфейс (консольное меню) для взаимодействия с системой.
6. Защитить разработанный проект.

---

## Теоретическое обоснование

### 1. Сериализация объектов

**Сериализация** — это процесс преобразования состояния объекта в форму, пригодную для сохранения или передачи (по сети). Обратный процесс называется **десериализацией**.

Сериализация необходима для того, чтобы данные программы не терялись после её завершения, а также для обеспечения межпрограммного обмена или передачи информации по сети.

В C++ существуют различные способы сериализации:

1. **Текстовый способ (CSV, JSON, XML):** данные записываются в виде обычного текста. Обладает высокой читаемостью файла, но средней сложностью реализации.
2. **Бинарный способ:** данные записываются в том же виде, в котором они находятся в памяти (побайтово). Имеет низкую сложность реализации, но файл нечитаем человеком.
3. **С использованием сторонних библиотек (Boost.Serialization, Protobuf):** высокая сложность реализации, но даёт максимальную гибкость и надёжность.

В рамках данной работы используется **текстовая сериализация**, так как она позволяет легко отлаживать программу и визуально проверять сохранённые данные через обычный блокнот.

### 2. Обработка исключительных ситуаций (`try-catch-throw`)

**Исключение** — это событие, которое нарушает нормальный ход выполнения программы (например, ошибка ввода, деление на ноль, отсутствие файла). Механизм исключений позволяет отделить код обработки ошибок от основной логики программы.

Основные конструкции языка C++:

1. `try` — блок кода, в котором потенциально может возникнуть исключение.
2. `throw` — оператор генерации исключения (передача управления обработчику).
3. `catch` — блок перехвата и обработки исключения определённого типа.

В стандартной библиотеке C++ (заголовочный файл `<stdexcept>`) существуют готовые классы исключений:

1. `std::exception` — базовый класс для всех исключений.
2. `std::runtime_error` — ошибки времени выполнения (например, при открытии файлов).
3. `std::logic_error` — логические ошибки (например, доступ к пустой коллекции).
4. `std::out_of_range` — выход за границы диапазона.
5. `std::invalid_argument` — некорректный аргумент функции (например, ввод строки вместо числа).

**Правила работы с исключениями:**

1. Перехватывать исключения следует по константной ссылке (`catch (const std::exception& e)`), чтобы избежать «срезки» объекта и лишнего копирования.
2. Деструкторы не должны выбрасывать исключения (это может привести к аварийному завершению программы `std::terminate`).
3. Не следует использовать исключения для нормального потока управления. Они предназначены именно для исключительных ситуаций.
4. Всегда нужно обрабатывать возможные исключения, иначе неперехваченное исключение завершит программу.

### 3. Применение алгоритмов и структур данных STL

Для хранения коллекции объектов в проекте используется контейнер `std::vector` в связке с умными указателями `std::unique_ptr`. Это обеспечивает динамическое управление памятью (без утечек) и возможность хранить объекты разных классов в одном массиве благодаря полиморфизму (указатели на базовый абстрактный класс).

* **Сортировка:** для упорядочивания видов спорта по количеству игроков и популярности применяется алгоритм `std::sort` с лямбда-выражением, задающим критерий сравнения.
* **Поиск:** для фильтрации по названию применяется алгоритм `std::find_if`, который проходит по контейнеру и возвращает элементы, удовлетворяющие заданному предикату; поиск по виду выполняется обходом коллекции и сравнением `getType()`.

---

## Ход выполнения лабораторной работы

### 1. Индивидуальное задание (продвинутый уровень, вариант 11)

Разработать полноценную мини-систему с использованием наследования, полиморфизма, алгоритмов STL, сериализации и обработки исключений.

**Вариант 11:** Спорт — Футбол, Баскетбол, Теннис — сортировка: количество игроков, популярность; поиск: название, вид.

### Файл `Utils.h`

```cpp
#pragma once
#include <string>

int readInt(const std::string& prompt, int minVal, int maxVal);
std::string readLine(const std::string& prompt);
```

### Файл `Utils.cpp`

```cpp
#include "Utils.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std;

int readInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        try {
            int value;
            if (!(cin >> value)) {
                throw invalid_argument("введено не число");
            }
            if (value < minVal || value > maxVal) {
                throw out_of_range(
                    "число должно быть в диапазоне " +
                    to_string(minVal) + ".." + to_string(maxVal)
                );
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        catch (const exception& e) {
            cerr << "Ошибка ввода: " << e.what() << ". Повторите ввод.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

string readLine(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        getline(cin, s);
        if (s.empty()) {
            cerr << "Ошибка: строка не может быть пустой. Повторите ввод.\n";
            continue;
        }
        return s;
    }
}
```

### Файл `SportGame.h`

```cpp
#pragma once
#include <string>

class SportGame {
protected:
    std::string name;
    int players;
    int popularity;

public:
    SportGame(const std::string& n, int p, int pop);
    virtual ~SportGame() = default;

    virtual void print() const = 0;
    virtual std::string getType() const = 0;
    virtual std::string serialize() const = 0;

    std::string getName() const;
    int getPlayers() const;
    int getPopularity() const;
};
```

### Файл `SportGame.cpp`

```cpp
#include "SportGame.h"
#include <stdexcept>

using namespace std;

SportGame::SportGame(const string& n, int p, int pop)
    : name(n), players(p), popularity(pop) {
    if (n.empty()) {
        throw invalid_argument("Название не может быть пустым");
    }
    if (p < 1 || p > 100) {
        throw out_of_range("Количество игроков должно быть от 1 до 100");
    }
    if (pop < 0 || pop > 100) {
        throw out_of_range("Популярность должна быть от 0 до 100");
    }
}

string SportGame::getName() const { return name; }
int SportGame::getPlayers() const { return players; }
int SportGame::getPopularity() const { return popularity; }
```

### Файл `Football.h`

```cpp
#pragma once
#include "SportGame.h"

class Football : public SportGame {
public:
    Football(const std::string& n, int p, int pop);

    void print() const override;
    std::string getType() const override;
    std::string serialize() const override;
};
```

### Файл `Football.cpp`

```cpp
#include "Football.h"
#include <iostream>
#include <iomanip>

using namespace std;

Football::Football(const string& n, int p, int pop)
    : SportGame(n, p, pop) {}

void Football::print() const {
    cout << left << setw(12) << "[Футбол]"
         << " Название: " << setw(22) << name
         << " Игроков: " << setw(5) << players
         << " Популярность: " << popularity << endl;
}

string Football::getType() const {
    return "Футбол";
}

string Football::serialize() const {
    return "Football|" + name + "|" +
           to_string(players) + "|" +
           to_string(popularity);
}
```

### Файл `Basketball.h`

```cpp
#pragma once
#include "SportGame.h"

class Basketball : public SportGame {
public:
    Basketball(const std::string& n, int p, int pop);

    void print() const override;
    std::string getType() const override;
    std::string serialize() const override;
};
```

### Файл `Basketball.cpp`

```cpp
#include "Basketball.h"
#include <iostream>
#include <iomanip>

using namespace std;

Basketball::Basketball(const string& n, int p, int pop)
    : SportGame(n, p, pop) {}

void Basketball::print() const {
    cout << left << setw(12) << "[Баскетбол]"
         << " Название: " << setw(22) << name
         << " Игроков: " << setw(5) << players
         << " Популярность: " << popularity << endl;
}

string Basketball::getType() const {
    return "Баскетбол";
}

string Basketball::serialize() const {
    return "Basketball|" + name + "|" +
           to_string(players) + "|" +
           to_string(popularity);
}
```

### Файл `Tennis.h`

```cpp
#pragma once
#include "SportGame.h"

class Tennis : public SportGame {
public:
    Tennis(const std::string& n, int p, int pop);

    void print() const override;
    std::string getType() const override;
    std::string serialize() const override;
};
```

### Файл `Tennis.cpp`

```cpp
#include "Tennis.h"
#include <iostream>
#include <iomanip>

using namespace std;

Tennis::Tennis(const string& n, int p, int pop)
    : SportGame(n, p, pop) {}

void Tennis::print() const {
    cout << left << setw(12) << "[Теннис]"
         << " Название: " << setw(22) << name
         << " Игроков: " << setw(5) << players
         << " Популярность: " << popularity << endl;
}

string Tennis::getType() const {
    return "Теннис";
}

string Tennis::serialize() const {
    return "Tennis|" + name + "|" +
           to_string(players) + "|" +
           to_string(popularity);
}
```

### Файл `SportFactory.h`

```cpp
#pragma once
#include <memory>
#include <string>
#include "SportGame.h"

class SportFactory {
public:
    static std::unique_ptr<SportGame> create(
        const std::string& type,
        const std::string& name,
        int players,
        int popularity
    );
};
```

### Файл `SportFactory.cpp`

```cpp
#include "SportFactory.h"
#include "Football.h"
#include "Basketball.h"
#include "Tennis.h"
#include <stdexcept>

using namespace std;

unique_ptr<SportGame> SportFactory::create(
    const string& type,
    const string& name,
    int players,
    int popularity
) {
    if (type == "Football") {
        return make_unique<Football>(name, players, popularity);
    }
    if (type == "Basketball") {
        return make_unique<Basketball>(name, players, popularity);
    }
    if (type == "Tennis") {
        return make_unique<Tennis>(name, players, popularity);
    }
    throw runtime_error("Неизвестный вид спорта в файле: " + type);
}
```

### Файл `SportManager.h`

```cpp
#pragma once
#include <vector>
#include <memory>
#include <string>
#include "SportGame.h"

class SportManager {
private:
    std::vector<std::unique_ptr<SportGame>> games;

public:
    void addGame();
    void showAll() const;
    void sortByPlayers();
    void sortByPopularity();
    void searchByName() const;
    void searchByType() const;
    void removeByName();
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void clear();
};
```

### Файл `SportManager.cpp`

```cpp
#include "SportManager.h"
#include "SportFactory.h"
#include "Football.h"
#include "Basketball.h"
#include "Tennis.h"
#include "Utils.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

using namespace std;

void SportManager::addGame() {
    cout << "\n1 - Футбол\n2 - Баскетбол\n3 - Теннис\n";
    int type = readInt("Выберите вид спорта: ", 1, 3);

    string name = readLine("Название: ");
    int players = readInt("Количество игроков (1-100): ", 1, 100);
    int popularity = readInt("Популярность (0-100): ", 0, 100);

    if (type == 1) {
        games.push_back(make_unique<Football>(name, players, popularity));
    }
    else if (type == 2) {
        games.push_back(make_unique<Basketball>(name, players, popularity));
    }
    else {
        games.push_back(make_unique<Tennis>(name, players, popularity));
    }

    cout << "Вид спорта успешно добавлен.\n";
}

void SportManager::showAll() const {
    if (games.empty()) {
        throw logic_error("Коллекция пуста, выводить нечего.");
    }

    cout << "\n--- СПИСОК ВИДОВ СПОРТА ---\n";
    for (const auto& game : games) {
        game->print();
    }
    cout << "----------------------------\n";
}

void SportManager::sortByPlayers() {
    if (games.empty()) {
        throw logic_error("Нечего сортировать: коллекция пуста.");
    }

    sort(games.begin(), games.end(),
         [](const unique_ptr<SportGame>& a,
            const unique_ptr<SportGame>& b) {
             return a->getPlayers() < b->getPlayers();
         });

    cout << "Отсортировано по количеству игроков.\n";
    showAll();
}

void SportManager::sortByPopularity() {
    if (games.empty()) {
        throw logic_error("Нечего сортировать: коллекция пуста.");
    }

    sort(games.begin(), games.end(),
         [](const unique_ptr<SportGame>& a,
            const unique_ptr<SportGame>& b) {
             return a->getPopularity() < b->getPopularity();
         });

    cout << "Отсортировано по популярности.\n";
    showAll();
}

void SportManager::searchByName() const {
    if (games.empty()) {
        throw logic_error("Коллекция пуста, поиск невозможен.");
    }

    string name = readLine("Введите название для поиска: ");

    auto it = find_if(games.begin(), games.end(),
                      [&name](const unique_ptr<SportGame>& game) {
                          return game->getName() == name;
                      });

    if (it == games.end()) {
        cout << "Вид спорта с названием \"" << name << "\" не найден.\n";
    }
    else {
        cout << "Найдено:\n";
        (*it)->print();
    }
}

void SportManager::searchByType() const {
    if (games.empty()) {
        throw logic_error("Коллекция пуста, поиск невозможен.");
    }

    string type = readLine("Введите вид (Футбол/Баскетбол/Теннис): ");

    bool found = false;
    for (const auto& game : games) {
        if (game->getType() == type) {
            game->print();
            found = true;
        }
    }

    if (!found) {
        cout << "Виды спорта \"" << type << "\" не найдены.\n";
    }
}

void SportManager::removeByName() {
    if (games.empty()) {
        throw logic_error("Коллекция пуста, удалять нечего.");
    }

    string name = readLine("Введите название для удаления: ");

    auto it = find_if(games.begin(), games.end(),
                      [&name](const unique_ptr<SportGame>& game) {
                          return game->getName() == name;
                      });

    if (it == games.end()) {
        throw out_of_range("Вид спорта с названием \"" + name + "\" не найден.");
    }

    games.erase(it);
    cout << "Вид спорта \"" << name << "\" удалён.\n";
}

void SportManager::saveToFile(const string& filename) const {
    ofstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для записи: " + filename);
    }

    for (const auto& game : games) {
        file << game->serialize() << '\n';
    }

    if (!file.good()) {
        throw runtime_error("Ошибка записи в файл: " + filename);
    }

    cout << "Данные сохранены в файл " << filename << "\n";
}

void SportManager::loadFromFile(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для чтения: " + filename);
    }

    vector<unique_ptr<SportGame>> temp;
    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        ++lineNumber;

        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string type, name, sPlayers, sPopularity;

        if (!getline(ss, type, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, sPlayers, '|') ||
            !getline(ss, sPopularity, '|')) {
            throw runtime_error("Некорректный формат строки " + to_string(lineNumber));
        }

        int players;
        int popularity;

        try {
            players = stoi(sPlayers);
            popularity = stoi(sPopularity);
        }
        catch (...) {
            throw runtime_error("Некорректные числовые данные в строке " + to_string(lineNumber));
        }

        try {
            temp.push_back(SportFactory::create(type, name, players, popularity));
        }
        catch (const exception& e) {
            throw runtime_error("Ошибка в строке " + to_string(lineNumber) + ": " + e.what());
        }
    }

    games.swap(temp);
    cout << "Загружено видов спорта: " << games.size() << "\n";
}

void SportManager::clear() {
    games.clear();
    cout << "Коллекция очищена.\n";
}
```

### Файл `main.cpp`

```cpp
#include <iostream>
#include <clocale>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

#include "SportManager.h"
#include "Utils.h"

using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    setlocale(LC_ALL, "ru");

    SportManager manager;
    const string filename = "sport_games.txt";
    int choice;

    do {
        cout << "\n========================================\n";
        cout << " СИСТЕМА УЧЁТА ВИДОВ СПОРТА (вар. 11)\n";
        cout << "========================================\n";
        cout << "1. Добавить вид спорта\n";
        cout << "2. Показать все\n";
        cout << "3. Сортировать по количеству игроков\n";
        cout << "4. Сортировать по популярности\n";
        cout << "5. Найти по названию\n";
        cout << "6. Найти по виду\n";
        cout << "7. Удалить по названию\n";
        cout << "8. Сохранить в файл\n";
        cout << "9. Загрузить из файла\n";
        cout << "10. Очистить коллекцию\n";
        cout << "0. Выход\n";
        cout << "----------------------------------------\n";

        choice = readInt("Выберите действие: ", 0, 10);

        try {
            switch (choice) {
                case 1: manager.addGame(); break;
                case 2: manager.showAll(); break;
                case 3: manager.sortByPlayers(); break;
                case 4: manager.sortByPopularity(); break;
                case 5: manager.searchByName(); break;
                case 6: manager.searchByType(); break;
                case 7: manager.removeByName(); break;
                case 8: manager.saveToFile(filename); break;
                case 9: manager.loadFromFile(filename); break;
                case 10: manager.clear(); break;
                case 0: cout << "Выход из программы.\n"; break;
            }
        }
        catch (const invalid_argument& e) {
            cerr << "\n[ОШИБКА ВВОДА] " << e.what() << "\n";
        }
        catch (const out_of_range& e) {
            cerr << "\n[ОШИБКА ДИАПАЗОНА] " << e.what() << "\n";
        }
        catch (const logic_error& e) {
            cerr << "\n[ЛОГИЧЕСКАЯ ОШИБКА] " << e.what() << "\n";
        }
        catch (const runtime_error& e) {
            cerr << "\n[ОШИБКА ФАЙЛА/ДАННЫХ] " << e.what() << "\n";
        }
        catch (const exception& e) {
            cerr << "\n[НЕИЗВЕСТНАЯ ОШИБКА] " << e.what() << "\n";
        }

    } while (choice != 0);

    return 0;
}
```

<p align="center"> 
<img src="./pic1acd17.png" width="600"> 
<br> <em>Рисунок 1 – Проверка механизма обработки исключений: перехват ошибки пустой коллекции (std::logic_error), отсутствия файла (std::runtime_error), нечислового ввода (std::invalid_argument) и выхода за диапазон (std::out_of_range)</em> 
</p>

<p align="center"> 
<img src="./pic2acd17.png" width="600"> 
<br> <em>Рисунок 2 – Демонстрация добавления нового вида спорта (Футбол) через консольное меню с вводом параметров объекта</em> 
</p>

<p align="center"> 
<img src="./pic3acd17.png" width="600"> 
<br> <em>Рисунок 3 – Просмотр коллекции и демонстрация работы алгоритма std::sort: сортировка по количеству игроков и по популярности</em> 
</p>

<p align="center"> 
<img src="./pic4acd17.png" width="600"> 
<br> <em>Рисунок 4 – Демонстрация поиска по виду спорта и полиморфного вывода информации об объекте через виртуальный метод print()</em> 
</p>

<p align="center"> 
<img src="./pic5acd17.png" width="600"> 
<br> <em>Рисунок 5 – Демонстрация текстовой сериализации: сохранение коллекции в файл sport_games.txt и последующая загрузка данных из файла</em> 
</p>

<p align="center"> 
<img src="./pic6acd17.png" width="600"> 
<br> <em>Рисунок 6 – Обработка попытки удаления несуществующего вида спорта (std::out_of_range), очистка коллекции и корректный выход из программы</em> 
</p>

<p align="center"> 
<img src="./pic7acd17.png" width="600"> 
<br> <em>Рисунок 7 – UML-диаграмма классов системы учёта видов спорта: отображение иерархии наследования (от абстрактного класса SportGame к Football, Basketball и Tennis), а также связей композиции и зависимости с классами SportManager и SportFactory</em> 
</p>

### 2. Ответы на контрольные вопросы

---

## Контрольные вопросы

### 1. Что такое сериализация? Для чего она нужна?

Сериализация — это процесс преобразования состояния объекта (его полей и данных) в форму, пригодную для сохранения (например, в файл) или передачи по сети. Обратный процесс называется десериализацией.

Она нужна для того, чтобы данные программы не терялись после её завершения (сохранение состояния между запусками), а также для обмена информацией между разными программами или передачи по сети.

### 2. Какие способы сериализации в C++ вы знаете?

1. Текстовый (CSV, JSON, XML) — данные записываются в виде обычного текста.
2. Бинарный — данные записываются в том же виде, в котором они находятся в оперативной памяти (побайтово).
3. С использованием сторонних библиотек (Boost.Serialization, Protobuf, nlohmann/json).

### 3. В чём преимущества и недостатки текстовой сериализации?

**Преимущества:** высокая читаемость (файл можно открыть в блокноте и проверить данные), кроссплатформенность, лёгкость отладки.

**Недостатки:** больший размер файла по сравнению с бинарным, более медленная скорость парсинга (чтения) и записи.

### 4. В чём преимущества и недостатки бинарной сериализации?

**Преимущества:** компактный размер файла и очень высокая скорость записи/чтения (так как данные копируются напрямую из памяти).

**Недостатки:** файл невозможно прочитать человеку, он зависит от архитектуры компьютера (порядок байтов, размер типов), при изменении структуры класса старые файлы могут стать несовместимыми.

### 5. Что такое исключение? Для чего нужен механизм исключений?

Исключение — это событие, которое нарушает нормальный ход выполнения программы (ошибка ввода, деление на ноль, отсутствие файла).

Механизм исключений позволяет отделить код обработки ошибок от основной логики программы, предотвращая аварийное завершение и позволяя программе корректно отреагировать на проблему (например, попросить ввести данные заново).

### 6. Какие конструкции используются для работы с исключениями (try, catch, throw)?

* `try` — блок кода, в котором потенциально может возникнуть исключение.
* `throw` — оператор генерации исключения (создаёт объект-ошибку и передаёт управление обработчику).
* `catch` — блок перехвата и обработки исключения определённого типа.

### 7. В чём разница между catch (const std::exception& e) и catch (...)?

`catch (const std::exception& e)` — перехватывает только стандартные исключения C++, унаследованные от `std::exception`. Позволяет получить текст ошибки через `e.what()`.

`catch (...)` — перехватывает любые исключения (даже те, которые не являются классами, например, `throw 404;`). Но при этом нельзя получить информацию о том, что именно произошло.

### 8. Какие стандартные классы исключений вы знаете?

1. `std::exception` — базовый класс для всех исключений.
2. `std::runtime_error` — ошибки времени выполнения (например, при работе с файлами).
3. `std::logic_error` — логические ошибки (например, доступ к пустой коллекции).
4. `std::out_of_range` — выход за границы диапазона.
5. `std::invalid_argument` — некорректный аргумент функции (например, ввод строки вместо числа).
6. `std::bad_alloc` — ошибка выделения памяти.

### 9. Как создать собственный класс исключения?

Нужно унаследовать свой класс от стандартного (например, `std::runtime_error`) и передать сообщение об ошибке в конструктор базового класса.

### 10. Почему деструкторы не должны выбрасывать исключения?

Если исключение выбрасывается во время раскрутки стека (когда уже обрабатывается другое исключение), программа немедленно вызывает `std::terminate()` и аварийно завершается. Деструкторы должны быть безопасными (`noexcept`).

### 11. Как обрабатывать ошибки ввода данных пользователем с помощью исключений?

Сначала проверяем поток ввода на ошибку (`std::cin.fail()`). Если ошибка есть, очищаем поток (`std::cin.clear()`), удаляем мусор из буфера (`std::cin.ignore()`) и выбрасываем `std::invalid_argument`. Этот вызов оборачиваем в цикл с `try-catch`, чтобы при ошибке попросить ввести данные заново.

### 12. Как обрабатывать ошибки при работе с файлами с помощью исключений?

После попытки открыть файл проверяем `if (!file.is_open())`. Если файл не открылся (нет прав доступа или файла не существует), генерируем исключение `std::runtime_error` с текстом ошибки.

### 13. Что такое RAII? Как он связан с исключениями?

RAII (Resource Acquisition Is Initialization) — это паттерн C++, при котором ресурс (память, файл) захватывается в конструкторе объекта, а освобождается в его деструкторе.

Связь с исключениями: если произойдёт исключение, стек начнёт раскручиваться, и деструкторы локальных объектов будут вызваны автоматически. RAII гарантирует, что ресурсы не утекут даже при ошибках (например, `std::unique_ptr` или `std::ifstream`).

### 14. Как обрабатывать ошибки выделения памяти (std::bad_alloc)?

Оператор `new` при нехватке памяти выбрасывает `std::bad_alloc`. Чтобы программа не упала, блок с выделением памяти оборачивают в `try`, а в `catch (const std::bad_alloc& e)` выводят сообщение о нехватке памяти и корректно завершают работу или освобождают другие ресурсы.

### 15. В каких ситуациях в вашем проекте используются исключения?

В проекте «Система учёта видов спорта» исключения используются в следующих ситуациях:

1. Ошибка открытия файла при загрузке/сохранении: выбрасывается `std::runtime_error`.
2. Некорректный формат или числа в файле: выбрасывается `std::runtime_error`.
3. Неизвестный вид спорта в файле: выбрасывается `std::runtime_error`.
4. Ввод буквы вместо числа (например, при выборе пункта меню или количества игроков): выбрасывается `std::invalid_argument`.
5. Ввод числа вне диапазона (например, популярность 150 вместо 0–100): выбрасывается `std::out_of_range`.
6. Пустая строка при вводе названия: проверяется в `readLine()` с повторным запросом.
7. Попытка вывести, отсортировать или удалить из пустой коллекции: выбрасывается `std::logic_error`.
8. Попытка удалить несуществующий вид спорта: выбрасывается `std::out_of_range`.

---

## Вывод

В ходе выполнения лабораторной работы был завершён проект **«Система учёта видов спорта»** (Вариант 11, продвинутый уровень). Архитектура проекта построена на иерархии классов с абстрактным базовым классом `SportGame` и тремя производными типами (`Football` — футбол, `Basketball` — баскетбол, `Tennis` — теннис), что обеспечило полиморфное поведение при работе с коллекцией `std::vector<std::unique_ptr<SportGame>>`.

В рамках работы были реализованы алгоритмы сортировки видов спорта по количеству игроков и по популярности с использованием `std::sort`, а также поиска по названию (с помощью `std::find_if`) и по виду спорта. Освоена текстовая сериализация: данные сохраняются в текстовый файл `sport_games.txt` в формате с разделителями `|` и корректно загружаются обратно с помощью паттерна «Фабрика» (`SportFactory`) с проверкой формата строк.

В проект внедрены механизмы `try-catch-throw` для обработки всех обязательных сценариев: ошибки при открытии/записи файла и повреждённый формат данных (`std::runtime_error`), некорректный ввод (не число, пустая строка или значение вне диапазона — `std::invalid_argument` и `std::out_of_range`), попытка удалить несуществующий вид спорта (`std::out_of_range`) и обращение к пустой коллекции (`std::logic_error`). Создан удобный пользовательский интерфейс (консольное меню) с безопасной обработкой ввода и повторным запросом при ошибках.