#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // Для std::reverse, std::equal

using namespace std;

// ЧАСТЬ 1: АЛГОРИТМ КМП (Построение префикс-функции)
vector<int> computePrefixFunction(const string& pattern) {
    int m = pattern.length();
    vector<int> pi(m, 0);
    for (int i = 1; i < m; i++) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

// ЧАСТЬ 2: АЛГОРИТМ КМП (Поиск всех вхождений)
vector<int> kmpSearch(const string& text, const string& pattern) {
    vector<int> positions;
    int n = text.length();
    int m = pattern.length();
    if (m == 0 || m > n) return positions;

    vector<int> pi = computePrefixFunction(pattern);
    int j = 0; // Количество совпавших символов

    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == m) {
            positions.push_back(i - m + 1); // Нашли вхождение
            j = pi[j - 1]; 
        }
    }
    return positions;
}

// ЧАСТЬ 3: ЗАМЕНА ВСЕХ ВХОЖДЕНИЙ
string replaceAllKMP(const string& text, const string& pattern, const string& replacement) {
    vector<int> positions = kmpSearch(text, pattern);
    if (positions.empty()) return text;

    string result = "";
    int lastPos = 0;
    for (int pos : positions) {
        result += text.substr(lastPos, pos - lastPos); // Добавлен текст до вхождения
        result += replacement;                          // Добавлена замену
        lastPos = pos + pattern.length();               // Сдвиг указателя
    }
    result += text.substr(lastPos); // Добавлен остаток текста
    return result;
}

// ЧАСТЬ 4: STL (Проверка на палиндром)
bool isPalindromeSTL(string s) {
    s.erase(remove(s.begin(), s.end(), ' '), s.end());

    string reversedStr = s;
    reverse(reversedStr.begin(), reversedStr.end()); // Разворорот копии

    // Сравнение оригинала и развернутой строки с помощью equal
    return equal(s.begin(), s.end(), reversedStr.begin());
}

int main() {
    setlocale(LC_ALL, "");

    cout << "ДЕМОНСТРАЦИЯ" << endl;

    // 1. Ввод данных
    string text, pattern, replacement;

    cout << "Введите текст: ";
    getline(cin, text);

    cout << "Введите образец для поиска (КМП): ";
    getline(cin, pattern);

    cout << "Введите строку для замены: ";
    getline(cin, replacement);

    // 2. Поиск и вывод позиций (КМП)
    vector<int> positions = kmpSearch(text, pattern);
    cout << "\nПозиции вхождений (КМП): ";
    if (positions.empty()) cout << "не найдены";
    else {
        for (int pos : positions) cout << pos << " ";
    }
    cout << endl;

    // 3. Замена всех вхождений
    string newText = replaceAllKMP(text, pattern, replacement);
    cout << "Текст после замены: " << newText << endl;

    // 4. STL: Проверка на палиндром
    cout << "\nSTL (reverse + equal)" << endl;
    cout << "Проверяем строку: \"" << newText << "\"" << endl;
    if (isPalindromeSTL(newText)) {
        cout << "Результат: Строка является палиндромом." << endl;
    }
    else {
        cout << "Результат: Строка не является палиндромом." << endl;
    }

    return 0;
}