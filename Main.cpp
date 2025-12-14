#include"TaskManager.h"
#include"TaskItem.h"
#include<Windows.h>
#include<conio.h>

static void SetColor(int textColor, int bgColor)
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, static_cast<WORD>((bgColor << 4) | textColor));//implicit conversion to a destination type that cannot represent all values from the source type
}

int main()
{
	// 0-black
	// 1-Navy blue
	// 2-green
	// 3-teal
	// 4-red
	// 5-magenta
	// 6-yellow
	// 7-white
	// 8-grey
	// 9-blue
	// 10-bright green

	SetColor(0, 7);//parameter 1 is text, 2 is background;
	system("cls");
	TaskManager taskManager;
	while (true)
	{
		system("cls");
		std::cin.clear();
		TaskManager::displayOption(); //implies to the readers of your code that there’s an instance of the member per class instance.
	
		switch (TaskManager::getOption())
		{
		case 1:
			system("cls");
			taskManager.addTaskToList();
			system("cls");
			std::cout << "Task added...\n";	//<- "Press to continue..."
			system("pause");
			break;

		case 2:
			system("cls");
			taskManager.toggleTask();
			break;

		case 3:
			system("cls");
			taskManager.addTag();
			break;

		case 4:
			system("cls");
			taskManager.setPriority();
			break;

		case 5:
			system("cls");
			taskManager.removeTask(); // Removes Item
			break;
		
		case 6:
			system("cls");
			taskManager.viewTaskList();
			system("pause");
			break;
		case 7:
			system("cls");
			std::cout << "Exiting program...\n";
			return 0;

		default:
			system("cls");
			std::cout << "Not an Option.\n";
			system("pause");
			break;

		}
	}	//return never executes
}


