// ============================================================
//  To-Do List Manager
//  CSE 310 - Applied Programming (Module 1: C++)
//  Author: Moffat Katopola
// ============================================================
//  Demonstrates:
//  - Variables, expressions, conditionals, loops
//  - Functions and classes
//  - STL vector
//  - Reading from and writing to a file
// ============================================================

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

// ------------------------------------------------------------
// Task class
// ------------------------------------------------------------
class Task
{
private:
    string description;
    bool completed;

public:
    // Constructor: creates a task with a description and completion flag.
    Task(const string &desc, bool isCompleted = false)
    {
        description = desc;
        completed = isCompleted;
    }

    // Marks this task as completed.
    void markComplete()
    {
        completed = true;
    }

    // Returns true when this task is completed.
    bool isCompleted() const
    {
        return completed;
    }

    // Returns the task description.
    string getDescription() const
    {
        return description;
    }

    // Prints one task with its list number, status box, and description.
    void display(int index) const
    {
        cout << index << ". ";
        if (completed)
        {
            cout << "[X] ";
        }
        else
        {
            cout << "[ ] ";
        }
        cout << description << endl;
    }
};

// ------------------------------------------------------------
// Function declarations
// ------------------------------------------------------------
void showMenu();
void listTasks(const vector<Task> &tasks);
void addTask(vector<Task> &tasks);
void completeTask(vector<Task> &tasks);
void deleteTask(vector<Task> &tasks);
void saveTasks(const vector<Task> &tasks);
void loadTasks(vector<Task> &tasks);

// ------------------------------------------------------------
// Input and string helpers
// ------------------------------------------------------------

// Reads one integer from cin and discards the rest of the line.
// Returns false when the input is not a number.
bool readInt(int &value)
{
    int temp;
    if (!(cin >> temp))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    value = temp;
    return true;
}

// Removes leading and trailing whitespace from a string.
string trim(const string &text)
{
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos)
    {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Returns true when the filename ends in .txt (in any letter case).
bool hasTxtExtension(const string &filename)
{
    if (filename.size() < 4)
    {
        return false;
    }

    string extension = filename.substr(filename.size() - 4);
    for (char &c : extension)
    {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }

    return extension == ".txt";
}

// ------------------------------------------------------------
// Main function
// ------------------------------------------------------------
int main()
{
    vector<Task> tasks;
    int choice = 0;

    while (true)
    {
        showMenu();
        cout << "Enter your choice: ";

        // Protect against non-numeric input
        if (!readInt(choice))
        {
            cout << "Invalid input. Please enter a number.\n\n";
            continue;
        }

        if (choice == 1)
        {
            addTask(tasks);
        }
        else if (choice == 2)
        {
            loadTasks(tasks);
        }
        else if (choice == 3)
        {
            listTasks(tasks);
        }
        else if (choice == 4)
        {
            completeTask(tasks);
        }
        else if (choice == 5)
        {
            deleteTask(tasks);
        }
        else if (choice == 6)
        {
            saveTasks(tasks);
        }
        else if (choice == 7)
        {
            cout << "Goodbye!\n";
            break;
        }
        else
        {
            cout << "Invalid choice. Please try again.\n";
        }

        cout << endl;
    }

    return 0;
}

// ------------------------------------------------------------
// Menu items
// ------------------------------------------------------------
void showMenu()
{
    cout << "===== To-Do List Manager =====\n";
    cout << "1. Add Task\n";
    cout << "2. Load Tasks\n";
    cout << "3. List Tasks\n";
    cout << "4. Mark Task as Complete\n";
    cout << "5. Delete Task\n";
    cout << "6. Save Tasks to File\n";
    cout << "7. Exit\n";
}

// ------------------------------------------------------------
// Listing all tasks
// ------------------------------------------------------------
void listTasks(const vector<Task> &tasks)
{
    if (tasks.empty())
    {
        cout << "No tasks yet.\n";
        return;
    }

    cout << "\n----- Your Tasks -----\n";
    for (size_t i = 0; i < tasks.size(); i++)
    {
        tasks[i].display(i + 1);
    }
}

// ------------------------------------------------------------
// Adding a new task
// ------------------------------------------------------------
void addTask(vector<Task> &tasks)
{
    string description;
    cout << "Enter task description: ";
    getline(cin, description);
    description = trim(description);

    if (description.empty())
    {
        cout << "Task description cannot be empty.\n";
        return;
    }

    tasks.push_back(Task(description));
    cout << "Task added successfully!\n";
}

// ------------------------------------------------------------
// Marking a task as complete
// ------------------------------------------------------------
void completeTask(vector<Task> &tasks)
{
    if (tasks.empty())
    {
        cout << "No tasks to complete.\n";
        return;
    }

    listTasks(tasks);

    int index = 0;
    cout << "Enter the number of the task to mark as complete: ";
    if (!readInt(index))
    {
        cout << "Invalid input.\n";
        return;
    }

    if (index < 1 || index > static_cast<int>(tasks.size()))
    {
        cout << "Invalid task number.\n";
        return;
    }

    tasks[index - 1].markComplete();
    cout << "Task marked as complete!\n";
}

// ------------------------------------------------------------
// Deleting a task
// ------------------------------------------------------------
void deleteTask(vector<Task> &tasks)
{
    if (tasks.empty())
    {
        cout << "No tasks to delete.\n";
        return;
    }

    listTasks(tasks);

    int index = 0;
    cout << "Enter the number of the task to delete: ";
    if (!readInt(index))
    {
        cout << "Invalid input.\n";
        return;
    }

    if (index < 1 || index > static_cast<int>(tasks.size()))
    {
        cout << "Invalid task number.\n";
        return;
    }

    tasks.erase(tasks.begin() + (index - 1));
    cout << "Task deleted successfully!\n";
}

// ------------------------------------------------------------
// Saving tasks to a file
// Shows existing files and warns before overwriting
// ------------------------------------------------------------
void saveTasks(const vector<Task> &tasks)
{
    if (tasks.empty())
    {
        cout << "No tasks to save.\n";
        return;
    }

    // Collect existing .txt files so the user can see what is already saved
    vector<string> files;
    try
    {
        for (const auto &entry : fs::directory_iterator("."))
        {
            if (entry.is_regular_file())
            {
                string filename = entry.path().filename().string();
                if (filename.size() > 4 && hasTxtExtension(filename))
                {
                    files.push_back(filename);
                }
            }
        }
        sort(files.begin(), files.end());
    }
    catch (const fs::filesystem_error &)
    {
        cout << "Warning: Could not list the current directory.\n";
    }

    // Showing existing files
    if (!files.empty())
    {
        cout << "\n----- Existing Task Files -----\n";
        for (size_t i = 0; i < files.size(); i++)
        {
            cout << (i + 1) << ". " << files[i] << endl;
        }
        cout << endl;
    }

    // Asking for filename
    string filename;
    cout << "Enter filename: ";
    getline(cin, filename);
    filename = trim(filename);

    if (filename.empty())
    {
        cout << "Filename cannot be empty.\n";
        return;
    }

    // Do not create names like "tasks.txt.txt"
    if (!hasTxtExtension(filename))
    {
        filename += ".txt";
    }

    // Warning if file already exists
    if (fs::exists(filename))
    {
        string answer;
        cout << "File \"" << filename << "\" already exists. Overwrite? (y/n): ";
        getline(cin, answer);

        if (answer.empty() || (answer[0] != 'y' && answer[0] != 'Y'))
        {
            cout << "Save cancelled.\n";
            return;
        }
    }

    // Creating the file
    ofstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Could not create the file.\n";
        return;
    }

    for (size_t i = 0; i < tasks.size(); i++)
    {
        file << (tasks[i].isCompleted() ? "1" : "0") << " "
             << tasks[i].getDescription() << endl;
    }

    file.close();
    cout << "Tasks saved successfully to \"" << filename << "\".\n";
}

