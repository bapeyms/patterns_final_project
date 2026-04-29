#include "Task.h"

Task::~Task()
{
    delete[] name;
    delete[] description;
    delete[] tag;
}


void Task::Show() const
{
    std::cout << "Task: " << name << std::endl;
    std::cout << "Description: " << description << std::endl;
    std::cout << "Priority: " << priority << std::endl;
    std::cout << "Execution date: "
        << date.day << "." << date.month << "." << date.year << std::endl;
    std::cout << "Execution time: "
        << time.hours << ":" << time.minutes << std::endl;
    std::cout << "Tag: " << tag << std::endl;
}

