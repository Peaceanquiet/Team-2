#include "TaskItem.h"
#include<iostream>

void TaskItem::setDescription(const std::string& newDescription)
{
	if (newDescription.empty()) 
		throw std::invalid_argument("Description cannot be empty");
	taskDescription = newDescription;
}

void TaskItem::setDueDate(const std::string& date)
{
	if (date.empty() || date == "No Due Date") { 
		dueDate = "No Due Date";
		return;
	}

	if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
		throw std::invalid_argument("Date format must be YYYY-MM-DD");
	}

	dueDate = date;
}
void TaskItem::addCompletedStatus()
{
	isTaskCompleted = false;
}

void TaskItem::setPriorityLevel(int newPriorityLevel)
{
	if (newPriorityLevel < 1 || newPriorityLevel > 5)
		throw std::out_of_range("Priority must be 1-5");
	priorityLevel = newPriorityLevel;
}

int TaskItem::getPriorityLevel() const
{
	return priorityLevel;
}

void TaskItem::toggleComplete()
{
	isTaskCompleted = !isTaskCompleted; //cleaner, concise
}

const std::string& TaskItem::getDescription() const //
{
	return taskDescription;
}

const std::string& TaskItem::getDueDate() const
{
	return dueDate;
}

bool TaskItem::getCompleteStatus() const
{
	return isTaskCompleted;
}

std::string TaskItem::getTaskTags() const
{
	if (tagList.empty()) //capacity checks memory, not elements
	{
		return "No tags...";
	}
	else {
		std::string tags;
		for (const auto& tag : tagList) //avoid indexing errors
		{
			tags += tag + ", ";
		}
		if (!tags.empty()) {
			tags.erase(tags.size() - 2);
		}
		return tags;
	}
	
		
}

std::string TaskItem::addToTaskTagList(const std::string& tag)
{
	if (tag.empty()) {
		throw std::invalid_argument("Tag cannot be empty");
	}
	tagList.push_back(tag);
	return tag;
}