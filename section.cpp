#include "section.h"
#include <iostream>

Section::Section(const std::string& name, const std::string& supervisor)
    : name(name), supervisor(supervisor) {}

std::string Section::get_name() const {
    return name;
}

std::string Section::get_supervisor() const {
    return supervisor;
}

void Section::display() const {
    std::cout << "Ділянка: " << name << ", Начальник: " << supervisor << std::endl;
}
