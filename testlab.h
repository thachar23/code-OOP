#ifndef TESTLAB_H
#define TESTLAB_H

#include <string>
#include <vector>
#include <ctime>
#include <utility>

class TestLab {
private:
    std::string name;
    std::vector<std::string> equipment;
    std::vector<std::string> testers;
    std::vector<std::pair<std::string, time_t>> tested_products;

public:
    TestLab(const std::string& lab_name);
    
    void add_equipment(const std::string& eq);
    void add_tester(const std::string& tester);
    void add_tested_product(const std::string& product, time_t date);
    
    bool has_tested_product(const std::string& product_name) const;
    std::vector<std::string> get_products_tested_between(time_t start, time_t end) const;
    std::vector<std::string> get_testers_for_product(const std::string& product) const;
    std::vector<std::string> get_equipment_for_product(const std::string& product) const;
    
    const std::vector<std::pair<std::string, time_t>>& get_tested_products() const;
    const std::vector<std::string>& get_testers() const;
    const std::vector<std::string>& get_equipment() const;
    std::string get_name() const;
    
    void display() const;
    
    static std::string format_date(time_t date);
};

#endif