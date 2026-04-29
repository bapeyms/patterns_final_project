#pragma once
#include "Task.h"

class SearchStrategy 
{
public:
    virtual ~SearchStrategy() {}
    virtual bool matches(const Task& task) = 0;
};

class NameSearch : public SearchStrategy 
{
    char query[256];
public:
    NameSearch(const char* q) 
    { 
        strcpy_s(query, 256, q); 
    }
    bool matches(const Task& task) override 
    {
        return strstr(task.name, query) != nullptr;
    }
};

class PrioritySearch : public SearchStrategy 
{
    int priority;
public:
    PrioritySearch(int p) : priority(p) {}
    bool matches(const Task& task) override 
    {
        return task.priority == priority;
    }
};

class DescriptionSearch : public SearchStrategy 
{
    char query[256];
public:
    DescriptionSearch(const char* q) 
    { 
        strcpy_s(query, 256, q); 
    }
    bool matches(const Task& task) override 
    {
        return strstr(task.description, query) != nullptr;
    }
};

class DateSearch : public SearchStrategy 
{
    int d, m, y;
public:
    DateSearch(int day, int month, int year) : d(day), m(month), y(year) {}
    bool matches(const Task& task) override 
    {
        return task.date.day == d && task.date.month == m && task.date.year == y;
    }
};

class TimeSearch : public SearchStrategy 
{
    int h, m;
public:
    TimeSearch(int hours, int minutes) : h(hours), m(minutes) {}
    bool matches(const Task& task) override 
    {
        return task.time.hours == h && task.time.minutes == m;
    }
};