// ------------------------------------------------------------
// Loading tasks from a file
// Shows available .txt files and lets the user choose
// ------------------------------------------------------------
void loadTasks(vector<Task> &tasks)
{
    vector<string> files;

    // Collect all .txt files so the user can choose one
    try
    {
        for (const auto &entry : fs::directory_iterator("."))
        {
            if (entry.is_regular_file())
            {
                string filename = entry.path().filename().string();
                if (filename.size() > 4 && hasTxtExtension(filename))
                {
                    files.push_back(filename);
                }
            }
        }
        sort(files.begin(), files.end());
    }
    catch (const fs::filesystem_error &e)
    {
        cout << "Error reading the current directory: " << e.what() << "\n";
        return;
    }

    if (files.empty())
    {
        cout << "No saved task files found.\n";
        return;
    }

    // Show available files
    cout << "\n----- Available Task Files -----\n";
    for (size_t i = 0; i < files.size(); i++)
    {
        cout << (i + 1) << ". " << files[i] << endl;
    }

    // Ask user to choose
    int choice = 0;
    cout << "\nEnter the number of the file to load: ";
    if (!readInt(choice))
    {
        cout << "Invalid input.\n";
        return;
    }

    if (choice < 1 || choice > static_cast<int>(files.size()))
    {
        cout << "Invalid selection.\n";
        return;
    }

    string filename = files[choice - 1];

    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Could not open the file.\n";
        return;
    }

    // Parse into a temporary list so a bad file cannot erase the current tasks
    vector<Task> loadedTasks;
    int skippedLines = 0;
    string line;

    while (getline(file, line))
    {
        // Remove the carriage return left by Windows-formatted files
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (line.empty())
        {
            continue;
        }

        // Expected format: "0 description" or "1 description"
        if (line.size() < 3 ||
            (line[0] != '0' && line[0] != '1') ||
            !isspace(static_cast<unsigned char>(line[1])))
        {
            skippedLines++;
            continue;
        }

        bool isCompleted = (line[0] == '1');
        string description = trim(line.substr(2));

        if (description.empty())
        {
            skippedLines++;
            continue;
        }

        loadedTasks.push_back(Task(description, isCompleted));
    }

    file.close();

    if (loadedTasks.empty() && skippedLines > 0)
    {
        cout << "No valid tasks found in \"" << filename << "\". Current list unchanged.\n";
        return;
    }

    tasks = std::move(loadedTasks);

    cout << "Successfully loaded " << tasks.size() << " task(s) from \"" << filename << "\".";
    if (skippedLines > 0)
    {
        cout << " Skipped " << skippedLines << " invalid line(s).";
    }
    cout << "\n";
}
