#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct Student {
    char surname[30];
    char name[30];
    char lastname[30];
    int age;
    int facultyCode;
    int course;
    char group[10];
    double avgGrade;
};

void addStudent();
void showAll();
void deleteStudent();
void editStudent();
void findStudentsByAge();
void createFile();

const char* fileName = "students.bin";

int main() {
    setlocale(LC_ALL, "Russian");
    int choice;

    while (true) {
        cout << "    МЕНЮ  " << endl;
        cout << "1. Создать файл" << endl;
        cout << "2. Просмотр всех студентов" << endl;
        cout << "3. Добавить запись" << endl;
        cout << "4. Удалить запись (по номеру)" << endl;
        cout << "5. Редактировать запись (по номеру)" << endl;
        cout << "6. Найти студентов старше заданного возраста" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";
        cin >> choice;

        if (choice == 0) break;

        switch (choice) {
        case 1: createFile(); break;
        case 2: showAll(); break;
        case 3: addStudent(); break;
        case 4: deleteStudent(); break;
        case 5: editStudent(); break;
        case 6: findStudentsByAge(); break;
        default: cout << "Неверный ввод!" << endl;
        }
    }
    return 0;
}

void createFile() {
    ofstream outFile(fileName, ios::binary);
    if (outFile) {
        cout << "Файл создан!" << endl;
        outFile.close();
    }
    else {
        cout << "Ошибка при создании файла!" << endl;
    }
}

void addStudent() {
    ofstream outFile(fileName, ios::binary | ios::app);
    Student s;

    cout << "Фамилия: "; cin >> s.surname;
    cout << "Имя: "; cin >> s.name;
    cout << "Отчество: "; cin >> s.lastname;
    cout << "Возраст: "; cin >> s.age;
    cout << "Код факультета: "; cin >> s.facultyCode;
    cout << "Курс: "; cin >> s.course;
    cout << "Группа: "; cin >> s.group;
    cout << "Средний балл: "; cin >> s.avgGrade;

    outFile.write((char*)&s, sizeof(Student));
    outFile.close();
    cout << "Запись добавлена!" << endl;
}

void printLine(int width) {
    char prev = cout.fill('-');
    cout.width(width);
    cout << "-" << endl;
    cout.fill(prev);
}

void showAll() {
    ifstream inFile(fileName, ios::binary);
    if (!inFile) {
        cout << "Файл пуст или не создан." << endl;
        return;
    }

    Student s;
    int count = 1;

    cout << endl;
    printLine(95);

    cout.width(3); cout << "N"; cout << " | ";
    cout.width(15); cout << "Фамилия"; cout << " | ";
    cout.width(10); cout << "Имя"; cout << " | ";
    cout.width(15); cout << "Отчество"; cout << " | ";
    cout.width(7); cout << "Возраст"; cout << " | ";
    cout.width(5); cout << "Код"; cout << " | ";
    cout.width(5); cout << "Курс"; cout << " | ";
    cout.width(8); cout << "Группа"; cout << " | ";
    cout.width(8); cout << "Ср.балл"; cout << endl;

    printLine(95);

    while (inFile.read((char*)&s, sizeof(Student))) {
        cout.width(3); cout << count++; cout << " | ";
        cout.width(15); cout << s.surname; cout << " | ";
        cout.width(10); cout << s.name; cout << " | ";
        cout.width(15); cout << s.lastname; cout << " | ";
        cout.width(7); cout << s.age; cout << " | ";
        cout.width(5); cout << s.facultyCode; cout << " | ";
        cout.width(5); cout << s.course; cout << " | ";
        cout.width(8); cout << s.group; cout << " | ";
        cout.width(8); cout << s.avgGrade; cout << endl;
    }

    printLine(95);
    inFile.close();
}

void deleteStudent() {
    int num;
    cout << "Введите номер записи для удаления: ";
    cin >> num;

    ifstream inFile(fileName, ios::binary);
    ofstream tempFile("temp.bin", ios::binary);

    if (!inFile) return;

    Student s;
    int current = 1;
    bool found = false;

    while (inFile.read((char*)&s, sizeof(Student))) {
        if (current != num) {
            tempFile.write((char*)&s, sizeof(Student));
        }
        else {
            found = true;
        }
        current++;
    }

    inFile.close();
    tempFile.close();

    remove(fileName);
    rename("temp.bin", fileName);

    if (found) cout << "Удалено!" << endl;
    else cout << "Запись не найдена." << endl;
}

void editStudent() {
    int num;
    cout << "Введите номер записи для корректировки: ";
    cin >> num;

    fstream file(fileName, ios::binary | ios::in | ios::out);
    if (!file) return;

    Student s;
    file.seekg((num - 1) * sizeof(Student));

    if (file.read((char*)&s, sizeof(Student))) {
        cout << "Новая фамилия (была " << s.surname << "): "; cin >> s.surname;
        cout << "Новое имя (было " << s.name << "): "; cin >> s.name;
        cout << "Новое отчество (было " << s.lastname << "): "; cin >> s.lastname;
        cout << "Новый возраст (был " << s.age << "): "; cin >> s.age;
        cout << "Новый код факультета (был " << s.facultyCode << "): "; cin >> s.facultyCode;
        cout << "Новый курс (был " << s.course << "): "; cin >> s.course;
        cout << "Новая группа (была " << s.group << "): "; cin >> s.group;
        cout << "Новый средний балл (был " << s.avgGrade << "): "; cin >> s.avgGrade;

        file.seekp((num - 1) * sizeof(Student));
        file.write((char*)&s, sizeof(Student));
        cout << "Данные обновлены!" << endl;
    }
    else {
        cout << "Ошибка доступа к записи." << endl;
    }
    file.close();
}

void findStudentsByAge() {
    int minAge;
    cout << "Введите минимальный возраст для поиска: ";
    cin >> minAge;

    ifstream binFile(fileName, ios::binary);
    ofstream resFile("students_by_age.txt");

    if (!binFile) {
        cout << "Файл пуст или не создан." << endl;
        return;
    }

    Student s;
    int count = 0;

    while (binFile.read((char*)&s, sizeof(Student))) {
        if (s.age > minAge) {
            resFile << s.surname << " " << s.name << " " << s.lastname << endl;
            count++;
        }
    }

    binFile.close();
    resFile.close();

    if (count > 0) {
        cout << "Найдено " << count << " студентов. Список в файле students_by_age.txt" << endl;
    }
    else {
        cout << "Студентов старше " << minAge << " лет не найдено." << endl;
    }
}