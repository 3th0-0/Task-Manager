#include "core/task_manager.h"
#include <vector>
#include <string>
#include <iostream>

int main()
{
    bool running = true;
    int choice = 0;
    std::vector<Task> tasks_list;
    std::cout << "\n------------------------------------------------------\n" << std::endl;
    std::cout << "Que souhaitez-vous faire :\n- Ajouter une tache [1]\n"
    << "- Afficher la liste des taches [2]\n- Supprimer une tache [3]\n" <<
    "- Finir une tache [4]\n- Reprendre une tache [5]\n- Trier [6]\n- Sortir [7]\n" << std::endl;
    
    loadTasksJSON(tasks_list);

    while(running)
    {
        std::cout << "\n------------------------------------------------------\n" << std::endl;
        std::cout << "=> ";
        choice = 0;
        std::cin >> choice;
        std::cin.ignore();

        switch (choice)
        {
        case 1:
            addTask(tasks_list);
            break;

        case 2:
            showTask(tasks_list);
            break;

        case 3:
            deleteTask(tasks_list);
            break;

        case 4:
            markTaskDone(tasks_list);
            break;

        case 5:
            markTaskUndone(tasks_list);
            break;

        case 6:
            sort(tasks_list);
            break;

        case 7:
            running = false;
            break;
        
        default:
            running = false;
            break;
        }
    }

    saveTasksJSON(tasks_list);

    return 0;
}