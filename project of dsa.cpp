#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;
struct Task
{
    int id;
    string name;
    int priority;
};

                                                          // Global Data Structures//
vector<Task> tasks;
queue<Task> taskQueue;
stack<Task> undoStack;

                                                           // Function to Add Task//
void addTask()
{
    Task t;

    cout << "\nEnter Task ID: ";
    cin >> t.id;

    cin.ignore();
    cout << "Enter Task Name: ";
    getline(cin, t.name);

    cout << "Enter Priority (1 = High, 2 = Medium, 3 = Low): ";
    cin >> t.priority;

    tasks.push_back(t);
    taskQueue.push(t);

    cout << "Task Added Successfully!\n";
}

                                                      // Function to Display Tasks//
void displayTasks()
{
    if (tasks.empty())
    {
        cout << "\nNo Tasks Available!\n";
        return;
    }

    cout << "\n--- Task List ---\n";

    for (int i = 0; i < tasks.size(); i++)
    {
        cout << "ID: " << tasks[i].id << endl;
        cout << "Name: " << tasks[i].name << endl;
        cout << "Priority: " << tasks[i].priority << endl;
        cout << "-------------------\n";
    }
}

                                                            // Bubble Sort for Priority//
void sortTasks()
{
    for (int i = 0; i < tasks.size() - 1; i++)
    {
        for (int j = 0; j < tasks.size() - i - 1; j++)
        {
            if (tasks[j].priority > tasks[j + 1].priority)
            {
                swap(tasks[j], tasks[j + 1]);
            }
        }
    }

    cout << "\nTasks Sorted By Priority!\n";
}

                                                               // Linear Search by ID//
void searchTask()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Task ID to Search: ";
    cin >> searchID;

    for (int i = 0; i < tasks.size(); i++)
    {
        if (tasks[i].id == searchID)
        {
            cout << "\nTask Found!\n";
            cout << "ID: " << tasks[i].id << endl;
            cout << "Name: " << tasks[i].name << endl;
            cout << "Priority: " << tasks[i].priority << endl;

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Task Not Found!\n";
    }
}

                                                                // Execute Tasks using Queue//
void executeTask()
{
    if (taskQueue.empty())
    {
        cout << "\nNo Tasks to Execute!\n";
        return;
    }

    Task completed = taskQueue.front();
    taskQueue.pop();

    undoStack.push(completed);

    cout << "\nExecuting Task...\n";
    cout << "Task Name: " << completed.name << endl;
}

                                                           // Undo Last Executed Task using Stack//
void undoTask()
{
    if (undoStack.empty())
    {
        cout << "\nNothing to Undo!\n";
        return;
    }

    Task undone = undoStack.top();
    undoStack.pop();

    taskQueue.push(undone);

    cout << "\nUndo Successful!\n";
    cout << "Task Returned: " << undone.name << endl;
}

                                                                     // Main Function//
int main()
{
    int choice;

    do
    {
        cout << "\n====== TASK MANAGEMENT SYSTEM ======\n";
        cout << "1. Add Task\n";
        cout << "2. Display Tasks\n";
        cout << "3. Sort Tasks By Priority\n";
        cout << "4. Search Task\n";
        cout << "5. Execute Task\n";
        cout << "6. Undo Task\n";
        cout << "7. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addTask();
            break;

        case 2:
            displayTasks();
            break;

        case 3:
            sortTasks();
            break;

        case 4:
            searchTask();
            break;

        case 5:
            executeTask();
            break;

        case 6:
            undoTask();
            break;

        case 7:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}