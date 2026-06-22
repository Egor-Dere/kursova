#include "Person.h"
#include <sstream>
#include <stdexcept>

//  Конструктор без параметрів 
Person::Person()
    : fullName("Невідомий Невідомий"),
      day(1), month(1), year(2000),
      height(170.0), weight(70.0),
      gender("male")
{}

//  Конструктор з параметрами 
Person::Person(const std::string& fullName,
               int day, int month, int year,
               double height, double weight,
               const std::string& gender)
    : fullName(fullName),
      day(day), month(month), year(year),
      gender(gender)
{
    if (height <= 0 || height > 300)
        throw std::invalid_argument("Некоректний зріст: " + std::to_string(height));
    if (weight <= 0 || weight > 500)
        throw std::invalid_argument("Некоректна вага: " + std::to_string(weight));
    this->height = height;
    this->weight = weight;
}

void Person::setWeight(double w) {
    if (w <= 0 || w > 500)
        throw std::invalid_argument("Некоректна вага: " + std::to_string(w));
    weight = w;
}

bool Person::hasTwoWordName() const {
    size_t spacePos = fullName.find(' ');
    if (spacePos == std::string::npos) return false;
    // Перевіряємо, що більше пробілів немає
    size_t nextSpace = fullName.find(' ', spacePos + 1);
    return nextSpace == std::string::npos;
}
bool Person::isUnderweight() const {
    return weight < 50.0;
}

void Person::changeWeightByPercent(double percent) {
    double newWeight = weight * (1.0 + percent / 100.0);
    if (newWeight <= 0) newWeight = 0.1;
    weight = newWeight;
}

void Person::print(std::ostream& os) const {
    os << "=== Person ===\n";
    os << "  Ім'я:             " << fullName << "\n";
    os << "  Дата народження:  " << day << "." << month << "." << year << "\n";
    os << "  Зріст:            " << height << " см\n";
    os << "  Вага:             " << weight << " кг\n";
    os << "  Стать:            " << gender << "\n";
    os << "  Два слова в імені: " << (hasTwoWordName() ? "так" : "ні") << "\n";
    os << "  Недостатня вага:   " << (isUnderweight() ? "так" : "ні") << "\n";
}

std::ostream& operator<<(std::ostream& os, const Person& p) {
    p.print(os);
    return os;
}
