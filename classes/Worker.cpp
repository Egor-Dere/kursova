#include "Worker.h"
#include <stdexcept>

//  Конструктор без параметрів 
Worker::Worker()
    : Person(),
      profession("Невизначено"),
      salary(0.0),
      workExpYears(0)
{}

//  Конструктор з параметрами 
Worker::Worker(const std::string& fullName,
               int day, int month, int year,
               double height, double weight,
               const std::string& gender,
               const std::string& profession,
               double salary,
               int workExpYears)
    : Person(fullName, day, month, year, height, weight, gender),
      profession(profession)
{
    if (salary < 0)
        throw std::invalid_argument("Зарплата не може бути від'ємною");
    if (workExpYears < 0)
        throw std::invalid_argument("Стаж не може бути від'ємним");
    this->salary       = salary;
    this->workExpYears = workExpYears;
}

void Worker::setSalary(double s) {
    if (s < 0) throw std::invalid_argument("Зарплата не може бути від'ємною");
    salary = s;
}

void Worker::setWorkExpYears(int y) {
    if (y < 0) throw std::invalid_argument("Стаж не може бути від'ємним");
    workExpYears = y;
}

void Worker::print(std::ostream& os) const {
    os << "=== Worker (Робітник) ===\n";
    os << "  Ім'я:             " << fullName << "\n";
    os << "  Дата народження:  " << day << "." << month << "." << year << "\n";
    os << "  Зріст:            " << height << " см\n";
    os << "  Вага:             " << weight << " кг\n";
    os << "  Стать:            " << gender << "\n";
    os << "  Два слова в імені: " << (hasTwoWordName() ? "так" : "ні") << "\n";
    os << "  Недостатня вага:   " << (isUnderweight() ? "так" : "ні") << "\n";
    os << "  --- Дані робітника ---\n";
    os << "  Спеціальність:    " << profession << "\n";
    os << "  Зарплата:         " << salary << " грн\n";
    os << "  Стаж:             " << workExpYears << " р.\n";
}

std::ostream& operator<<(std::ostream& os, const Worker& w) {
    w.print(os);
    return os;
}
