#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <vector>
#include <ctime>

class Product {
private:
    std::string name;
    std::string category;
    std::string status;
    std::string workshop_name;
    time_t production_date;
    std::vector<std::string> production_stages;

public:
    Product(std::string n, std::string c, std::string s, 
           std::string w = "", time_t date = 0);
    
    void add_production_stage(const std::string& stage);
    void set_workshop(const std::string& workshop);
    void set_production_date(time_t date);
    
    // Гетери
    std::string get_name() const;
    std::string get_category() const;
    std::string get_status() const;
    std::string get_workshop() const;
    time_t get_production_date() const;
    const std::vector<std::string>& get_production_stages() const;
    
    void display() const;
};

#endif