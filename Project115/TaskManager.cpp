#include "TaskManager.h"

void TaskManager::AddTask()
{
	Task* task = &tasks[size];

	int sizeData = 0;
	const int N = 256;
	char data[N];

	std::cin.ignore();
	std::cout << "Task: ";
	std::cin.getline(data, N);
	sizeData = strlen(data) + 1;
	task->name = new char[sizeData];
	strcpy_s(task->name, sizeData, data);

	std::cout << "Priority (1-3): ";
	std::cin >> task->priority;

	std::cin.ignore();
	std::cout << "Description: ";
	std::cin.getline(data, N);
	sizeData = strlen(data) + 1;
	task->description = new char[sizeData];
	strcpy_s(task->description, sizeData, data);

	std::cout << "Tag: ";
	std::cin.getline(data, N);
	sizeData = strlen(data) + 1;
	task->tag = new char[sizeData];
	strcpy_s(task->tag, sizeData, data);

	std::cout << "Date (DD MM YYYY): ";
	std::cin >> task->date.day >> task->date.month >> task->date.year;

	std::cout << "Time (HH MM): ";
	std::cin >> task->time.hours >> task->time.minutes;

	size++;
}

void TaskManager::DeleteTask()
{
	int number;
	std::cout << "Number: ";
	std::cin >> number;

	int index = number - 1;

	for (int i = index; i < size - 1; i++)
	{
		tasks[i] = tasks[i + 1];
	}

	size--;
}

void TaskManager::EditTask()
{
	int number;
	std::cout << "Number: ";
	std::cin >> number;

	int index = number - 1;

	int field;
	std::cout << "(1-name,2-priority,3-desc,4-date,5-time,6-tag): ";
	std::cin >> field;

	const int N = 256;

	if (field == 1)
	{
		std::cin.ignore();
		std::cin.getline(tasks[index].name, N);
	}
	else if (field == 6)
	{
		std::cin.ignore();
		std::cin.getline(tasks[index].tag, N);
	}
}

void TaskManager::SortTask()
{
	int sorting;
	std::cout << "Possible options to sort tasks by:" << std::endl;
	std::cout << "1. Priority" << std::endl;
	std::cout << "2. Execution date" << std::endl;
	std::cout << "3. Execution time" << std::endl;
	std::cout << "Option: ";
	std::cin >> sorting;

	while (sorting < 1 || sorting > 3)
	{
		std::cout << "Please, enter a value from 1 to 3!" << std::endl;
		std::cout << "Option: ";
		std::cin >> sorting;
	}

	std::cout << "Sorting...\n";
	Sleep(1000);

	for (int i = 0; i < size - 1; i++)
	{
		for (int j = i + 1; j < size; j++)
		{
			bool swapFlag = false;

			if (sorting == 1)
			{
				if (tasks[i].priority > tasks[j].priority)
					swapFlag = true;
			}
			else if (sorting == 2)
			{
				if (tasks[i].date.year > tasks[j].date.year)
					swapFlag = true;
				else if (tasks[i].date.year == tasks[j].date.year)
				{
					if (tasks[i].date.month > tasks[j].date.month)
						swapFlag = true;
					else if (tasks[i].date.month == tasks[j].date.month)
					{
						if (tasks[i].date.day > tasks[j].date.day)
							swapFlag = true;
					}
				}
			}
			else if (sorting == 3)
			{
				if (tasks[i].time.hours > tasks[j].time.hours)
					swapFlag = true;
				else if (tasks[i].time.hours == tasks[j].time.hours)
				{
					if (tasks[i].time.minutes > tasks[j].time.minutes)
						swapFlag = true;
				}
			}

			if (swapFlag)
			{
				Task temp = tasks[i];
				tasks[i] = tasks[j];
				tasks[j] = temp;
			}
		}
	}

	for (int i = 0; i < size; i++)
	{
		std::cout << "- Task #" << i + 1 << ": " << std::endl;
		tasks[i].Show();
	}

	std::cout << "Tasks sorted successfully!" << std::endl;
}

void TaskManager::SearchTask()
{
	int search;
	std::cout << "Possible options to search tasks:" << std::endl;
	std::cout << "1. Name\n2. Priority\n3. Description\n4. Execution date\n5. Execution time\n";
	std::cout << "Search by: ";
	std::cin >> search;

	while (search < 1 || search > 5) 
	{
		std::cout << "Please, enter a value from 1 to 5!" << std::endl;
		std::cin >> search;
	}

	SearchStrategy* strategy = nullptr;
	const int N = 256;
	char buffer[N];

	switch (search) 
	{
	case 1:
		std::cin.ignore();
		std::cout << "Enter name: ";
		std::cin.getline(buffer, N);
		strategy = new NameSearch(buffer);
		break;
	case 2:
		int p;
		std::cout << "Enter priority: ";
		std::cin >> p;
		strategy = new PrioritySearch(p);
		break;
	case 3:
		std::cin.ignore();
		std::cout << "Enter description: ";
		std::cin.getline(buffer, N);
		strategy = new DescriptionSearch(buffer);
		break;
	case 4:
		int d, m, y;
		std::cout << "Enter date (DD MM YYYY): ";
		std::cin >> d >> m >> y;
		strategy = new DateSearch(d, m, y);
		break;
	case 5:
		int h, min;
		std::cout << "Enter time (HH MM): ";
		std::cin >> h >> min;
		strategy = new TimeSearch(h, min);
		break;
	}

	if (strategy != nullptr) {
		bool found = false;
		for (int i = 0; i < size; i++) 
		{
			if (strategy->matches(tasks[i])) 
			{
				std::cout << "- Task #" << i + 1 << ":\n";
				tasks[i].Show();
				found = true;
			}
		}
		if (!found) {
			std::cout << "Not found\n";
		}
		delete strategy;
	}
	std::cout << "Search completed\n";
}

void TaskManager::SaveToFile(const std::string& filename)
{
	std::ofstream outFile(filename);
	if (!outFile)
	{
		std::cout << "Error: Could not open file for saving!" << std::endl;
		return;
	}

	outFile << size << std::endl;

	for (int i = 0; i < size; i++)
	{
		outFile << tasks[i].name << std::endl;
		outFile << tasks[i].priority << std::endl;
		outFile << tasks[i].description << std::endl;
		outFile << tasks[i].tag << std::endl;
		outFile << tasks[i].date.day << " " << tasks[i].date.month << " " << tasks[i].date.year << std::endl;
		outFile << tasks[i].time.hours << " " << tasks[i].time.minutes << std::endl;
	}

	outFile.close();
	std::cout << "Data saved to " << filename << " successfully!" << std::endl;
}
