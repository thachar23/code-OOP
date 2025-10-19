#ifndef ASSEMBLYTEAM_H
#define ASSEMBLYTEAM_H

#include <string>
#include <vector>

class AssemblyTeam {
private:
    std::string product_name;
    std::vector<std::string> members;

public:
    AssemblyTeam(const std::string& product);
    
    void add_member(const std::string& member);
    std::string get_product_name() const;
    const std::vector<std::string>& get_members() const;
    
    void display() const; // Вивід інформації про бригаду
};

#endif