#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <windows.h>
using namespace std;

enum Specialty {
    ComputerScience,
    Informatics,
    MathEconomy,
    PhysicsInformatics,
    Trudove
};

string specialtyToString(Specialty s) {
    switch (s) {
    case ComputerScience: return "Комп'ютерні науки";
    case Informatics: return "Інформатика";
    case MathEconomy: return "Матем. екон.";
    case PhysicsInformatics: return "Фіз.-інформ.";
    case Trudove: return "Трудове";
    default: return "Unknown";
    }
}

struct Student {
    string surname;
    int course;
    Specialty spec;
    int physics;
    int math;
    int informatics;
};

//прототипи
void inputStudents(vector<Student>& a, int n);
void printTable(const vector<Student>& a);
void physicalSort(vector<Student>& a);
void buildIndexArray(const vector<Student>& a, vector<int>& index);
void indexSort(const vector<Student>& a, vector<int>& index);
int binarySearch(const vector<Student>& a, const string& keySurname, int keyCourse, Specialty keySpec);

// функція введеня студентів
void inputStudents(vector<Student>& a, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\nСтудент #" << i + 1 << endl;
        cout << "Прізвище: ";
        cin >> a[i].surname;

        do {
            cout << "Курс (1-6): ";
            cin >> a[i].course;
        } while (a[i].course < 1 || a[i].course > 6);

        int s;
        do {
            cout << "Спеціальність (0-4): ";
            cout << "\n0 – Комп. науки\n1 – Інформатика\n2 – Матем. екон.\n3 – Фіз.-інформ.\n4 – Трудове\n";
            cin >> s;
        } while (s < 0 || s > 4);
        a[i].spec = (Specialty)s;

        do {
            cout << "Оцінка з фізики (1-5): ";
            cin >> a[i].physics;
        } while (a[i].physics < 1 || a[i].physics > 5);

        do {
            cout << "Оцінка з математики (1-5): ";
            cin >> a[i].math;
        } while (a[i].math < 1 || a[i].math > 5);

        do {
            cout << "Оцінка з інформатики (1-5): ";
            cin >> a[i].informatics;
        } while (a[i].informatics < 1 || a[i].informatics > 5);
    }
}

// друк таблиці
void printTable(const vector<Student>& a) {
    cout << "\n==============================================================\n";
    cout << setw(5) << "№"
        << setw(15) << "Прізвище"
        << setw(8) << "Курс"
        << setw(18) << "Спеціальність"
        << setw(8) << "Фіз"
        << setw(8) << "Мат"
        << setw(8) << "Інф" << endl;
    cout << "--------------------------------------------------------------\n";

    for (int i = 0; i < a.size(); i++) {
        cout << setw(5) << i + 1
            << setw(15) << a[i].surname
            << setw(8) << a[i].course
            << setw(18) << specialtyToString(a[i].spec)
            << setw(8) << a[i].physics
            << setw(8) << a[i].math
            << setw(8) << a[i].informatics
            << endl;
    }
}

// фізичне сортування
void physicalSort(vector<Student>& a) {
    sort(a.begin(), a.end(), [](const Student& x, const Student& y) {
        if (x.course != y.course) return x.course < y.course;
        if (x.surname != y.surname) return x.surname < y.surname;
        return x.spec < y.spec;
        });
}

// побудувати індексний масив
void buildIndexArray(const vector<Student>& a, vector<int>& index) {
    for (int i = 0; i < a.size(); i++)
        index[i] = i;
}

void indexSort(const vector<Student>& a, vector<int>& index) {
    sort(index.begin(), index.end(), [&](int i, int j) {
        if (a[i].course != a[j].course) return a[i].course < a[j].course;
        if (a[i].surname != a[j].surname) return a[i].surname < a[j].surname;
        return a[i].spec < a[j].spec;
        });
}

// бінарний пошук
int binarySearch(const vector<Student>& a, const string& keySurname, int keyCourse, Specialty keySpec) {
    int left = 0, right = a.size() - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (a[mid].course == keyCourse &&
            a[mid].surname == keySurname &&
            a[mid].spec == keySpec)
            return mid;

        // Логіка порівняння для сортування
        if (a[mid].course < keyCourse ||
            (a[mid].course == keyCourse && a[mid].surname < keySurname) ||
            (a[mid].course == keyCourse && a[mid].surname == keySurname && a[mid].spec < keySpec))
        {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return -1; // не знайдено
}

// меню
int main() {
    SetConsoleCP(1251); 
    SetConsoleOutputCP(1251); 
    int n;
    cout << "Кількість студентів: ";
    cin >> n;

    vector<Student> a(n);
    vector<int> index(n);

    inputStudents(a, n);

    int choice;
    do {
        cout << "\n===== МЕНЮ =====\n";
        cout << "1. Вивести таблицю\n";
        cout << "2. Фізичне впорядкування\n";
        cout << "3. Індексне впорядкування\n";
        cout << "4. Бінарний пошук студента\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1:
            printTable(a);
            break;

        case 2:
            physicalSort(a);
            cout << "Фізично відсортовано.\n";
            break;

        case 3:
            buildIndexArray(a, index);
            indexSort(a, index);
            cout << "Індекс відсортовано. Результат:\n";
            for (int i : index)
                cout << i << " ";
            cout << endl;
            break;

        case 4: {
            string s;
            int c, sp;

            cout << "Прізвище: ";
            cin >> s;
            cout << "Курс: ";
            cin >> c;
            cout << "Спеціальність (0-4): ";
            cin >> sp;

            physicalSort(a); // для коректного бінарного пошуку

            int pos = binarySearch(a, s, c, (Specialty)sp);
            if (pos != -1)
                cout << "Студента знайдено у рядку № " << pos + 1 << endl;
            else
                cout << "Студента не знайдено.\n";
            break;
        }

        case 0:
            break;

        default:
            cout << "Невірний вибір.\n";
        }

    } while (choice != 0);

    return 0;
}