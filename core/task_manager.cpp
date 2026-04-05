#include "task_manager.h"
#include <fstream>

void addTask(std::vector<Task>& tasks_list)
{
    std::string task_name;
    std::cout << "Nom de la tache : ";
    std::getline(std::cin, task_name);

    Task task;
    task.task_name = task_name;
    task.done = false;

    auto now = std::chrono::system_clock::now();
    task.created_at = std::chrono::system_clock::to_time_t(now);

    tasks_list.push_back(task);
    std::cout << "\nTache ajouter avec succes" << std::endl;
}

void showTask(const std::vector<Task>& tasks_list)
{
    if(tasks_list.size() == 0)
    {
        std::cout << "List vide"<< std::endl;
        return;
    }
    std::cout << "Liste des taches : " << std::endl;
    for(int i = 1; i <= tasks_list.size(); i++)
        if(tasks_list[i-1].done == false)
            std::cout << "(" << i << ") " << tasks_list[i-1].task_name << "[ ] " << std::ctime(&tasks_list[i-1].created_at) << std::endl;
        else
            std::cout << "(" << i << ") " << tasks_list[i-1].task_name << "[X] " << std::ctime(&tasks_list[i-1].created_at) << std::endl;
}

void deleteTask(std::vector<Task>& tasks_list)
{
    int task_number;
    std::cout << "Quel est le numéro de la tache que vous souhaitez supprimer : ";
    std::cin >> task_number;
    std::cin.ignore();

    if (task_number <= tasks_list.size() && task_number <=0)
    {
        std::cout << "Cette tache n'existe pas." << std::endl;
        return;
    }

    tasks_list.erase(tasks_list.begin() + task_number -1);
}

void markTaskDone(std::vector<Task>& tasks_list)
{
    int task_mark_done;
    std::cout << "\nQuel tache avez vous fini : ";
    std::cin >> task_mark_done;
    std::cin.ignore();
    tasks_list[task_mark_done -1].done = true;
    std::cout << "\nVous avez fini la tache : " << tasks_list[task_mark_done -1].task_name << std::endl;
}

void markTaskUndone(std::vector<Task>& tasks_list)
{
    int task_mark_done;
    std::cout << "\nQuel tache souhaitez vous reprendre : ";
    std::cin >> task_mark_done;
    std::cin.ignore();
    tasks_list[task_mark_done -1].done = false;
    std::cout << "\nVous reprenez la tache la tache : " << tasks_list[task_mark_done -1].task_name << std::endl;
}

void saveTasksJSON(const std::vector<Task>& tasks_list) {
    nlohmann::json j = nlohmann::json::array();

    for (const auto& task : tasks_list) {
        nlohmann::json jt;
        jt["task_name"] = task.task_name;
        jt["done"] = task.done;
        jt["created_at"] = task.created_at;

        j.push_back(jt);
    }

    std::ofstream file("ressources/tasks.json");
    file << j.dump(4);
    file.close();
}

void loadTasksJSON(std::vector<Task>& tasks_list) {
    std::ifstream file("ressources/tasks.json");

    if (!file) return;
    if (file.peek() == std::ifstream::traits_type::eof())
        return;

    nlohmann::json j;
    file >> j;

    for (const auto& jt : j) {
        Task task;
        task.task_name = jt["task_name"];
        task.done = jt["done"];
        task.created_at = jt["created_at"];

        tasks_list.push_back(task);
    }
    file.close();
}

/* ***************************************************************** */

bool compareByNameASC(const Task a, const Task b)
{
    return a.task_name < b.task_name;
}

bool compareByStatusASC(const Task a, const Task b)
{
    return a.done < b.done;
}

bool compareByDateASC(const Task a, const Task b)
{
    return a.created_at < b.created_at;
}

bool compareByNameDESC(const Task a, const Task b)
{
    return a.task_name > b.task_name;
}

bool compareByStatusDESC(const Task a, const Task b)
{
    return a.done > b.done;
}

bool compareByDateDESC(const Task a, const Task b)
{
    return a.created_at > b.created_at;
}

/* ***************************************************************** */

void sort(std::vector<Task> &tasks_list)
{
    std::cout << "\n------------------------------------------------------\n" << std::endl;
    std::cout << "Voulez vous trier par :\n- Nom [1]\n- Status [2]\n- Date [3]\n- Sortir[4]\n" << std::endl;
    std::cout << "\n------------------------------------------------------\n" << std::endl;
    std::cout << "=> ";

    int choice;
    std::cin >> choice;

    std::cout << "\n------------------------------------------------------\n" << std::endl;
    std::cout << "Voulez vous trier par ordre :\n- Croissant [1]\n- Decroissant [2]\n" << std::endl;
    std::cout << "\n------------------------------------------------------\n" << std::endl;
    std::cout << "=> ";

    int order;
    std::cin >> order;

    switch (choice)
    {
    case 1:
        if (order == 1)
            std::sort(tasks_list.begin(), tasks_list.end(), compareByNameASC);
        else if (order == 2)
            std::sort(tasks_list.begin(), tasks_list.end(), compareByNameDESC);
        else
            return;
        break;

    case 2:
        if (order == 1)
            std::sort(tasks_list.begin(), tasks_list.end(), compareByStatusASC);
        else if (order == 2)
            std::sort(tasks_list.begin(), tasks_list.end(), compareByStatusDESC);
        else
            return;
        break;

    case 3:
        if (order == 1)
            std::sort(tasks_list.begin(), tasks_list.end(), compareByDateASC);
        else if (order == 2)
            std::sort(tasks_list.begin(), tasks_list.end(), compareByDateDESC);
        else
            return;
        break;
    
    case 4:
        return;
    
    default:
        break;
    }

    std::cout << "\nTrie reussi" << std::endl;

    
}