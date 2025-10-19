#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>

class Employee {
private:
    std::string name;
    std::string position;
    std::string category;

public:
    Employee(std::string n, std::string p, std::string c);
    void display() const;
    std::string get_name() const;
    std::string get_position() const;
    std::string get_category() const;
};

#endif