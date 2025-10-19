#include "workshop.h"
#include <iostream>

Workshop::Workshop(std::string n, std::string h) : name(n), head(h) {}

void Workshop::add_section(const Section& section) {
    sections.push_back(section);
}

void Workshop::add_current_product(const std::string& product_name) {
    current_products.push_back(product_name);
}

bool Workshop::is_producing(const std::string& product_name) const {
    for (const auto& product : current_products) {
        if (product == product_name) return true;
    }
    return false;
}

const std::vector<std::string>& Workshop::get_current_products() const {
    return current_products;
}

std::string Workshop::get_name() const {
    return name;
}

std::string Workshop::get_head() const {
    return head;
}

const std::vector<Section>& Workshop::get_sections() const {
    return sections;
}

void Workshop::display() const {
    std::cout << "Цех: " << name << ", Начальник: " << head << std::endl;
}

void Workshop::list_sections() const {
    std::cout << "Ділянки цеху \"" << name << "\":" << std::endl;
    for (const auto& section : sections) {
        section.display();
    }
}