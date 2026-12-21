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