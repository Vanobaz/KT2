#include <iostream>
#include <string>
#include <locale>
#include <windows.h>

using namespace std;

//1 задание
void road() {
    int n = 0;
    cout << "кол-во улиц = ";
    while (!(cin >> n) || n <= 0) {
        cout << "Введите положительное число: ";
        cin.clear();
        cin.ignore(256, '\n');
    }

    double* speeds = new double[n];
    cout << "скорости через enter: " << endl;
    for (int i = 0; i < n; i++) {
        while (!(cin >> speeds[i])) {
            cout << "Введите число: ";
            cin.clear();
            cin.ignore(256, '\n');
        }
    }

    double minSpeed = speeds[0];
    double maxSpeed = speeds[0];

    for (int i = 1; i < n; i++) {
        if (speeds[i] < minSpeed) {
            minSpeed = speeds[i];
        }
        if (speeds[i] > maxSpeed) {
            maxSpeed = speeds[i];
        }
    }

    cout << "Номера улиц с высокой нагрузкой: ";
    for (int i = 0; i < n; i++) {
        if (speeds[i] == minSpeed) {
            cout << (i + 1) << " ";
        }
    }
    cout << endl;

    cout << "Номера улиц для объезда: ";
    for (int i = 0; i < n; i++) {
        if (speeds[i] == maxSpeed) {
            cout << (i + 1) << " ";
        }
    }
    cout << endl;
    delete[] speeds;
}


//2 задание
bool isSeparator(char c) {
    return c == ' ' || c == ',' || c == '.' || c == '!' || c == '?' || c == ':' || c == ';';
}

void fixCommas(string& text) {
    string targets[] = { " но ", " а " }; //поиск по вхождениям отдельных союзов, чтобы не затрагивать слова

    for (const string& target : targets) {
        size_t pos = 0; //пробел перед словом 
        while ((pos = text.find(target, pos)) != string::npos) {
            if (pos > 0) {
                char prevChar = text[pos - 1];
                if (prevChar != ',') {
                    text.insert(pos, ",");
                    pos += 1;
                }
            }
            pos += target.length();
        }
    }
    size_t pos = 0;
    while ((pos = text.find(",,", pos)) != string::npos) {
        text.erase(pos, 1);
    }
}

void taskString() {
    cin.ignore(256, '\n'); // Очистка буфера после ввода чисел

    string text;
    cout << "Введите строку: ";
    getline(cin, text);

    cout << "\nИсходная строка:" << endl;
    cout << text << endl;

    fixCommas(text);

    cout << "\nОбработанная строка:" << endl;
    cout << text << endl;
}

int main() {
    setlocale(LC_ALL, "");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice = 0;
    do {
        cout << "Задача(1, 2, 0-выход): ";

        if (cin >> choice) {
            switch (choice) {
            case 1:
                road();
                break;
            case 2:
                taskString();
                break;
            case 0:
                cout << "Выход" << endl;
                break;
            default:
                break;
            }
        }
        else {
            cin.clear();
            cout << "Ошибка" << endl;
        }
    } while (choice != 0);

    return 0;
}