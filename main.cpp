#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <limits>
#include "classes/Person.h"
#include "classes/Worker.h"
#include "classes/Soldier.h"


static Soldier* getSoldier(std::vector<std::shared_ptr<Person>>& people, int idx) {
    if (idx < 0 || idx >= (int)people.size()) return nullptr;
    return dynamic_cast<Soldier*>(people[idx].get());
}

using namespace std;
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

int readInt(const string& prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) { clearInput(); return v; }
        cerr << "  [!] Введіть ціле число.\n";
        clearInput();
    }
}

double readDouble(const string& prompt) {
    double v;
    while (true) {
        cout << prompt;
        if (cin >> v) { clearInput(); return v; }
        cerr << "  [!] Введіть число.\n";
        clearInput();
    }
}

//  Меню 

void printMenu() {
    cout << "\n========== МЕНЮ ==========\n"
         << " 1. Додати Person\n"
         << " 2. Додати Worker (Робітник)\n"
         << " 3. Додати Soldier (Солдат)\n"
         << " 4. Вивести всіх\n"
         << " 5. Вивести за типом\n"
         << " 6. Видалити за номером\n"
         << " 7. Пошук за ім'ям\n"
         << " 8. Змінити вагу (за %) для запису\n"
         << " 9. Провести бій (Soldier)\n"
         << " 10. Звільнити в запас (Soldier)\n"
         << " 0. Вихід\n"
         << "===========================\n"
         << "Ваш вибір: ";
}

//  Зчитування об'єктів 

shared_ptr<Person> inputPerson() {
    string name   = readLine("  ПІБ (два слова через пробіл): ");
    int d  = readInt("  День народження: ");
    int m  = readInt("  Місяць: ");
    int y  = readInt("  Рік: ");
    double h = readDouble("  Зріст (см): ");
    double w = readDouble("  Вага (кг): ");
    string g = readLine("  Стать (male/female): ");
    try {
        return make_shared<Person>(name, d, m, y, h, w, g);
    } catch (const exception& e) {
        cerr << "  [!] Помилка: " << e.what() << "\n";
        return nullptr;
    }
}

shared_ptr<Person> inputWorker() {
    string name   = readLine("  ПІБ: ");
    int d  = readInt("  День: ");
    int mo = readInt("  Місяць: ");
    int y  = readInt("  Рік: ");
    double h  = readDouble("  Зріст (см): ");
    double w  = readDouble("  Вага (кг): ");
    string g  = readLine("  Стать: ");
    string pr = readLine("  Спеціальність: ");
    double sl = readDouble("  Зарплата (грн): ");
    int exp   = readInt("  Стаж (роки): ");
    try {
        return make_shared<Worker>(name, d, mo, y, h, w, g, pr, sl, exp);
    } catch (const exception& e) {
        cerr << "  [!] Помилка: " << e.what() << "\n";
        return nullptr;
    }
}

shared_ptr<Person> inputSoldier() {
    string name  = readLine("  ПІБ: ");
    int d  = readInt("  День: ");
    int mo = readInt("  Місяць: ");
    int y  = readInt("  Рік: ");
    double h = readDouble("  Зріст (см): ");
    double w = readDouble("  Вага (кг): ");
    string g = readLine("  Стать: ");
    string rk = readLine("  Звання (напр. Рядовий): ");
    string arm = readLine("  Озброєння (напр. АК-74): ");
    int sv  = readInt("  Термін служби (роки): ");
    int bc  = readInt("  Кількість боїв: ");
    cout << "  Тип служби: 1=Строкова  2=Запас  3=Контракт: ";
    int st; cin >> st; clearInput();
    ServiceType stype = ServiceType::CONSCRIPT;
    if (st == 2) stype = ServiceType::RESERVE;
    if (st == 3) stype = ServiceType::CONTRACT;
    try {
        return make_shared<Soldier>(name, d, mo, y, h, w, g, rk, arm, sv, bc, stype);
    } catch (const exception& e) {
        cerr << "  [!] Помилка: " << e.what() << "\n";
        return nullptr;
    }
}

//  

void printEntry(int idx, const shared_ptr<Person>& p) {
    cout << "\n[" << idx << "] ";
    p->print(cout);
}

