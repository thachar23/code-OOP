#include "database.h"
#include <iostream>
#include <ctime>
#include <limits>
#include <iomanip>

using namespace std;


time_t input_date(const string& prompt) {
    cout << prompt << " (рррр-мм-дд): ";
    string date_str;
    cin >> date_str;
    
    tm tm = {};
    istringstream iss(date_str);
    iss >> get_time(&tm, "%Y-%m-%d");
    return mktime(&tm);
}

void print_menu() {
    cout << "\n=== Система управління виробництвом ===" << endl;
    cout << " 1. Перелік виробів за категорією" << endl;
    cout << " 2. Статистика виробів за період" << endl;
    cout << " 3. Кадровий склад" << endl;
    cout << " 4. Інформація про ділянки" << endl;
    cout << " 5. Роботи для виробу" << endl;
    cout << " 6. Бригади ділянки/цеху" << endl;
    cout << " 7. Майстри ділянки/цеху" << endl;
    cout << " 8. Поточні вироби" << endl;
    cout << " 9. Бригада для виробу" << endl;
    cout << "10. Лабораторії для виробу" << endl;
    cout << "11. Вироби за лабораторією" << endl;
    cout << "12. Випробувачі" << endl;
    cout << "13. Обладнання" << endl;
    cout << "14. Статистика збірки" << endl;
    cout << "15. Зберегти дані" << endl;
    cout << "16. Завантажити дані" << endl;
    cout << " 0. Вихід" << endl;
    cout << "Вибір: ";
}

string input_string(const string& prompt) {
    cout << prompt;
    string input;
    cin.ignore();
    getline(cin, input);
    return input;
}

int main() {
    Database db;
    db.initialize();

    int choice;
    do {
        print_menu();
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть число: ";
        }

        string input, category, product_name, workshop_name, section_name, lab_name;
        time_t start_date, end_date;

        switch (choice) {
            case 1: // Перелік виробів за категорією
                category = input_string("Введіть категорію: ");
                workshop_name = input_string("Введіть цех (або залиште порожнім): ");
                db.get_products_by_category_and_workshop(category, workshop_name);
                break;

            case 2: // Статистика за період
                start_date = input_date("Початкова дата");
                end_date = input_date("Кінцева дата");
                workshop_name = input_string("Введіть цех (або залиште порожнім): ");
                section_name = input_string("Введіть ділянку (або залиште порожнім): ");
                db.get_production_stats(start_date, end_date, workshop_name, section_name);
                break;

            case 3: // Кадровий склад
                category = input_string("Введіть категорію персоналу (або залиште порожнім): ");
                workshop_name = input_string("Введіть цех (або залиште порожнім): ");
                db.get_personnel_info(category, workshop_name);
                break;

            case 4: // Інформація про ділянки
                workshop_name = input_string("Введіть цех (або залиште порожнім): ");
                db.get_sections_info(workshop_name);
                break;

            case 5: // Роботи для виробу
                product_name = input_string("Введіть назву виробу: ");
                db.get_product_workflow(product_name);
                break;

            case 6: // Бригади ділянки
                section_name = input_string("Введіть назву ділянки: ");
                workshop_name = input_string("Введіть цех (або залиште порожнім): ");
                db.get_teams_by_section(section_name, workshop_name);
                break;

            case 7: // Майстри ділянки
                section_name = input_string("Введіть назву ділянки: ");
                workshop_name = input_string("Введіть цех (або залиште порожнім): ");
                db.get_masters_by_section(section_name, workshop_name);
                break;

            case 8: // Поточні вироби
                category = input_string("Введіть категорію (або залиште порожнім): ");
                section_name = input_string("Введіть ділянку (або залиште порожнім): ");
                workshop_name = input_string("Введіть цех (або залиште порожнім): ");
                db.get_current_production(category, section_name, workshop_name);
                break;

            case 9: // Бригада для виробу
                product_name = input_string("Введіть назву виробу: ");
                db.get_assembly_team(product_name);
                break;

            case 10: // Лабораторії для виробу
                product_name = input_string("Введіть назву виробу: ");
                db.get_test_labs_for_product(product_name);
                break;

            case 11: // Вироби за лабораторією
                lab_name = input_string("Введіть назву лабораторії: ");
                start_date = input_date("Початкова дата");
                end_date = input_date("Кінцева дата");
                category = input_string("Введіть категорію (або залиште порожнім): ");
                db.get_products_tested_in_lab(lab_name, start_date, end_date, category);
                break;

            case 12: // Випробувачі
                product_name = input_string("Введіть назву виробу: ");
                lab_name = input_string("Введіть лабораторію (або залиште порожнім): ");
                db.get_testers_for_product(product_name, lab_name);
                break;

            case 13: // Обладнання
                product_name = input_string("Введіть назву виробу: ");
                lab_name = input_string("Введіть лабораторію (або залиште порожнім): ");
                db.get_equipment_for_product(product_name, lab_name);
                break;

            case 14: // Статистика збірки
                category = input_string("Введіть категорію (або залиште порожнім): ");
                section_name = input_string("Введіть ділянку (або залиште порожнім): ");
                workshop_name = input_string("Введіть цех (або залиште порожнім): ");
                db.get_current_assembly_stats(category, section_name, workshop_name);
                break;

            case 15: // Збереження
                db.save_to_file("data.txt");
                break;

            case 16: // Завантаження
                db.load_from_file("data.txt");
                break;

            case 0:
                cout << "Вихід..." << endl;
                break;

            default:
                cout << "Невірний вибір!" << endl;
        }
    } while (choice != 0);

    return 0;
}