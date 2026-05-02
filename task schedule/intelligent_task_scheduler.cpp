
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <sstream>   

using namespace std;

string intToStr(int n) {
    ostringstream oss;
    oss << n;
    return oss.str();
}


struct Task {
    string name;
    int    priority;  
    int    deadline;   
    int    duration;   
    bool   completed;

    Task(string n, int p, int d, int dur)
        : name(n), priority(p), deadline(d), duration(dur), completed(false) {}
};


vector<Task> taskList;


void flushInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


bool compareForSchedule(const Task& t1, const Task& t2) {
    if (t1.priority != t2.priority)
        return t1.priority > t2.priority;
    return t1.deadline < t2.deadline;
}


void addTask() {
    string name;
    int    priority = -1, deadline = -1, duration = -1;

    flushInput();   

    cout << "Enter task name: ";
    getline(cin, name);

    if (name.empty()) {
        cout << "[!] Task name cannot be empty.\n";
        return;
    }


    while (priority < 1 || priority > 10) {
        cout << "Enter priority (1 = lowest, 10 = highest): ";
        cin  >> priority;
        if (cin.fail() || priority < 1 || priority > 10) {
            cin.clear();
            flushInput();
            cout << "[!] Invalid. Priority must be 1 to 10.\n";
            priority = -1;
        }
    }


    while (deadline < 1 || deadline > 30) {
        cout << "Enter deadline (day number, 1-30): ";
        cin  >> deadline;
        if (cin.fail() || deadline < 1 || deadline > 30) {
            cin.clear();
            flushInput();
            cout << "[!] Invalid. Deadline must be 1 to 30.\n";
            deadline = -1;
        }
    }


    while (duration < 1 || duration > 24) {
        cout << "Enter estimated duration (hours, 1-24): ";
        cin  >> duration;
        if (cin.fail() || duration < 1 || duration > 24) {
            cin.clear();
            flushInput();
            cout << "[!] Invalid. Duration must be 1 to 24.\n";
            duration = -1;
        }
    }

    taskList.push_back(Task(name, priority, deadline, duration));
    cout << "[+] Task \"" << name << "\" added successfully!\n";
}


void scheduleTasks() {
    vector<Task> pending;

    for (int i = 0; i < (int)taskList.size(); i++) {
        if (!taskList[i].completed)
            pending.push_back(taskList[i]);
    }

    if (pending.empty()) {
        cout << "\n[!] No pending tasks to schedule.\n";
        return;
    }

    sort(pending.begin(), pending.end(), compareForSchedule);

    cout << "\n=== Intelligent Scheduled Task Order ===\n";
    cout << left
         << setw(6)  << "Order"
         << "| " << setw(26) << "Task Name"
         << "| " << setw(10) << "Priority"
         << "| " << setw(10) << "Deadline"
         << "| Duration\n";
    cout << string(65, '-') << "\n";

    for (int i = 0; i < (int)pending.size(); i++) {
        cout << left
             << "  " << setw(4) << (i + 1)
             << "| " << setw(26) << pending[i].name
             << "| " << setw(10) << pending[i].priority
             << "| Day "  << setw(6)  << pending[i].deadline
             << "| " << pending[i].duration << "h\n";
    }
}


void markCompleted() {
    if (taskList.empty()) {
        cout << "[!] No tasks available.\n";
        return;
    }

    string taskName;
    flushInput();
    cout << "Enter the exact task name to mark as completed: ";
    getline(cin, taskName);

   
    for (int i = 0; i < (int)taskList.size(); i++) {
        if (taskList[i].name == taskName) {
            if (taskList[i].completed) {
                cout << "[!] Task \"" << taskName << "\" is already completed.\n";
            } else {
                taskList[i].completed = true;
                cout << "[+] Task \"" << taskName << "\" marked as completed.\n";
            }
            return;
        }
    }

    cout << "[!] Task \"" << taskName << "\" not found.\n";
}



void removeCompleted() {
    int removedCount = 0;

    
    for (int i = (int)taskList.size() - 1; i >= 0; i--) {
        if (taskList[i].completed) {
            taskList.erase(taskList.begin() + i);
            removedCount++;
        }
    }

    cout << "[*] " << removedCount << " completed task(s) removed.\n";
}


void displayAll() {
    if (taskList.empty()) {
        cout << "[!] No tasks in the scheduler.\n";
        return;
    }

    cout << "\n=== Complete Task List ===\n";
    cout << left
         << setw(26) << "Name"
         << "| " << setw(10) << "Priority"
         << "| " << setw(10) << "Deadline"
         << "| " << setw(10) << "Duration"
         << "| Completed\n";
    cout << string(70, '-') << "\n";

    int pending = 0, done = 0;

    for (int i = 0; i < (int)taskList.size(); i++) {
        string durStr = intToStr(taskList[i].duration) + "h";  
        cout << left
             << setw(26) << taskList[i].name
             << "| " << setw(10) << taskList[i].priority
             << "| Day "  << setw(6)  << taskList[i].deadline
             << "| " << setw(10) << durStr
             << "| " << (taskList[i].completed ? "Yes" : "No") << "\n";

        if (taskList[i].completed) done++; else pending++;
    }

    cout << string(70, '-') << "\n";
    cout << "Total: " << taskList.size()
         << "  |  Pending: " << pending
         << "  |  Completed: " << done << "\n";
}


int main() {
    int choice;

    cout << "\n==========================================\n";
    cout << "   INTELLIGENT PERSONAL TASK SCHEDULER    \n";
    cout << "==========================================\n";

    while (true) {
        cout << "\n-------- MENU --------\n";
        cout << " 1. Add Task\n";
        cout << " 2. View Scheduled Order (Intelligent)\n";
        cout << " 3. Mark Task as Completed\n";
        cout << " 4. Remove Completed Tasks\n";
        cout << " 5. Display All Tasks\n";
        cout << " 6. Exit\n";
        cout << "----------------------\n";
        cout << "Enter choice: ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            flushInput();
            cout << "[!] Invalid input. Please enter a number (1-6).\n";
            continue;
        }

        switch (choice) {
            case 1: addTask();         break;
            case 2: scheduleTasks();   break;
            case 3: markCompleted();   break;
            case 4: removeCompleted(); break;
            case 5: displayAll();      break;
            case 6:
                cout << "\nExiting scheduler. Stay productive!\n";
                return 0;
            default:
                cout << "[!] Invalid choice. Please enter 1-6.\n";
        }
    }
}


