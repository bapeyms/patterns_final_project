#include <iostream>
#include <windows.h>
#include "TaskManager.h"

int main() {
    TaskManager manager;
    int choice = 0;

    while (true) {
        std::cout << "\n--- TASK MANAGER MENU ---" << std::endl;
        std::cout << "1. Add New Task" << std::endl;
        std::cout << "2. Delete Task" << std::endl;
        std::cout << "3. Edit Task" << std::endl;
        std::cout << "4. Sort Tasks" << std::endl;
        std::cout << "5. Search Tasks" << std::endl;
        std::cout << "6. Display All Tasks" << std::endl;
        std::cout << "7. Save To The File" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Select an option: ";

        if (!(std::cin >> choice)) 
        {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) 
        {
        case 1:
            manager.AddTask();
            break;
        case 2:
            if (manager.getSize() > 0) 
            {
                manager.DeleteTask();
            }
            else 
            {
                std::cout << "The list is empty. Nothing to delete" << std::endl;
            }
            break;
        case 3:
            if (manager.getSize() > 0) 
            {
                manager.EditTask();
            }
            else 
            {
                std::cout << "No tasks available to edit." << std::endl;
            }
            break;
        case 4:
            if (manager.getSize() > 0) 
            {
                manager.SortTask();
            }
            else 
            {
                std::cout << "No tasks to sort." << std::endl;
            }
            break;
        case 5:
            if (manager.getSize() > 0) 
            {
                manager.SearchTask();
            }
            else 
            {
                std::cout << "No tasks to search through." << std::endl;
            }
            break;
        case 6:
            if (manager.getSize() == 0) 
            {
                std::cout << "Your task list is currently empty." << std::endl;
            }
            else 
            {
                std::cout << "\n--- CURRENT TASKS ---" << std::endl;
                Task* list = manager.getTasks();
                for (int i = 0; i < manager.getSize(); i++) 
                {
                    std::cout << "Task #" << i + 1 << ":" << std::endl;
                    list[i].Show();
                    std::cout << "--------------------" << std::endl;
                }
            }
            break;
        case 7:
                manager.SaveToFile("tasks.txt");
				break;
        default:
            std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }

    std::cout << "Exiting program. Goodbye!" << std::endl;
    return 0;
}