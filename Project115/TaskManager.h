#pragma once
#include "Task.h"
#include "SearchStrategy.h"
#include <iostream>
#include <fstream>
#include <windows.h>

class TaskManager
{
private:
	Task* tasks;
	int size;

public:
	TaskManager()
	{
		tasks = new Task[100];
		size = 0;
	}

	~TaskManager()
	{
		delete[] tasks;
	}

	int getSize() 
	{ 
		return size;
	}
	Task* getTasks() 
	{ 
		return tasks; 
	}

	void AddTask();
	void DeleteTask();
	void EditTask();
	void SortTask();
	void SearchTask();
	void SaveToFile(const std::string& filename);
};