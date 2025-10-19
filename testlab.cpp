#include "testlab.h"
#include <iostream>
#include <iomanip>
#include <ctime>

TestLab::TestLab(const std::string& lab_name) : name(lab_name) {}

void TestLab::add_equipment(const std::string& eq) {
    equipment.push_back(eq);
}

void TestLab::add_tester(const std::string& tester) {
    testers.push_back(tester);
}

void TestLab::add_tested_product(const std::string& product, time_t date) {
    tested_products.emplace_back(product, date);
}

bool TestLab::has_tested_product(const std::string& product_name) const {
    for (const auto& [product, date] : tested_products) {
        if (product == product_name) return true;
    }
    return false;
}

std::vector<std::string> TestLab::get_products_tested_between(time_t start, time_t end) const {
    std::vector<std::string> result;
    for (const auto& [product, date] : tested_products) {
        if (date >= start && date <= end) {
            result.push_back(product);
        }
    }
    return result;
}

std::vector<std::string> TestLab::get_testers_for_product(const std::string& product) const {
    if (has_tested_product(product)) {
        return testers;
    }
    return {};
}

std::vector<std::string> TestLab::get_equipment_for_product(const std::string& product) const {
    if (has_tested_product(product)) {
        return equipment;
    }
    return {};
}

std::string TestLab::format_date(time_t date) {
    char buffer[80];
    struct tm* timeinfo = localtime(&date);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    return buffer;
}

const std::vector<std::pair<std::string, time_t>>& TestLab::get_tested_products() const {
    return tested_products;
}

const std::vector<std::string>& TestLab::get_testers() const {
    return testers;
}

const std::vector<std::string>& TestLab::get_equipment() const {
    return equipment;
}

std::string TestLab::get_name() const {
    return name;
}

void TestLab::display() const {
    std::cout << "Лабораторія: " << name << "\n";
    std::cout << "Обладнання: ";
    for (const auto& eq : equipment) std::cout << eq << ", ";
    std::cout << "\nТестувальники: ";
    for (const auto& tester : testers) std::cout << tester << ", ";
    std::cout << "\nТестовані вироби: ";
    for (const auto& [product, date] : tested_products) std::cout << product << " (" << format_date(date) << "), ";
    std::cout << "\n";
}