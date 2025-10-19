#include "product.h"
#include <iostream>

Product::Product(std::string n, std::string c, std::string s, 
                std::string w, time_t date)
    : name(n), category(c), status(s), 
      workshop_name(w), production_date(date) {}

void Product::add_production_stage(const std::string& stage) {
    production_stages.push_back(stage);
}

void Product::set_workshop(const std::string& workshop) {
    workshop_name = workshop;
}

void Product::set_production_date(time_t date) {
    production_date = date;
}

void Product::display() const {
    std::cout << "Продукт: " << name 
              << " (" << category << ")"
              << ", Статус: " << status
              << ", Цех: " << workshop_name
              << std::endl;
}

// Гетери
std::string Product::get_name() const { return name; }
std::string Product::get_category() const { return category; }
std::string Product::get_status() const { return status; }
std::string Product::get_workshop() const { return workshop_name; }
time_t Product::get_production_date() const { return production_date; }
const std::vector<std::string>& Product::get_production_stages() const { 
    return production_stages; 
}