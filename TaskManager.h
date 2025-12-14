#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<chrono>
#include"TaskItem.h"
#include<stdexcept>

class TaskManager
{
private:
	
	//list of tasks
	std::vector<TaskItem*> taskList = {};

public:
	// Add this inside the TaskManager class
	std::vector<TaskItem*>& getTaskList() { return taskList; }

	//add task to list
	void addTaskToList();

	//toggle a tasks completion status
	void toggleTask();

	//view tasks in list
	void viewTaskList();

	//add Tag to a task
	void addTag();

	//retrieve options choice
	static int getOption();

	//displays options menu
	static void displayOption();

	//removes task
	void removeTask();

	// SetPriority
	void setPriority();
};
