#pragma once
#include "Person.h"
#include <string>
#include <iostream>

class Worker : public Person {
private:
    std::string profession;   
    double      salary;       
    int         workExpYears; 

public:
    
    Worker();

    Worker(const std::string& fullName,
           int day, int month, int year,
           double height, double weight,
           const std::string& gender,
           const std::string& profession,
           double salary,
           int workExpYears);

    ~Worker() override = default;

    std::string getProfession()   const { return profession; }
    double      getSalary()       const { return salary; }
    int         getWorkExpYears() const { return workExpYears; }

    void setProfession(const std::string& p) { profession = p; }
    void setSalary(double s);
    void setWorkExpYears(int y);

    
    void print(std::ostream& os = std::cout) const override;

    friend std::ostream& operator<<(std::ostream& os, const Worker& w);
};
