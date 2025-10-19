#ifndef DATABASE_H
#define DATABASE_H

#include "product.h"
#include "employee.h"
#include "workshop.h"
#include "assemblyteam.h"
#include "testlab.h"
#include <vector>
#include <string>
#include <map>
#include <ctime>

class Database {
private:
    std::vector<Product> products;
    std::vector<Employee> employees;
    std::vector<Workshop> workshops;
    std::vector<AssemblyTeam> assemblyTeams;
    std::vector<TestLab> testLabs;
    

public:
    void initialize();
    
    // Основні операції
    void list_products() const;
    void add_product();
    void manage_employees();
    void save_to_file(const std::string& filename) const;
    void load_from_file(const std::string& filename);
    void add_workshop();
    void list_workshops() const;
    
    // Реалізація 14 пунктів
    void get_products_by_category_and_workshop(const std::string& category, const std::string& workshop_name = "") const;
    void get_production_stats(time_t start_date, time_t end_date, const std::string& workshop_name = "", const std::string& section_name = "") const;
    void get_personnel_info(const std::string& category = "", const std::string& workshop_name = "") const;
    void get_sections_info(const std::string& workshop_name = "") const;
    void get_product_workflow(const std::string& product_name) const;
    void get_teams_by_section(const std::string& section_name, const std::string& workshop_name = "") const;
    void get_masters_by_section(const std::string& section_name, const std::string& workshop_name = "") const;
    void get_current_production(const std::string& category = "", const std::string& section_name = "", const std::string& workshop_name = "") const;
    void get_assembly_team(const std::string& product_name) const;
    void get_test_labs_for_product(const std::string& product_name) const;
    void get_products_tested_in_lab(const std::string& lab_name, time_t start_date, time_t end_date, const std::string& category = "") const;
    void get_testers_for_product(const std::string& product_name, const std::string& lab_name = "", time_t start_date = 0, time_t end_date = 0) const;
    void get_equipment_for_product(const std::string& product_name, const std::string& lab_name = "", time_t start_date = 0, time_t end_date = 0) const;
    void get_current_assembly_stats(const std::string& category = "", const std::string& section_name = "", const std::string& workshop_name = "") const;
};

#endif