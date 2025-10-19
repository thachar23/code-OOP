#include "database.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <filesystem>

static std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(' ');
    if (std::string::npos == first) return "";
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

static std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(str);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

void Database::initialize() {
    workshops.emplace_back("Цех №1", "Іванов І.І.");
    workshops.emplace_back("Цех №2", "Петров П.П.");
    
    workshops[0].add_section(Section("Ділянка зварювання", "Сидоров С.С."));
    workshops[0].add_section(Section("Ділянка складання", "Коваленко К.К."));
    
    products.emplace_back("Літак МІГ-29", "Авіація", "У виробництві", "Цех №1", time(nullptr));
    products.emplace_back("Двигун РД-33", "Двигуни", "Тестування", "Цех №2", time(nullptr)-86400);
    
    employees.emplace_back("Іван Петренко", "Інженер", "ІТП");
    employees.emplace_back("Олексій Механік", "Майстер", "Робітник");
    
    AssemblyTeam team_mig29("МІГ-29");
    team_mig29.add_member("Олексій Механік");
    team_mig29.add_member("Петро Зварювач");
    assemblyTeams.push_back(team_mig29);
    
    TestLab lab1("Центральна лабораторія");
    lab1.add_equipment("Осцилограф");
    lab1.add_tester("Марія Тестувальник");
    lab1.add_tested_product("МІГ-29", time(nullptr));
    testLabs.push_back(lab1);

tm test_date = {0};
test_date.tm_year = 123; // 2023 рік
test_date.tm_mon = 10;   // Листопад (місяці 0-11)
test_date.tm_mday = 15;  // 15 число
time_t timestamp = mktime(&test_date);

products.emplace_back("Літак Су-27", "Авіація", "Тестування", "Цех №1", timestamp);
testLabs[0].add_tested_product("Літак Су-27", timestamp);
}

void Database::get_products_by_category_and_workshop(const std::string& category, const std::string& workshop_name) const {
    std::cout << "\n=== Вироби категорії '" << category << "'";
    if (!workshop_name.empty()) std::cout << " у цеху '" << workshop_name << "'";
    std::cout << " ===\n";
    
    bool found = false;
    for (const auto& product : products) {
        if (product.get_category() == category && 
            (workshop_name.empty() || product.get_workshop() == workshop_name)) {
            product.display();
            found = true;
        }
    }
    if (!found) std::cout << "Нічого не знайдено!\n";
}

void Database::get_production_stats(time_t start_date, time_t end_date, 
                                  const std::string& workshop_name, 
                                  const std::string& section_name) const {
    std::cout << "\n=== Статистика виробів за період " 
              << TestLab::format_date(start_date) << " - " 
              << TestLab::format_date(end_date) << " ===\n";
    
    int total = 0;
    std::map<std::string, int> by_category;
    
    for (const auto& product : products) {
        time_t prod_date = product.get_production_date();
        if (prod_date >= start_date && prod_date <= end_date &&
            (workshop_name.empty() || product.get_workshop() == workshop_name)) {
            total++;
            by_category[product.get_category()]++;
        }
    }
    
    std::cout << "Всього виробів: " << total << "\n";
    for (const auto& [category, count] : by_category) {
        std::cout << " - " << category << ": " << count << "\n";
    }
}

void Database::get_personnel_info(const std::string& category, 
                                const std::string& workshop_name) const {
    std::cout << "\n=== Кадровий склад";
    if (!category.empty()) std::cout << " (" << category << ")";
    if (!workshop_name.empty()) std::cout << " цеху '" << workshop_name << "'";
    std::cout << " ===\n";
    
    for (const auto& employee : employees) {
        if (category.empty() || employee.get_category() == category) {
            employee.display();
        }
    }
}

void Database::get_sections_info(const std::string& workshop_name) const {
    if (workshop_name.empty()) {
        std::cout << "\n=== Всі ділянки підприємства ===\n";
        for (const auto& workshop : workshops) {
            workshop.list_sections();
        }
    } else {
        auto it = std::find_if(workshops.begin(), workshops.end(), 
            [&workshop_name](const Workshop& w) { return w.get_name() == workshop_name; });
        
        if (it != workshops.end()) {
            std::cout << "\n=== Ділянки цеху '" << workshop_name << "' ===\n";
            it->list_sections();
        } else {
            std::cout << "Цех не знайдено!\n";
        }
    }
}

