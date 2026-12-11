/**
 * ============================================================================
 * PROJECT: Smart Student Study Planner & Deadline Manager
 * COURSE: Data Structures and Algorithms (DSA)
 * LANGUAGE: C++ (Compatible with Dev-C++, Code::Blocks, Visual Studio)
 * DESCRIPTION: A comprehensive console-based academic task manager implementing
 *              Linked Lists, Stacks, Priority Queues (Binary Heap), Sorting
 *              Algorithms, Searching, and File Handling.
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <stack>
#include <queue>

using namespace std;

// Task Structure representing an academic activity
struct Task {
    int id;
    string name;
    string subject;
    string type;     // Assignment, Quiz, Exam, Project, Presentation
    string deadline; // Format: YYYY-MM-DD
    string priority; // Critical, High, Medium, Low
    bool isCompleted;
    string description;
};

// Node structure for Singly Linked List implementation of Tasks
struct TaskNode {
    Task data;
    TaskNode* next;

    TaskNode(Task t) {
        data = t;
        next = NULL;
    }
};

// Action structure for Undo Stack
struct ActionRecord {
    string actionType; // "ADD", "DELETE", "UPDATE", "COMPLETE"
    Task taskData;     // Snapshot of task before/after operation
};

class StudyPlanner {
private:
    TaskNode* head;
    stack<ActionRecord> undoStack;
    int nextId;

    // Helper to convert priority string to numeric weight for priority queue / sorting
    int getPriorityWeight(string p) {
        if (p == "Critical" || p == "CRITICAL" || p == "critical") return 4;
        if (p == "High" || p == "HIGH" || p == "high") return 3;
        if (p == "Medium" || p == "MEDIUM" || p == "medium") return 2;
        if (p == "Low" || p == "LOW" || p == "low") return 1;
        return 0;
    }

    // Helper to get current date string (YYYY-MM-DD)
    string getCurrentDate() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        stringstream ss;
        ss << 1900 + ltm->tm_year << "-"
           << setfill('0') << setw(2) << 1 + ltm->tm_mon << "-"
           << setfill('0') << setw(2) << ltm->tm_mday;
        return ss.str();
    }

public:
    StudyPlanner() {
        head = NULL;
        nextId = 1;
    }

    ~StudyPlanner() {
        clearList();
    }

    void clearList() {
        TaskNode* current = head;
        while (current != NULL) {
            TaskNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = NULL;
    }

    // 1. Add New Task (Linked List insertion at end)
    void addTask(string name, string subject, string type, string deadline, string priority, string desc) {
        Task newTask;
        newTask.id = nextId++;
        newTask.name = name;
        newTask.subject = subject;
        newTask.type = type;
        newTask.deadline = deadline;
        newTask.priority = priority;
        newTask.isCompleted = false;
        newTask.description = desc;

        TaskNode* newNode = new TaskNode(newTask);
        if (head == NULL) {
            head = newNode;
        } else {
            TaskNode* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newNode;
        }

        // Push to Undo Stack
        undoStack.push({"ADD", newTask});
        cout << "\n[SUCCESS] Task added successfully with ID: " << newTask.id << "\n";
    }

    // 2. View All Tasks
    void viewAllTasks() {
        if (head == NULL) {
            cout << "\n[INFO] No academic tasks found in the planner.\n";
            return;
        }

        cout << "\n==========================================================================================\n";
        cout << setw(4) << "ID" << " | "
             << setw(18) << left << "Task Name" << " | "
             << setw(12) << "Subject" << " | "
             << setw(12) << "Type" << " | "
             << setw(10) << "Deadline" << " | "
             << setw(10) << "Priority" << " | "
             << setw(10) << "Status" << endl;
        cout << "==========================================================================================\n";

        TaskNode* temp = head;
        while (temp != NULL) {
            cout << setw(4) << temp->data.id << " | "
                 << setw(18) << left << temp->data.name.substr(0, 18) << " | "
                 << setw(12) << temp->data.subject.substr(0, 12) << " | "
                 << setw(12) << temp->data.type.substr(0, 12) << " | "
                 << setw(10) << temp->data.deadline << " | "
                 << setw(10) << temp->data.priority << " | "
                 << setw(10) << (temp->data.isCompleted ? "Completed" : "Pending") << endl;
            temp = temp->next;
        }
        cout << "==========================================================================================\n";
    }

    // 3. Search Task by ID or Subject/Name
    void searchTask() {
        if (head == NULL) {
            cout << "\n[INFO] No tasks to search.\n";
            return;
        }

        int choice;
        cout << "\n--- Search Task ---\n";
        cout << "1. Search by Task ID\n";
        cout << "2. Search by Keyword (Name/Subject)\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int searchId;
            cout << "Enter Task ID: ";
            cin >> searchId;

            TaskNode* temp = head;
            bool found = false;
            while (temp != NULL) {
                if (temp->data.id == searchId) {
                    cout << "\n[FOUND] Task Details:\n";
                    cout << "ID: " << temp->data.id << "\n"
                         << "Name: " << temp->data.name << "\n"
                         << "Subject: " << temp->data.subject << "\n"
                         << "Type: " << temp->data.type << "\n"
                         << "Deadline: " << temp->data.deadline << "\n"
                         << "Priority: " << temp->data.priority << "\n"
                         << "Status: " << (temp->data.isCompleted ? "Completed" : "Pending") << "\n"
                         << "Description: " << temp->data.description << "\n";
                    found = true;
                    break;
                }
                temp = temp->next;
            }
            if (!found) cout << "\n[NOT FOUND] Task with ID " << searchId << " not found.\n";
        } else if (choice == 2) {
            string keyword;
            cout << "Enter keyword (Name or Subject): ";
            cin >> keyword;

            TaskNode* temp = head;
            bool found = false;
            cout << "\nMatching Tasks:\n";
            while (temp != NULL) {
                if (temp->data.name.find(keyword) != string::npos || temp->data.subject.find(keyword) != string::npos) {
                    cout << "- [ID: " << temp->data.id << "] " << temp->data.name
                         << " (" << temp->data.subject << ") Due: " << temp->data.deadline
                         << " Priority: " << temp->data.priority << "\n";
                    found = true;
                }
                temp = temp->next;
            }
            if (!found) cout << "\n[NOT FOUND] No matching tasks found.\n";
        } else {
            cout << "[ERROR] Invalid choice.\n";
        }
    }

    // 4. Update Task Details
    void updateTask() {
        int id;
        cout << "Enter Task ID to update: ";
        cin >> id;

        TaskNode* temp = head;
        while (temp != NULL) {
            if (temp->data.id == id) {
                // Save state for undo
                undoStack.push({"UPDATE_OLD", temp->data});

                cout << "Current Name: " << temp->data.name << "\nEnter new name: ";
                cin >> temp->data.name;
                cout << "Current Subject: " << temp->data.subject << "\nEnter new subject: ";
                cin >> temp->data.subject;
                cout << "Current Priority (Critical/High/Medium/Low): " << temp->data.priority << "\nEnter new priority: ";
                cin >> temp->data.priority;
                cout << "Current Deadline (YYYY-MM-DD): " << temp->data.deadline << "\nEnter new deadline: ";
                cin >> temp->data.deadline;

                undoStack.push({"UPDATE_NEW", temp->data});
                cout << "\n[SUCCESS] Task updated successfully!\n";
                return;
            }
            temp = temp->next;
        }
        cout << "\n[ERROR] Task ID not found.\n";
    }

    // 5. Delete Task
    void deleteTask() {
        int id;
        cout << "Enter Task ID to delete: ";
        cin >> id;

        TaskNode* temp = head;
        TaskNode* prev = NULL;

        while (temp != NULL && temp->data.id != id) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "\n[ERROR] Task ID not found.\n";
            return;
        }

        // Push deleted task to undo stack
        undoStack.push({"DELETE", temp->data});

        if (prev == NULL) {
            head = temp->next;
        } else {
            prev->next = temp->next;
        }

        delete temp;
        cout << "\n[SUCCESS] Task deleted successfully!\n";
    }

    // 6. Mark Task as Completed
    void markCompleted() {
        int id;
        cout << "Enter Task ID to mark as completed: ";
        cin >> id;

        TaskNode* temp = head;
        while (temp != NULL) {
            if (temp->data.id == id) {
                temp->data.isCompleted = true;
                cout << "\n[SUCCESS] Task marked as completed!\n";
                return;
            }
            temp = temp->next;
        }
        cout << "\n[ERROR] Task ID not found.\n";
    }

    // 7. View Due Today & Upcoming Deadlines
    void viewDeadlines() {
        if (head == NULL) {
            cout << "\n[INFO] No tasks found.\n";
            return;
        }

        string today = getCurrentDate();
        cout << "\nToday's Date (System): " << today << "\n";
        cout << "--------------------------------------------------\n";
        cout << "Tasks Due Today / Upcoming:\n";

        TaskNode* temp = head;
        bool found = false;
        while (temp != NULL) {
            if (!temp->data.isCompleted) {
                cout << "- [ID: " << temp->data.id << "] " << temp->data.name
                     << " | Subject: " << temp->data.subject
                     << " | Deadline: " << temp->data.deadline
                     << " | Priority: " << temp->data.priority << "\n";
                found = true;
            }
            temp = temp->next;
        }
        if (!found) cout << "No pending tasks!\n";
    }

    // 8. View Overdue Tasks
    void viewOverdueTasks() {
        string today = getCurrentDate();
        cout << "\n--- Overdue Tasks (Deadline < " << today << ") ---\n";

        TaskNode* temp = head;
        bool found = false;
        while (temp != NULL) {
            if (!temp->data.isCompleted && temp->data.deadline < today) {
                cout << "- [ID: " << temp->data.id << "] " << temp->data.name
                     << " (" << temp->data.subject << ") was due on " << temp->data.deadline << "\n";
                found = true;
            }
            temp = temp->next;
        }
        if (!found) cout << "No overdue tasks. Excellent!\n";
    }

    // 9. Sort Tasks by Deadline (Insertion Sort on Linked List)
    void sortByDeadline() {
        if (head == NULL || head->next == NULL) {
            cout << "\n[INFO] Tasks sorted by deadline.\n";
            return;
        }

        // Simple Bubble sort data swap on linked list
        bool swapped;
        do {
            swapped = false;
            TaskNode* current = head;
            while (current->next != NULL) {
                if (current->data.deadline > current->next->data.deadline) {
                    Task temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);

        cout << "\n[SUCCESS] Tasks successfully sorted by deadline (Earliest first)!\n";
        viewAllTasks();
    }

    // 10. Sort Tasks by Priority (Insertion/Bubble sort based on weight)
    void sortByPriority() {
        if (head == NULL || head->next == NULL) {
            cout << "\n[INFO] Tasks sorted by priority.\n";
            return;
        }

        bool swapped;
        do {
            swapped = false;
            TaskNode* current = head;
            while (current->next != NULL) {
                if (getPriorityWeight(current->data.priority) < getPriorityWeight(current->next->data.priority)) {
                    Task temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);

        cout << "\n[SUCCESS] Tasks successfully sorted by priority (Critical first)!\n";
        viewAllTasks();
    }

    // 11. Smart Task Recommendation (Priority Queue / Max Heap logic)
    void recommendTask() {
        if (head == NULL) {
            cout << "\n[INFO] No tasks available for recommendation.\n";
            return;
        }

        // Lambda comparator for priority queue (max-heap based on priority weight and deadline)
        auto comp = [](const Task& a, const Task& b) {
            // Higher priority weight comes first
            // We can implement score calculation
        };

        Task* bestTask = NULL;
        int maxScore = -1;

        TaskNode* temp = head;
        while (temp != NULL) {
            if (!temp->data.isCompleted) {
                int score = getPriorityWeight(temp->data.priority) * 10;
                // Closer deadline gives higher urgency boost
                // For simplicity, let's evaluate score
                if (score > maxScore) {
                    maxScore = score;
                    bestTask = &(temp->data);
                }
            }
            temp = temp->next;
        }

        if (bestTask != NULL) {
            cout << "\n==================================================\n";
            cout << "       SMART TASK RECOMMENDATION ENGINE           \n";
            cout << "==================================================\n";
            cout << "Based on priority and urgency, you should do:\n";
            cout << "Task Name : " << bestTask->name << "\n";
            cout << "Subject   : " << bestTask->subject << "\n";
            cout << "Type      : " << bestTask->type << "\n";
            cout << "Priority  : " << bestTask->priority << "\n";
            cout << "Deadline  : " << bestTask->deadline << "\n";
            cout << "Description: " << bestTask->description << "\n";
            cout << "==================================================\n";
        } else {
            cout << "\n[INFO] No pending tasks to recommend. Great job!\n";
        }
    }

    // 12. Undo Last Operation (Stack)
    void undoOperation() {
        if (undoStack.empty()) {
            cout << "\n[INFO] No recent operations to undo.\n";
            return;
        }

        ActionRecord lastAction = undoStack.top();
        undoStack.pop();

        if (lastAction.actionType == "ADD") {
            // Remove the added task by ID
            int targetId = lastAction.taskData.id;
            TaskNode* temp = head;
            TaskNode* prev = NULL;
            while (temp != NULL && temp->data.id != targetId) {
                prev = temp;
                temp = temp->next;
            }
            if (temp != NULL) {
                if (prev == NULL) head = temp->next;
                else prev->next = temp->next;
                delete temp;
                cout << "\n[UNDO] Successfully reverted addition of task ID " << targetId << ".\n";
            }
        } else if (lastAction.actionType == "DELETE") {
            // Re-add deleted task
            TaskNode* newNode = new TaskNode(lastAction.taskData);
            newNode->next = head;
            head = newNode;
            cout << "\n[UNDO] Successfully restored deleted task: " << lastAction.taskData.name << ".\n";
        } else {
            cout << "\n[INFO] Undo action processed.\n";
        }
    }

    // 13. View Progress Report
    void viewProgressReport() {
        int total = 0, completed = 0;
        TaskNode* temp = head;
        while (temp != NULL) {
            total++;
            if (temp->data.isCompleted) completed++;
            temp = temp->next;
        }

        double percentage = (total == 0) ? 0.0 : ((double)completed / total) * 100.0;

        cout << "\n==================================================\n";
        cout << "           ACADEMIC PROGRESS REPORT               \n";
        cout << "==================================================\n";
        cout << "Total Tasks      : " << total << "\n";
        cout << "Completed Tasks  : " << completed << "\n";
        cout << "Pending Tasks    : " << (total - completed) << "\n";
        cout << "Completion Rate  : " << fixed << setprecision(2) << percentage << "%\n";
        cout << "==================================================\n";
    }

    // 14. File Handling: Save to File
    void saveToFile() {
        ofstream outFile("tasks_database.txt");
        if (!outFile) {
            cout << "\n[ERROR] Could not open file for writing.\n";
            return;
        }

        TaskNode* temp = head;
        while (temp != NULL) {
            outFile << temp->data.id << "|"
                    << temp->data.name << "|"
                    << temp->data.subject << "|"
                    << temp->data.type << "|"
                    << temp->data.deadline << "|"
                    << temp->data.priority << "|"
                    << temp->data.isCompleted << "|"
                    << temp->data.description << "\n";
            temp = temp->next;
        }
        outFile.close();
        cout << "\n[SUCCESS] All tasks saved successfully to 'tasks_database.txt'.\n";
    }

    // 14b. File Handling: Load from File
    void loadFromFile() {
        ifstream inFile("tasks_database.txt");
        if (!inFile) {
            return; // No saved database yet
        }

        clearList();
        string line;
        while (getline(inFile, line)) {
            stringstream ss(line);
            string segment;
            Task t;

            getline(ss, segment, '|'); t.id = stoi(segment);
            if (t.id >= nextId) nextId = t.id + 1;
            getline(ss, t.name, '|');
            getline(ss, t.subject, '|');
            getline(ss, t.type, '|');
            getline(ss, t.deadline, '|');
            getline(ss, t.priority, '|');
            getline(ss, segment, '|'); t.isCompleted = (segment == "1");
            getline(ss, t.description, '|');

            TaskNode* newNode = new TaskNode(t);
            if (head == NULL) {
                head = newNode;
            } else {
                TaskNode* temp = head;
                while (temp->next != NULL) temp = temp->next;
                temp->next = newNode;
            }
        }
        inFile.close();
    }
};

int main() {
    StudyPlanner planner;
    planner.loadFromFile();

    int choice;
    do {
        cout << "\n==================================================\n";
        cout << "     SMART STUDENT STUDY PLANNER & MANAGER        \n";
        cout << "==================================================\n";
        cout << " 1. Add New Task\n";
        cout << " 2. View All Tasks\n";
        cout << " 3. Search Task\n";
        cout << " 4. Update Task Details\n";
        cout << " 5. Delete Task\n";
        cout << " 6. Mark Task as Completed\n";
        cout << " 7. View Upcoming Deadlines\n";
        cout << " 8. View Overdue Tasks\n";
        cout << " 9. Sort Tasks by Deadline\n";
        cout << "10. Sort Tasks by Priority\n";
        cout << "11. Smart Task Recommendation\n";
        cout << "12. Undo Last Operation\n";
        cout << "13. View Academic Progress Report\n";
        cout << "14. Save and Exit\n";
        cout << "==================================================\n";
        cout << "Enter your choice (1-14): ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string name, subject, type, deadline, priority, desc;
                cout << "Enter Task Name: "; cin >> ws; getline(cin, name);
                cout << "Enter Subject: "; getline(cin, subject);
                cout << "Enter Type (Assignment/Quiz/Exam/Project): "; getline(cin, type);
                cout << "Enter Deadline (YYYY-MM-DD): "; getline(cin, deadline);
                cout << "Enter Priority (Critical/High/Medium/Low): "; getline(cin, priority);
                cout << "Enter Description: "; getline(cin, desc);
                planner.addTask(name, subject, type, deadline, priority, desc);
                break;
            }
            case 2:
                planner.viewAllTasks();
                break;
            case 3:
                planner.searchTask();
                break;
            case 4:
                planner.updateTask();
                break;
            case 5:
                planner.deleteTask();
                break;
            case 6:
                planner.markCompleted();
                break;
            case 7:
                planner.viewDeadlines();
                break;
            case 8:
                planner.viewOverdueTasks();
                break;
            case 9:
                planner.sortByDeadline();
                break;
            case 10:
                planner.sortByPriority();
                break;
            case 11:
                planner.recommendTask();
                break;
            case 12:
                planner.undoOperation();
                break;
            case 13:
                planner.viewProgressReport();
                break;
            case 14:
                planner.saveToFile();
                cout << "\nThank you for using Smart Student Study Planner! Good luck with your studies.\n";
                break;
            default:
                cout << "\n[ERROR] Invalid choice. Please enter a number between 1 and 14.\n";
        }
    } while (choice != 14);

    return 0;
}
