#pragma once
#include <string>
#include <iostream>
#include <stdexcept>

class Person {
protected:
    std::string fullName;
    int day, month, year;
    double height;  
    double weight; 
    std::string gender; 

public:
    // Конструктор без параметрів
    Person();

    // Конструктор з параметрами
    Person(const std::string& fullName,
           int day, int month, int year,
           double height, double weight,
           const std::string& gender);

    virtual ~Person() = default;

    
    std::string getFullName()  const { return fullName; }
    int         getDay()       const { return day; }
    int         getMonth()     const { return month; }
    int         getYear()      const { return year; }
    double      getHeight()    const { return height; }
    double      getWeight()    const { return weight; }
    std::string getGender()    const { return gender; }

    void setFullName(const std::string& name) { fullName = name; }
    void setWeight(double w);

    bool hasTwoWordName() const;       
    bool isUnderweight()  const;        
    void changeWeightByPercent(double percent); 

    virtual void print(std::ostream& os = std::cout) const;

    friend std::ostream& operator<<(std::ostream& os, const Person& p);
};