void Database::get_product_workflow(const std::string& product_name) const {
    auto it = std::find_if(products.begin(), products.end(), 
        [&product_name](const Product& p) { return p.get_name() == product_name; });
    
    if (it != products.end()) {
        std::cout << "\n=== Роботи для виробу '" << product_name << "' ===\n";
        for (const auto& stage : it->get_production_stages()) {
            std::cout << " - " << stage << "\n";
        }
    } else {
        std::cout << "Виріб не знайдено!\n";
    }
}

void Database::get_teams_by_section(const std::string& section_name, 
                                  const std::string& workshop_name) const {
    std::cout << "\n=== Бригади ділянки '" << section_name << "'";
    if (!workshop_name.empty()) std::cout << " цеху '" << workshop_name << "'";
    std::cout << " ===\n";
    
    for (const auto& team : assemblyTeams) {
        std::cout << "Бригада для виробу '" << team.get_product_name() << "':\n";
        for (const auto& member : team.get_members()) {
            std::cout << " - " << member << "\n";
        }
    }
}

void Database::get_masters_by_section(const std::string& section_name, const std::string& workshop_name) const {
    std::cout << "\n=== Майстри ділянки '" << section_name << "'";
    if (!workshop_name.empty()) std::cout << " цеху '" << workshop_name << "'";
    std::cout << " ===\n";
    
    for (const auto& workshop : workshops) {
        if (!workshop_name.empty() && workshop.get_name() != workshop_name) continue;
        
        for (const auto& section : workshop.get_sections()) {
            if (section.get_name() == section_name) {
                std::cout << "Начальник ділянки: " << section.get_supervisor() << "\n";
                return;
            }
        }
    }
    std::cout << "Нічого не знайдено!\n";
}

void Database::get_current_production(const std::string& category, 
                                    const std::string& section_name,
                                    const std::string& workshop_name) const {
    std::cout << "\n=== Поточні вироби";
    if (!category.empty()) std::cout << " категорії '" << category << "'";
    if (!section_name.empty()) std::cout << " на ділянці '" << section_name << "'";
    if (!workshop_name.empty()) std::cout << " у цеху '" << workshop_name << "'";
    std::cout << " ===\n";

    bool found = false;
    for (const auto& product : products) {
        if (product.get_status() == "У виробництві" &&
            (category.empty() || product.get_category() == category) &&
            (workshop_name.empty() || product.get_workshop() == workshop_name)) {
            product.display();
            found = true;
        }
    }

    if (!found) {
        std::cout << "Поточних виробів не знайдено\n";
        std::cout << "Перевірте:\n"
                  << "1. Чи мають вироби статус 'У виробництві'\n"
                  << "2. Чи відповідають фільтри вашим даним\n";
    }
}

void Database::get_assembly_team(const std::string& product_name) const {
    std::cout << "\n=== Бригада для виробу '" << product_name << "' ===\n";
    for (const auto& team : assemblyTeams) {
        if (team.get_product_name() == product_name) {
            team.display();
            return;
        }
    }
    std::cout << "Бригаду не знайдено!\n";
}

void Database::get_test_labs_for_product(const std::string& product_name) const {
    std::cout << "\n=== Лабораторії для виробу '" << product_name << "' ===\n";
    bool found = false;
    for (const auto& lab : testLabs) {
        if (lab.has_tested_product(product_name)) {
            lab.display();
            found = true;
        }
    }
    if (!found) std::cout << "Нічого не знайдено!\n";
}

void Database::get_products_tested_in_lab(const std::string& lab_name, 
                                        time_t start_date, 
                                        time_t end_date,
                                        const std::string& category) const {
    std::cout << "\n=== Вироби, протестовані в лабораторії '" << lab_name << "'";
    std::cout << " з " << TestLab::format_date(start_date);
    std::cout << " по " << TestLab::format_date(end_date);
    if (!category.empty()) std::cout << " категорії '" << category << "'";
    std::cout << " ===\n";

    for (const auto& lab : testLabs) {
        if (lab.get_name() == lab_name) {
            for (const auto& [product, date] : lab.get_tested_products()) {
                if (date >= start_date && date <= end_date) {
                    auto it = std::find_if(products.begin(), products.end(),
                        [&product](const Product& p) { return p.get_name() == product; });
                    if (it != products.end() && (category.empty() || it->get_category() == category)) {
                        it->display();
                    }
                }
            }
            return;
        }
    }
    std::cout << "Лабораторію не знайдено!\n";
}

