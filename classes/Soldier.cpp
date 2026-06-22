#include "Soldier.h"
#include <stdexcept>
#include <cstdlib>   
#include <ctime>    

//  Ієрархія звань 
const std::vector<std::string> Soldier::RANKS = {
    "Рядовий",
    "Молодший сержант",
    "Сержант",
    "Старший сержант",
    "Старшина",
    "Прапорщик",
    "Молодший лейтенант",
    "Лейтенант",
    "Старший лейтенант",
    "Капітан",
    "Майор",
    "Підполковник",
    "Полковник"
};

//  Індекс поточного звання 
int Soldier::rankIndex() const {
    for (int i = 0; i < (int)RANKS.size(); ++i)
        if (RANKS[i] == rank) return i;
    return -1;
}

//  Конструктор без параметрів 
Soldier::Soldier()
    : Person(),
      rank("Рядовий"),
      armament("АК-74"),
      serviceYears(0),
      battleCount(0),
      serviceType(ServiceType::CONSCRIPT)
{
    std::srand((unsigned)std::time(nullptr));
}

//  Конструктор з параметрами 
Soldier::Soldier(const std::string& fullName,
                 int day, int month, int year,
                 double height, double weight,
                 const std::string& gender,
                 const std::string& rank,
                 const std::string& armament,
                 int serviceYears,
                 int battleCount,
                 ServiceType serviceType)
    : Person(fullName, day, month, year, height, weight, gender),
      rank(rank),
      armament(armament),
      serviceType(serviceType)
{
    if (serviceYears < 0)
        throw std::invalid_argument("Термін служби не може бути від'ємним");
    if (battleCount < 0)
        throw std::invalid_argument("Кількість боїв не може бути від'ємною");
    this->serviceYears  = serviceYears;
    this->battleCount   = battleCount;
    std::srand((unsigned)std::time(nullptr));
}


void Soldier::setServiceYears(int y) {
    if (y < 0) throw std::invalid_argument("Термін служби не може бути від'ємним");
    serviceYears = y;
}

bool Soldier::conductBattle() {
    if (serviceType == ServiceType::RESERVE) {
        std::cout << "  [!] " << fullName
                  << " знаходиться в запасі і не може брати участь у бою!\n";
        return false;
    }

    battleCount++;
    std::cout << "  [*] " << fullName << " провів бій. "
              << "Загальна кількість боїв: " << battleCount << "\n";
    int idx = rankIndex();
    bool promoted = false;

    if (idx >= 0 && idx < (int)RANKS.size() - 1) {
        bool byCount = (battleCount % 5 == 0);
        bool byChance = (std::rand() % 4 == 0); 
        if (byCount || byChance) {
            rank = RANKS[idx + 1];
            promoted = true;
            std::cout << "  [★] Підвищення звання! Тепер: " << rank << "\n";
        }
    } else if (idx == (int)RANKS.size() - 1) {
        std::cout << "  [★] " << fullName << " вже має найвище звання: " << rank << "\n";
    }

    return promoted;
}

void Soldier::demobilize() {
    if (serviceType == ServiceType::RESERVE) {
        std::cout << "  [!] " << fullName << " вже знаходиться в запасі.\n";
        return;
    }
    serviceType = ServiceType::RESERVE;
    std::cout << "  [✓] " << fullName << " звільнено в запас.\n";
}

std::string Soldier::serviceTypeToString(ServiceType st) {
    switch (st) {
        case ServiceType::CONSCRIPT: return "Строкова служба";
        case ServiceType::RESERVE:   return "Запас";
        case ServiceType::CONTRACT:  return "Контракт";
    }
    return "Невідомо";
}

void Soldier::print(std::ostream& os) const {
    os << "=== Soldier (Солдат) ===\n";
    os << "  Ім'я:              " << fullName << "\n";
    os << "  Дата народження:   " << day << "." << month << "." << year << "\n";
    os << "  Зріст:             " << height << " см\n";
    os << "  Вага:              " << weight << " кг\n";
    os << "  Стать:             " << gender << "\n";
    os << "  Два слова в імені:  " << (hasTwoWordName() ? "так" : "ні") << "\n";
    os << "  Недостатня вага:    " << (isUnderweight() ? "так" : "ні") << "\n";
    os << "  --- Дані солдата ---\n";
    os << "  Звання:            " << rank << "\n";
    os << "  Озброєння:         " << armament << "\n";
    os << "  Термін служби:     " << serviceYears << " р.\n";
    os << "  Кількість боїв:    " << battleCount << "\n";
    os << "  Тип служби:        " << serviceTypeToString(serviceType) << "\n";
}

std::ostream& operator<<(std::ostream& os, const Soldier& s) {
    s.print(os);
    return os;
}