//  MAIN 

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    vector<shared_ptr<Person>> people;
    int choice = -1;

    while (choice != 0) {
        printMenu();
        if (!(cin >> choice)) { clearInput(); continue; }
        clearInput();

        switch (choice) {

        //  Додати Person
        case 1: {
            auto p = inputPerson();
            if (p) { people.push_back(p); cout << "  [+] Person додано.\n"; }
            break;
        }

        //  Додати Worker 
        case 2: {
            auto p = inputWorker();
            if (p) { people.push_back(p); cout << "  [+] Worker додано.\n"; }
            break;
        }

        //  Додати Soldier 
        case 3: {
            auto p = inputSoldier();
            if (p) { people.push_back(p); cout << "  [+] Soldier додано.\n"; }
            break;
        }

        //  Вивести всіх 
        case 4: {
            if (people.empty()) { cout << "  Список порожній.\n"; break; }
            for (int i = 0; i < (int)people.size(); ++i)
                printEntry(i, people[i]);
            break;
        }

        //  Вивести за типом 
        case 5: {
            cout << "  Тип: 1=Person  2=Worker  3=Soldier: ";
            int t; cin >> t; clearInput();
            bool found = false;
            for (int i = 0; i < (int)people.size(); ++i) {
                bool show = false;
                if (t == 1 && !dynamic_cast<Worker*>(people[i].get())
                           && !dynamic_cast<Soldier*>(people[i].get())) show = true;
                if (t == 2 &&  dynamic_cast<Worker*>(people[i].get()))  show = true;
                if (t == 3 &&  dynamic_cast<Soldier*>(people[i].get())) show = true;
                if (show) { printEntry(i, people[i]); found = true; }
            }
            if (!found) cout << "  Записів цього типу не знайдено.\n";
            break;
        }

        //  Видалити 
        case 6: {
            if (people.empty()) { cout << "  Список порожній.\n"; break; }
            int idx = readInt("  Номер запису для видалення: ");
            if (idx < 0 || idx >= (int)people.size()) {
                cout << "  [!] Некоректний номер.\n";
            } else {
                people.erase(people.begin() + idx);
                cout << "  [-] Запис видалено.\n";
            }
            break;
        }

        //  Пошук за ім'ям 
        case 7: {
            string query = readLine("  Введіть ім'я (або частину): ");
            bool found = false;
            for (int i = 0; i < (int)people.size(); ++i) {
                if (people[i]->getFullName().find(query) != string::npos) {
                    printEntry(i, people[i]);
                    found = true;
                }
            }
            if (!found) cout << "  Нічого не знайдено.\n";
            break;
        }

        //  Змінити вагу на % 
        case 8: {
            if (people.empty()) { cout << "  Список порожній.\n"; break; }
            int idx = readInt("  Номер запису: ");
            if (idx < 0 || idx >= (int)people.size()) {
                cout << "  [!] Некоректний номер.\n"; break;
            }
            double pct = readDouble("  Відсоток зміни (наприклад, -10 або +20): ");
            people[idx]->changeWeightByPercent(pct);
            cout << "  [*] Нова вага: " << people[idx]->getWeight() << " кг\n";
            break;
        }

        //  Провести бій 
        case 9: {
            if (people.empty()) { cout << "  Список порожній.\n"; break; }
            int idx = readInt("  Номер запису (солдата): ");
            Soldier* s = getSoldier(people, idx);
            if (!s) {
                cout << "  [!] Запис не знайдено або це не Soldier.\n"; break;
            }
            s->conductBattle();
            break;
        }

        //  Звільнити в запас 
        case 10: {
            if (people.empty()) { cout << "  Список порожній.\n"; break; }
            int idx = readInt("  Номер запису (солдата): ");
            Soldier* s = getSoldier(people, idx);
            if (!s) {
                cout << "  [!] Запис не знайдено або це не Soldier.\n"; break;
            }
            s->demobilize();
            break;
        }

        case 0:
            cout << "  До побачення!\n";
            break;

        default:
            cout << "  [!] Невідома команда.\n";
        }
    }

    return 0;
}
