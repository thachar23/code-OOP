#ifndef SECTION_H
#define SECTION_H

#include <string>

class Section {
private:
    std::string name;
    std::string supervisor;

public:
    Section(const std::string& name, const std::string& supervisor);
    
    std::string get_name() const;
    std::string get_supervisor() const;
    
    void display() const;
};

#endif
