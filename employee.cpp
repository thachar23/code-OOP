#include "employee.h"
#include <iostream>

Employee::Employee(std::string n, std::string p, std::string c)
    : name(n), position(p), category(c) {}

void Employee::display() const {
    std::cout << "Ім'я: " << name << ", Посада: " << position << ", Категорія: " << category << std::endl;
}

std::string Employee::get_name() const { return name; }
std::string Employee::get_position() const { return position; }
std::string Employee::get_category() const { return category; }