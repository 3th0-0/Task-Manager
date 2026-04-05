#ifndef __TASK_MANAGER_H__
#define __TASK_MANAGER_H__

#include <vector>
#include <string>
#include <chrono>
#include <iostream>
#include <algorithm>
#include "json.hpp"

struct Task
{
    std::string task_name;
    bool done = false;
    std::time_t created_at;
};


void addTask(std::vector<Task>&);
void showTask(const std::vector<Task>&);
void deleteTask(std::vector<Task>&);

void markTaskDone(std::vector<Task>&);
void markTaskUndone(std::vector<Task>&);

void saveTasksJSON(const std::vector<Task>&);
void loadTasksJSON(std::vector<Task>&);

bool compareByNameASC(const Task, const Task);
bool compareByStatusASC(const Task, const Task);
bool compareByDateASC(const Task, const Task);

bool compareByNameDESC(const Task, const Task);
bool compareByStatusDESC(const Task, const Task);
bool compareByDateDESC(const Task, const Task);
void sort(std::vector<Task>&);

#endif