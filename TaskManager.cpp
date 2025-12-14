#include "TaskManager.h"

void TaskManager::removeTask()
{
	if (taskList.empty()) {
		std::cout << "No tasks to remove.\n";
		system("pause");
		return;
	}
	else {
		// Display tasks first
		for (size_t i = 0; i < taskList.size(); ++i) {
			std::cout << i + 1 << ". " << taskList[i]->getDescription() << "\n";
		}

		std::cout << "Enter the number of the task to remove: ";
		size_t index;
		std::cin >> index;
		std::cin.ignore();

		if (index < 1 || index > taskList.size()) {
			std::cout << "Invalid task number.\n";
		}
		else {
			//delete no longer needed
			// Remove from taskList
			taskList.erase(taskList.begin() + (index - 1));
			std::cout << "Task removed.\n";
		}

		system("pause");
	}
}

int TaskManager::getOption()
{
	int getOption;
	std::cin >> getOption;
	std::cin.clear();
	std::cin.ignore();
	return getOption;
}

void TaskManager::displayOption()
{
	std::cout << "Choose an option.\n";
	std::cout << "(1) Add a task\n";
	std::cout << "(2) Toggle task complete\n";
	std::cout << "(3) Add tag to task\n";
	std::cout << "(4) Set task priority\n";
	std::cout << "(5) Delete a task\n";
	std::cout << "(6) View tasks\n";
	std::cout << "(7) Exit\n";
}

void TaskManager::addTaskToList()
{
	std::string newTaskDescription;
	while (true) {
		std::cout << "Enter task description: ";
		std::getline(std::cin, newTaskDescription);

		if (!newTaskDescription.empty()) break;
		std::cout << "Empty description, try again.\n";
	}

	auto getValidDateFromUser = []() -> std::string {
		std::string date;
		while (true) {
			std::cout << "Enter due date (YYYY-MM-DD) or press Enter to skip: ";
			std::getline(std::cin, date);

			if (date.empty()) {
				return "No Due Date"; 
			}

			try {
				TaskItem temp;
				temp.setDueDate(date); 
				return date;          
			}
			catch (const std::invalid_argument&) {
				std::cout << "Invalid Format.\n";
			}
		}
		};

	std::string newDueDate = getValidDateFromUser();

	TaskItem* newTask = new TaskItem(newTaskDescription);

	newTask->setDueDate(newDueDate);

	newTask->addCompletedStatus();
	taskList.push_back(newTask);

	
}
void TaskManager::toggleTask()
{
	
	if (taskList.size() == 0)
	{
		std::cout << "No tasks to complete...\n";
		system("pause");
	}
	else 
	{
		int taskNum;
		for (size_t i = 0; i < taskList.size(); ++i)
		{
			std::cout << i + 1 << ". " << taskList[i]->getDescription() << "\n";
			std::cout << std::boolalpha << i + 1 << ". " << "Completion: " << taskList[i]->getCompleteStatus() << "\n\n";
		}
		std::cout << "Enter a task number to complete it: ";
		std::cin >> taskNum;

		if (taskNum < 0 || taskNum > taskList.size())
		{
			std::cout << "Not within range of tasks...\n";
			system("pause");
		}
		else
		{
			for (int i = 0; i < taskList.size(); i++)
			{
				if (taskNum - 1 == i)
				{
					taskList[i]->toggleComplete();
				}
			}
		}
	}
}

void TaskManager::viewTaskList()
{
	if (taskList.empty()) {
		std::cout << "No tasks.\n";
		return;
	}
	for (int i = 0; i < taskList.size(); i++)
	{
		std::cout << "=======================================================================================\n";
		std::cout << "Task [" << i + 1 << "]" << std::endl;
		std::cout << "Description: " << taskList[i]->getDescription() << std::endl;
		std::cout << "Due Date: " << taskList[i]->getDueDate() << std::endl;
		std::cout << "Completion status: " << std::boolalpha << taskList[i]->getCompleteStatus() << std::endl;
		std::cout << "tags: " << taskList[i]->getTaskTags() << std::endl;
		std::cout << "Priority Level [" << taskList[i]->getPriorityLevel() << "]" << std::endl;
		std::cout << "=======================================================================================\n\n";
	}
}

void TaskManager::addTag() {
	if (taskList.empty()) {
		std::cout << "No tasks to add to." << std::endl;
		system("pause");
		return;
	}

	for (size_t i = 0; i < taskList.size(); ++i) { 	// Display tasks first
		std::cout << i + 1 << ". " << taskList[i]->getDescription() << "\n";
		std::cout << "Tags: [" << taskList[i]->getTaskTags() << "]\n\n";
	}

	int taskNum = 0;
	do { //Replaced with do/while loop for error handling when a task number is entered that's out of scope
		std::cout << "Enter a task number to add a tag to: ";
		std::cin >> taskNum;

		if (std::cin.fail() || taskNum < 1 || taskNum > static_cast<int>(taskList.size())) {
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			std::cout << "Invalid input, try again.\n";
			taskNum = 0;
		}
	} while (taskNum < 1 || taskNum > static_cast<int>(taskList.size()));

	std::cin.ignore(1000, '\n'); // clear leftover newline

	std::string newTag;
	do {
		std::cout << "Enter a tag for task [" << taskNum << "]: ";
		std::getline(std::cin, newTag);

		// Reject empty or whitespace-only tags
		if (newTag.empty() || newTag.find_first_not_of(" \t\n") == std::string::npos) {
			std::cout << "Tag cannot be empty. Try again.\n";
			newTag = "";
		}
	} while (newTag.empty());

	taskList[taskNum - 1]->addToTaskTagList(newTag);
}

void TaskManager::setPriority() {
	if (taskList.empty()) {
		std::cout << "No tasks available to set priority.\n";
		system("pause");
		return;
	}

	for (size_t i = 0; i < taskList.size(); ++i) {
		std::cout << i + 1 << ". " << taskList[i]->getDescription() << "\n";
		std::cout << "Current Priority: [" << taskList[i]->getPriorityLevel() << "]\n\n";
	}

	int taskNum = 0;
	do {//Replaced with do/while loop for error handling when a task number is entered that's out of scope
		std::cout << "Enter the task number to set priority: ";
		std::cin >> taskNum;

		if (std::cin.fail() || taskNum < 1 || taskNum > static_cast<int>(taskList.size())) {
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			std::cout << "Invalid input, try again.\n";
			taskNum = 0;
		}
	} while (taskNum < 1 || taskNum > static_cast<int>(taskList.size()));

	int priority = 0;
	do {
		std::cout << "Enter new priority level for task [" << taskNum << "]: ";
		std::cin >> priority;

		if (std::cin.fail() || priority < 1 || priority > 5) { // you can adjust min/max priority here
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			std::cout << "Invalid priority, try again.\n";
			priority = 0;
		}
	} while (priority < 1 || priority > 5);

	taskList[taskNum - 1]->setPriorityLevel(priority);
	system("pause");
}