void Database::get_testers_for_product(const std::string& product_name,
                                     const std::string& lab_name,
                                     time_t start_date,
                                     time_t end_date) const {
    std::cout << "\n=== Тестувальники для виробу '" << product_name << "'";
    if (!lab_name.empty()) std::cout << " у лабораторії '" << lab_name << "'";
    std::cout << " ===\n";

    bool found = false;
    for (const auto& lab : testLabs) {
        if ((lab_name.empty() || lab.get_name() == lab_name) && lab.has_tested_product(product_name)) {
            for (const auto& tester : lab.get_testers()) {
                std::cout << " - " << tester << "\n";
                found = true;
            }
        }
    }
    if (!found) std::cout << "Нічого не знайдено!\n";
}

void Database::get_equipment_for_product(const std::string& product_name,
                                       const std::string& lab_name,
                                       time_t start_date,
                                       time_t end_date) const {
    std::cout << "\n=== Обладнання для тестування '" << product_name << "'";
    if (!lab_name.empty()) std::cout << " у лабораторії '" << lab_name << "'";
    std::cout << " ===\n";

    bool found = false;
    for (const auto& lab : testLabs) {
        if ((lab_name.empty() || lab.get_name() == lab_name) && lab.has_tested_product(product_name)) {
            for (const auto& eq : lab.get_equipment()) {
                std::cout << " - " << eq << "\n";
                found = true;
            }
        }
    }
    if (!found) std::cout << "Нічого не знайдено!\n";
}

void Database::get_current_assembly_stats(const std::string& category,
                                        const std::string& section_name,
                                        const std::string& workshop_name) const {
    std::cout << "\n=== Статистика збірки";
    if (!category.empty()) std::cout << " категорії '" << category << "'";
    if (!section_name.empty()) std::cout << " на ділянці '" << section_name << "'";
    if (!workshop_name.empty()) std::cout << " у цеху '" << workshop_name << "'";
    std::cout << " ===\n";

    int total_teams = 0;
    int total_members = 0;

    for (const auto& team : assemblyTeams) {
        bool match = true;
        if (!category.empty()) {
            auto it = std::find_if(products.begin(), products.end(),
                [&team](const Product& p) { return p.get_name() == team.get_product_name(); });
            if (it == products.end() || it->get_category() != category) match = false;
        }
        if (match) {
            total_teams++;
            total_members += team.get_members().size();
        }
    }

    std::cout << "Всього бригад: " << total_teams << "\n";
    std::cout << "Всього працівників: " << total_members << "\n";
}

void Database::save_to_file(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Помилка відкриття файлу для запису!\n";
        return;
    }

    file << "[PRODUCTS]\n";
    for (const auto& p : products) {
        file << p.get_name() << "|" << p.get_category() << "|" 
             << p.get_status() << "|" << p.get_workshop() << "|" 
             << p.get_production_date() << "\n";
    }

    file << "[WORKSHOPS]\n";
    for (const auto& w : workshops) {
        file << w.get_name() << "|" << w.get_head() << "\n";
    }

    file << "[EMPLOYEES]\n";
    for (const auto& e : employees) {
        file << e.get_name() << "|" << e.get_position() << "|" << e.get_category() << "\n";
    }

    file.close();
}

