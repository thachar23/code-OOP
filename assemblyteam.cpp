#include "assemblyteam.h"
#include <iostream>

AssemblyTeam::AssemblyTeam(const std::string& product) 
    : product_name(product) {}

void AssemblyTeam::add_member(const std::string& member) {
    members.push_back(member);
}

std::string AssemblyTeam::get_product_name() const {
    return product_name;
}

const std::vector<std::string>& AssemblyTeam::get_members() const {
    return members;
}

void AssemblyTeam::display() const {
    std::cout << "Бригада для виробу '" << product_name << "':\n";
    for (const auto& member : members) {
        std::cout << " - " << member << "\n";
    }
}