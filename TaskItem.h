#pragma once
#include<string>
#include<vector>
#include<stdexcept>

/*
* type ---- variable
* string -- taskDescription
* bool ---- isTaskCompleted
* string -- taskTag
*/
class TaskItem
{
private:

	//Task Description
	std::string taskDescription;
	std::string dueDate = "No Due Date";//in-class initializers
	bool isTaskCompleted = false;
	int priorityLevel = 1;

	std::vector <std::string> tagList = {};

public:
	TaskItem() = default;//default constructor

	explicit TaskItem(const std::string& newDescription) : taskDescription(newDescription) {}

	TaskItem(const std::string& newDescription, const std::string& newDueDate)
		: taskDescription(newDescription), dueDate(newDueDate) {}

	TaskItem(const std::string& newDescription, const std::string& newDueDate, int newPriorityLevel)
		: taskDescription(newDescription), dueDate(newDueDate), priorityLevel(newPriorityLevel) {}
	//set description
	void setDescription(const std::string& newDescription);
	
	// Set Due Date
	void setDueDate(const std::string& date);
	
	// Add Completed Status
	void addCompletedStatus();
	
	// Set priority Level
	void setPriorityLevel(int newPriorityLevel);

	// Get Priority Level
	int getPriorityLevel() const;

	//toggle task complete
	void toggleComplete();

	//get task description
	const std::string& getDescription() const;//Reference instead of pointer
	//Get Due Date
	const std::string& getDueDate() const;//Reference instead of pointer
	
	//Get Completed Status
	bool getCompleteStatus() const;

	//get Task Tag
	std::string getTaskTags() const;

	//add to tag list
	std::string addToTaskTagList(const std::string& tag);

};