void Database::load_from_file(const std::string& filename) {
    // Додаткові перевірки
    std::cout << "Спроба завантажити з файлу: " << filename << std::endl;
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Помилка: файл " << filename << " не знайдено або неможливо відкрити\n";
        std::cerr << "Поточний робочий каталог: " << std::filesystem::current_path() << std::endl;
        return;
    }

    // Очищення старих даних
    products.clear();
    workshops.clear();
    employees.clear();
    assemblyTeams.clear();
    testLabs.clear();

    std::string line, section;
    int lineNum = 0;
    
    while (std::getline(file, line)) {
        lineNum++;
        line = trim(line);
        if (line.empty()) continue;
        
        if (line[0] == '[') {
            if (line == "[PRODUCTS]") section = "products";
            else if (line == "[WORKSHOPS]") section = "workshops";
            else if (line == "[EMPLOYEES]") section = "employees";
            else if (line == "[TEAMS]") section = "teams";
            else if (line == "[LABS]") section = "labs";
            else if (line == "[PRODUCTION_STAGES]") section = "stages";
            else if (line == "[TEAMS]") section = "teams";
            else if (line == "[SECTIONS]") section = "sections";
            else if (line == "[TEST_LABS]") section = "test_labs";
            else std::cerr << "Невідомий розділ: " << line << " у рядку " << lineNum << std::endl;
            continue;
        }

        try {
            if (section == "products") {
                std::vector<std::string> parts = split(line, '|');
                if (parts.size() != 5) {
                    throw std::runtime_error("Невірна кількість полів");
                }
                time_t date = parts[4].empty() ? 0 : std::stol(parts[4]);
                products.emplace_back(trim(parts[0]), trim(parts[1]), 
                                   trim(parts[2]), trim(parts[3]), date);
            }
            else if (section == "stages") {
    std::vector<std::string> parts = split(line, '|');
    if (parts.size() == 2) {
        auto it = std::find_if(products.begin(), products.end(),
            [&parts](const Product& p) { return p.get_name() == parts[0]; });
        if (it != products.end()) {
            it->add_production_stage(trim(parts[1]));
        }
    }
}
else if (section == "teams") {
    std::vector<std::string> parts = split(line, '|');
    if (parts.size() == 2) {
        AssemblyTeam team(trim(parts[0]));
        std::vector<std::string> members = split(parts[1], ',');
        for (const auto& member : members) {
            team.add_member(trim(member));
        }
        assemblyTeams.push_back(team);
    }
}
else if (section == "sections") {
    std::vector<std::string> parts = split(line, '|');
    if (parts.size() == 3) {
        for (auto& workshop : workshops) {
            if (workshop.get_name() == trim(parts[1])) {
                workshop.add_section(Section(trim(parts[0]), trim(parts[2])));
                break;
            }
        }
    }
}
else if (section == "test_labs") {
    std::vector<std::string> parts = split(line, '|');
    if (parts.size() == 5) {
        // Шукаємо лабораторію або створюємо нову
        auto lab_it = std::find_if(testLabs.begin(), testLabs.end(),
            [&parts](const TestLab& lab) { return lab.get_name() == parts[0]; });
        
        if (lab_it == testLabs.end()) {
            testLabs.emplace_back(trim(parts[0]));
            lab_it = testLabs.end() - 1;
        }

        // Додаємо обладнання
        std::vector<std::string> equipment = split(parts[1], ',');
        for (const auto& eq : equipment) {
            lab_it->add_equipment(trim(eq));
        }

        // Додаємо тестувальників
        std::vector<std::string> testers = split(parts[2], ',');
        for (const auto& tester : testers) {
            lab_it->add_tester(trim(tester));
        }

        // Додаємо протестований виріб
        time_t date = parts[4].empty() ? 0 : std::stol(parts[4]);
        lab_it->add_tested_product(trim(parts[3]), date);
    }
}
            else if (section == "workshops") {
                std::vector<std::string> parts = split(line, '|');
                if (parts.size() != 2) {
                    throw std::runtime_error("Невірна кількість полів");
                }
                workshops.emplace_back(trim(parts[0]), trim(parts[1]));
            }
            else if (section == "employees") {
                std::vector<std::string> parts = split(line, '|');
                if (parts.size() != 3) {
                    throw std::runtime_error("Невірна кількість полів");
                }
                employees.emplace_back(trim(parts[0]), trim(parts[1]), trim(parts[2]));
            }
            else if (section == "teams") {
                // Додайте обробку для assemblyTeams
            }
            else if (section == "labs") {
                // Додайте обробку для testLabs
            }
        } catch (const std::exception& e) {
            std::cerr << "Помилка у рядку " << lineNum << ": " << line 
                     << "\nПричина: " << e.what() << std::endl;
        }
    }
    
    if (file.bad()) {
        std::cerr << "Помилка читання файлу\n";
    }
    
    file.close();
    std::cout << "Завантажено: " << products.size() << " продуктів, "
              << workshops.size() << " цехів, "
              << employees.size() << " працівників\n";
}