#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstring>
#include <Windows.h>

using namespace std;


struct Zodiac {
    char surname_name[100];
    char sign[50];
    int birthday[3];
};

void CreateBIN(const char* fname) {
    ofstream fout(fname, ios::binary ); 
    if (!fout) {
        cout << "Помилка відкриття файлу для запису!" << endl;
        return;
    }

    char ch;
    Zodiac z;
    do {
        cout << "Введіть прізвище та ім'я: ";
        cin >> ws; 
        cin.getline(z.surname_name, 100);

        cout << "Введіть знак Зодіаку: ";
        cin.getline(z.sign, 50);

        cout << "Введіть дату народження (день місяць рік через пробіл): ";
        cin >> z.birthday[0] >> z.birthday[1] >> z.birthday[2];

        fout.write((char*)&z, sizeof(Zodiac)); 

        cout << "Бажаєте додати ще одну людину? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
}


void PrintBIN(const char* fname) {
    ifstream fin(fname, ios::binary);
    if (!fin) {
        cout << "Файл порожній або не існує!" << endl;
        return;
    }

    fin.seekg(0, ios::end);
    int fileSize = fin.tellg();
    fin.seekg(0, ios::beg);

    if (fileSize == 0) {
        cout << "Файл порожній!" << endl;
        return;
    }

    cout << "=================================================================" << endl;
    cout << "| №  | Прізвище, ім'я       | Знак Зодіаку   | Дата народження  |" << endl;
    cout << "-----------------------------------------------------------------" << endl;

    Zodiac z;
    int i = 0;
    while (fin.read((char*)&z, sizeof(Zodiac))) { 
        cout << "| " << setw(2) << right << i + 1 << " | ";
        cout << setw(20) << left << z.surname_name << " | ";
        cout << setw(14) << left << z.sign << " | ";
        cout << setw(2) << setfill('0') << right << z.birthday[0] << "."
            << setw(2) << setfill('0') << right << z.birthday[1] << "."
            << setw(4) << setfill(' ') << left << z.birthday[2] << "       |" << endl;
        i++;
    }
    cout << "=================================================================" << endl;
}


void fWrite(fstream& f, const int i, const Zodiac& x) {
    f.seekp(i * (long)sizeof(Zodiac), ios::beg);
    f.write((char*)&x, sizeof(Zodiac));
}


Zodiac fRead(fstream& f, const int i) {
    Zodiac x;
    f.seekg(i * (long)sizeof(Zodiac), ios::beg);
    f.read((char*)&x, sizeof(Zodiac));
    return x;
}


void fChange(fstream& f, const int i, const int j) {
    Zodiac x = fRead(f, i);
    Zodiac y = fRead(f, j);
    fWrite(f, i, y);
    fWrite(f, j, x);
}


void SortBIN(const char* fname) {
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f) {
        cout << "Помилка відкриття файлу для сортування!" << endl;
        return;
    }

    f.seekg(0, ios::end);
    int N = f.tellg() / sizeof(Zodiac); 
    f.seekg(0, ios::beg);

  
    for (int i0 = 0; i0 < N - 1; i0++) {
        for (int i1 = 0; i1 < N - i0 - 1; i1++) {
            Zodiac z1 = fRead(f, i1);
            Zodiac z2 = fRead(f, i1 + 1);

            if (strcmp(z1.surname_name, z2.surname_name) > 0) {
                fChange(f, i1, i1 + 1); 
            }
            f.seekp(0, ios::end);
        }
    }
}


void PrintBySign(const char* fname) {
    char searchSign[50];
    cout << "Введіть знак Зодіаку для пошуку: ";
    cin >> ws;
    cin.getline(searchSign, 50);

    ifstream fin(fname, ios::binary);
    if (!fin) {
        cout << "Помилка: файл ще не створено або він порожній!" << endl;
        return;
    }

    Zodiac z;
    bool found = false;

    while (fin.read((char*)&z, sizeof(Zodiac))) {
        if (strcmp(z.sign, searchSign) == 0) {
            if (!found) {
                cout << "=================================================================" << endl;
                cout << "Знайдено людей під знаком '" << searchSign << "':" << endl;
                found = true;
            }
            cout << "- " << z.surname_name << " (Дата нар: "
                << setfill('0') << setw(2) << z.birthday[0] << "."
                << setw(2) << z.birthday[1] << "."
                << setfill(' ') << z.birthday[2] << ")" << endl;
        }
    }

    if (!found) {
        cout << "Людей під знаком Зодіаку '" << searchSign << "' не знайдено." << endl;
    }
    else {
        cout << "=================================================================" << endl;
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char filename[100];
    cout << "Введіть ім'я файлу для роботи (наприклад, d): ";
    cin >> filename;

    int menuItem;

    do {
        cout << endl << "============= МЕНЮ =============" << endl;
        cout << "1 - Додати дані у файл" << endl;
        cout << "2 - Виведення даних з файлу на екран" << endl;
        cout << "3 - Впорядкування за прізвищем " << endl;
        cout << "4 - Пошук за знаком Зодіаку" << endl;
        cout << "0 - Вихід" << endl;
        cout << "Введіть номер пункту: ";
        cin >> menuItem;

        switch (menuItem) {
        case 1:
            CreateBIN(filename);
            break;

        case 2:
            PrintBIN(filename);
            break;

        case 3:
            SortBIN(filename);
            cout << "Дані у файлі успішно відсортовано!" << endl;
            break;

        case 4:
            PrintBySign(filename);
            break;

        case 0:
            cout << "Завершення роботи..." << endl;
            break;

        default:
            cout << "Помилкове значення! Спробуйте ще раз." << endl;
        }
    } while (menuItem != 0);

    return 0;
}