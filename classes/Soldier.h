#pragma once
#include "Person.h"
#include <string>
#include <iostream>
#include <vector>

//  Тип служби 
enum class ServiceType {
    CONSCRIPT,  
    RESERVE,    
    CONTRACT    
};



class Soldier : public Person {
private:
    std::string rank;          
    std::string armament;      
    int         serviceYears;  
    int         battleCount;   
    ServiceType serviceType;   
    static const std::vector<std::string> RANKS;

    int rankIndex() const;

public:
    // Конструктор без параметрів
    Soldier();

    // Конструктор з параметрами
    Soldier(const std::string& fullName,
            int day, int month, int year,
            double height, double weight,
            const std::string& gender,
            const std::string& rank,
            const std::string& armament,
            int serviceYears,
            int battleCount,
            ServiceType serviceType);

    ~Soldier() override = default;

 
    std::string getRank()         const { return rank; }
    std::string getArmament()     const { return armament; }
    int         getServiceYears() const { return serviceYears; }
    int         getBattleCount()  const { return battleCount; }
    ServiceType getServiceType()  const { return serviceType; }

    
    void setRank(const std::string& r)     { rank = r; }
    void setArmament(const std::string& a) { armament = a; }
    void setServiceYears(int y);
    void setServiceType(ServiceType st)    { serviceType = st; }

    bool conductBattle();

    void demobilize();

    static std::string serviceTypeToString(ServiceType st);

    void print(std::ostream& os = std::cout) const override;

    
    friend std::ostream& operator<<(std::ostream& os, const Soldier& s);
};
