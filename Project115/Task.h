#pragma once
#include <cstring>
#include <iostream>

struct Date
{
    unsigned int day;
    unsigned int month;
    unsigned int year;
};

struct Time
{
    unsigned hours;
    unsigned minutes;
};

class Task
{
public:
    char* name;
    unsigned int priority;
    char* description;
    char* tag;
    Date date;
    Time time;

    Task()
    {
        name = nullptr;
        description = nullptr;
        tag = nullptr;
    }
    ~Task();

	char* getName() 
    { 
        return name; 
    }
	unsigned int getPriority() 
    { 
        return priority; 
    }
	char* getDescription() 
    { 
        return description; 
    }
	char* getTag() 
    { 
        return tag; 
    }

    void Show() const;
};