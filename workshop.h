#ifndef WORKSHOP_H
#define WORKSHOP_H

#include "section.h"
#include <string>
#include <vector>
#include <iostream>

class Workshop {
private:
    std::string name;
    std::string head;
    std::vector<Section> sections;
    std::vector<std::string> current_products;

public:
    Workshop(std::string n, std::string h);
    
    void add_section(const Section& section);
    void add_current_product(const std::string& product_name);
    bool is_producing(const std::string& product_name) const;
    
    // Гетери
    std::string get_name() const;
    std::string get_head() const;
    const std::vector<Section>& get_sections() const;
    const std::vector<std::string>& get_current_products() const;
    
    // Вивід інформації
    void display() const;
    void list_sections() const;
};

#endif