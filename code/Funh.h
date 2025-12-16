#include "historyStack.h"
#include <fstream>
#include <iomanip>
#include <ctime>
#include "globals.h"
#include<vector>
#ifndef FUNH_H
#define FUNH_H

using namespace std;

time_t convertToTimeT(int dd, int month, int hour, int minute) {
    tm t = {};
    t.tm_year = 2025 - 1900;  // fixed year
    t.tm_mon  = month - 1;
    t.tm_mday = dd;
    t.tm_hour = hour;
    t.tm_min  = minute;
    t.tm_sec  = 0;
    return mktime(&t);
}


// ------------- NODE CLASS -----------------
class Node {
public:
    int hour, minute, dd, month;
    string task, description, priority, categories;
    int userID;
    Node* next;
    Node* pre;

    Node(int hour, int minute, string task, string desc,
         string priority, int dd, int month, string categories)
    {
        this->hour = hour;
        this->minute = minute;
        this->task = task;
        this->description = desc;
        this->priority = priority;
        this->dd = dd;
        this->month = month;
        this->categories = categories;
        // this->owner= owner;
        next = pre = nullptr;
    }
};


// ------------ QUEUE CLASS -----------------
class Queue {
public:
    Node* front;
    Node* rear;
    int size;
    HistoryStack history;

    void showHistory(){
        history.displayHs();
    }
    Queue() {
        front = rear = nullptr;
        size = 0;
    }

    void appendTaskToCSV(Node* t) {
    string filename = "tasks.csv";
    bool needHeader = false;

    ifstream check(filename);
    if (!check.good()) {
        needHeader = true;   // file does not exist
    }
    check.close();

    ofstream file(filename, ios::app);

    if (needHeader) {
        file << "UserID,Task,Description,Priority,Day,Month,Hour,Minute,Category\n";
    }

    file << currentUserID << ","
         << t->task << ","
         << t->description << ","
         << t->priority << ","
         << t->dd << ","
         << t->month << ","
         << t->hour << ","
         << t->minute << ","
         << t->categories << "\n";

    file.close();
}


    void loadTaskFromCSV() {
        // Clear existing list
        Node* t = front;
        while (t != nullptr) {
            Node* temp = t;
            t = t->next;
            delete temp;
        }
        front = rear = nullptr;
        size = 0;

        string filename = "tasks.csv";
        ifstream file(filename);
        if (!file.is_open()) return;

        string line;
        getline(file, line); // skip header

        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            int ID;
            string task, desc, priority, day, month, hour, minute, category;

            ss >> ID;
            ss.ignore(); // skip comma

            getline(ss, task, ',');
            getline(ss, desc, ',');
            getline(ss, priority, ',');
            getline(ss, day, ',');
            getline(ss, month, ',');
            getline(ss, hour, ',');
            getline(ss, minute, ',');
            getline(ss, category, ',');

            if (ID != currentUserID) continue;

            int d = stoi(day);
            int m = stoi(month);
            int h = stoi(hour);
            int min = stoi(minute);

            Node* newnode = new Node(h, min, task, desc, priority, d, m, category);

            if (!front) {
                front = rear = newnode;
            } else {
                rear->next = newnode;
                newnode->pre = rear;
                rear = newnode;
            }
            size++;
        }

        file.close();
    }

    void rewriteCSV() {
    string filename = "tasks.csv";
    vector<string> lines;

    // Always force header
    lines.push_back("UserID,Task,Description,Priority,Day,Month,Hour,Minute,Category");

    Node* t = front;
    while (t) {
        stringstream row;
        row << currentUserID << ","
            << t->task << ","
            << t->description << ","
            << t->priority << ","
            << t->dd << ","
            << t->month << ","
            << t->hour << ","
            << t->minute << ","
            << t->categories;
        lines.push_back(row.str());
        t = t->next;
    }

    ofstream outfile(filename);
    for (auto &l : lines) outfile << l << "\n";
    outfile.close();
}



    bool Complete_task(string completeTask) {
        Node* t = front;
        int status;

        while (t != nullptr) {
            if (t->task == completeTask) {

                time_t deadline = convertToTimeT(t->dd, t->month, t->hour, t->minute);
                time_t now = time(NULL);
                double diff = difftime(now, deadline);  

                cout << "Complete(1)/Uncomplete(0): ";
                cin >> status;
                cin.ignore();

                string timeRemaining = "";

                if (status) {
                    // Determine if on time or late
                    if (diff <= 0) {
                        timeRemaining = "On Time";
                        cout << "Completed ON TIME (" << -diff / 60 << " minutes early)\n";
                    } else {
                        timeRemaining = "Late";
                        cout << "Completed LATE (" << diff / 60 << " minutes late)\n";
                    }

                    // Push to history with status AND time remaining
                    history.push(completeTask, "Completed", timeRemaining);

                } else {
                    timeRemaining = "N/A";
                    history.push(completeTask, "Uncompleted", timeRemaining);
                    cout << "Task not completed!\n";
                }

                // -------------------------------
                // Remove task from list
                // -------------------------------
                if (t == front) {
                    front = t->next;
                    if (front) front->pre = nullptr;
                    else rear = nullptr;
                }
                else if (t == rear) {
                    rear = t->pre;
                    if (rear) rear->next = nullptr;
                }
                else {
                    t->pre->next = t->next;
                    t->next->pre = t->pre;
                }

                delete t;
                size--;

                rewriteCSV();
                return true;
            }

            t = t->next;
        }

        cout << "Task not found!" << endl;
        return false;
    }

    void enqueue(int hour, int minute, string task, string description, string priority, int dd, int month, string categories,bool fromFile) {
        Node* newnode = new Node(hour, minute, task, description, priority, dd, month, categories);
        size++;
        
        if (front == nullptr) {
            front = rear = newnode;
            if (!fromFile) appendTaskToCSV(newnode);
            return;
        }

        Node* t = front;

        while (t != nullptr) {

            // ----- Sorting logic unchanged -----

            if (newnode->month < t->month) {
                if (t == front) {
                    newnode->next = t;
                    t->pre = newnode;
                    front = newnode;
                } else {
                    newnode->next = t;
                    newnode->pre = t->pre;
                    t->pre->next = newnode;
                    t->pre = newnode;
                }
                if (!fromFile) appendTaskToCSV(newnode);
                return;
            }
            else if (newnode->month > t->month) {
                if (t->next == nullptr) {
                    rear->next = newnode;
                    newnode->pre = rear;
                    rear = newnode;
                    if (!fromFile) appendTaskToCSV(newnode);
                    return;
                }
                t = t->next;
            }
            else { 
                if (newnode->dd < t->dd) {
                    if (t == front) {
                        newnode->next = t;
                        t->pre = newnode;
                        front = newnode;
                    } else {
                        newnode->next = t;
                        newnode->pre = t->pre;
                        t->pre->next = newnode;
                        t->pre = newnode;
                    }
                    if (!fromFile) appendTaskToCSV(newnode);
                    return;
                }
                else if (newnode->dd > t->dd) {
                    if (t->next == nullptr) {
                        rear->next = newnode;
                        newnode->pre = rear;
                        rear = newnode;
                        if (!fromFile) appendTaskToCSV(newnode);
                        return;
                    }
                    t = t->next;
                }
                else {
                    if (newnode->hour < t->hour) {
                        if (t == front) {
                            newnode->next = t;
                            t->pre = newnode;
                            front = newnode;
                        } else {
                            newnode->next = t;
                            newnode->pre = t->pre;
                            t->pre->next = newnode;
                            t->pre = newnode;
                        }
                        if (!fromFile) appendTaskToCSV(newnode);
                        return;
                    }
                    else if (newnode->hour > t->hour) {
                        if (t->next == nullptr) {
                            rear->next = newnode;
                            newnode->pre = rear;
                            rear = newnode;
                            if (!fromFile) appendTaskToCSV(newnode);
                            return;

                            }
                        t = t->next;
                    }
                    else {
                        if (newnode->minute < t->minute) {
                            if (t == front) {
                                newnode->next = t;
                                t->pre = newnode;
                                front = newnode;
                            } else {
                                newnode->next = t;
                                newnode->pre = t->pre;
                                t->pre->next = newnode;
                                t->pre = newnode;
                            }
                            if (!fromFile) appendTaskToCSV(newnode);
                            return;
                        } else {
                            rear->next = newnode;
                            newnode->pre = rear;
                            rear = newnode;
                            if (!fromFile) appendTaskToCSV(newnode);
                            return;
                        }
                    }
                }
            }
        }
    }

    void softDelete(Node* t) { // cant restore
        string filename = "deleted.csv";
        bool needHeader = false;
        ifstream check(filename, ios::ate | ios::binary);
        if (!check.is_open() || check.tellg() == 0) needHeader = true;
        check.close();

        ofstream file(filename, ios::app);
        if (needHeader) {
            file << "UserID,Task,Description,Priority,Day,Month,Hour,Minute,Category,DeletedTime\n";
        }

        time_t now = time(NULL);
        char buf[50];
        strftime(buf, sizeof(buf), "%d/%m %H:%M", localtime(&now));

        file << currentUserID << ","
            << t->task << ","
            << t->description << ","
            << t->priority << ","
            << t->dd << ","
            << t->month << ","
            << t->hour << ","
            << t->minute << ","
            << t->categories << ","
            << buf << "\n";

        file.close();
    }

void dequeue(string deletes) {
    Node* t = front;

    while (t != nullptr) {
        if (t->task == deletes) {
            //  Save to deleted.csv before removing
            softDelete(t);

            // Remove from active list
            if (t == front) {
                front = t->next;
                if (front) front->pre = nullptr;
                else rear = nullptr;
            } 
            else if (t == rear) {
                rear = t->pre;
                if (rear) rear->next = nullptr;
            }
            else {
                t->pre->next = t->next;
                t->next->pre = t->pre;
            }

            delete t;
            size--;

            rewriteCSV();   // rewrite active tasks
            cout << "Task soft-deleted: " << deletes << endl;
            return;
        }
        t = t->next;
    }

    cout << "Task not found: " << deletes << endl;
}

    void restoreTask(string taskName) {
        string filename = "deleted.csv";
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "No deleted history file found.\n";
            return;
        }

        vector<string> lines;
        string line;
        getline(file, line); // header
        lines.push_back(line);

        bool restored = false;

        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            int ID;
            string task, desc, priority, day, month, hour, minute, category, deletedTime;

            ss >> ID;
            ss.ignore();
            getline(ss, task, ',');
            getline(ss, desc, ',');
            getline(ss, priority, ',');
            getline(ss, day, ',');
            getline(ss, month, ',');
            getline(ss, hour, ',');
            getline(ss, minute, ',');
            getline(ss, category, ',');
            getline(ss, deletedTime, ',');

            if (ID == currentUserID && task == taskName) {
                //  Re-enqueue into active list
                enqueue(stoi(hour), stoi(minute), task, desc, priority, stoi(day), stoi(month), category, false);
                restored = true;
                cout << "Task restored: " << taskName << endl;
                // skip adding this line back to deleted.csv
            } else {
                lines.push_back(line);
            }
        }
        file.close();

        // Rewrite deleted.csv without restored task
        ofstream outfile(filename);
        for (auto &l : lines) outfile << l << "\n";
        outfile.close();

        if (!restored) cout << "Task not found in deleted history.\n";
    }
            
    void hardDelete(string taskName) { //can't restore
            // First, remove from deleted.csv (permanent delete)
            string filename = "deleted.csv";
            ifstream file(filename);
            if (!file.is_open()) {
                cout << "No deleted history file found.\n";
            } else {
                vector<string> lines;
                string line;
                getline(file, line); // header
                lines.push_back(line);

                bool found = false;
                while (getline(file, line)) {
                    if (line.find(taskName) == string::npos) {
                        lines.push_back(line); // keep other tasks
                    } else {
                        found = true;
                    }
                }
                file.close();

                ofstream outfile(filename);
                for (auto &l : lines) outfile << l << "\n";
                outfile.close();

                if (found) {
                    cout << "Task permanently deleted from deleted history: " << taskName << endl;
                    return;
                }
            }

            // If not found in deleted.csv, check active list
            Node* t = front;
            while (t != nullptr) {
                if (t->task == taskName) {
                    // Remove from active list
                    if (t == front) {
                        front = t->next;
                        if (front) front->pre = nullptr;
                        else rear = nullptr;
                    } else if (t == rear) {
                        rear = t->pre;
                        if (rear) rear->next = nullptr;
                    } else {
                        t->pre->next = t->next;
                        t->next->pre = t->pre;
                    }

                    delete t;
                    size--;

                    rewriteCSV();   // rewrite active tasks
                    cout << "Task permanently deleted from active list: " << taskName << endl;
                    return;
                }
                t = t->next;
            }

            cout << "Task not found anywhere: " << taskName << endl;
    }


    void showDeletedHistory() {
            ifstream file("deleted.csv");
            if (!file.is_open()) {
                cout << "No deleted history found.\n";
                return;
            }
            
            string line;
            getline(file, line); // skip header

            cout << left << setw(15) << "Task"
                << setw(10) << "Date"
                << setw(10) << "Time"
                << setw(10) << "Priority"
                << setw(20) << "Category"
                << setw(20) << "Deleted At" << endl;

            while (getline(file, line)) {
                stringstream ss(line);
                int ID;
                string task, desc, priority, day, month, hour, minute, category, deletedTime;

                ss >> ID;
                ss.ignore();
                getline(ss, task, ',');
                getline(ss, desc, ',');
                getline(ss, priority, ',');
                getline(ss, day, ',');
                getline(ss, month, ',');
                getline(ss, hour, ',');
                getline(ss, minute, ',');
                getline(ss, category, ',');
                getline(ss, deletedTime, ',');

                if (ID != currentUserID) continue;

                cout << left << setw(15) << task
                    << setw(10) << (day + "/" + month)
                    << setw(10) << (hour + ":" + minute)
                    << setw(10) << priority
                    << setw(20) << category
                    << setw(20) << deletedTime << endl;
            }

            file.close();
    }



    void display() {
        header();
        Node* t = front;

        if (!t) {
            cout << "Nothing here!" << endl;
            return;
        }

        while (t) {
            cout << left << setw(15) << t->task
                << setw(12) << (to_string(t->dd) + "/" + to_string(t->month))
                << setw(10) << (to_string(t->hour) + ":" + to_string(t->minute))
                << setw(10) << t->priority
                << setw(20) << t->categories
                << setw(30) << t->description
                << endl;

            t = t->next;
        }
    }

    void header() {
        cout << "==================== MY TO-DO LIST ====================" << endl;
        cout << left << setw(15) << "Task"
            << setw(12) << "Date"
            << setw(10) << "Deadline"
            << setw(10) << "Priority"
            << setw(20) << "Category"
            << setw(30) << "Description"
            << endl;
    }

    void groupByCategory(string group){
        Node* t = front;
        header();
        while(t){
            if(t->categories == group){
                cout << left << setw(15) << t->task
                    << setw(12) << (to_string(t->dd) + "/" + to_string(t->month))
                    << setw(10) << (to_string(t->hour) + ":" + to_string(t->minute))
                    << setw(10) << t->priority
                    << setw(20) << t->categories
                    << setw(30) << t->description
                    << endl;
            }
            t = t->next;
        }
    }

    void loadAllTasksFromCSV() {
    // Clear existing list
        Node* t = front;
        while (t != nullptr) {
            Node* temp = t;
            t = t->next;
            delete temp;
        }
        front = rear = nullptr;
        size = 0;

        string filename = "tasks.csv";
        ifstream file(filename);
        if (!file.is_open()) return;

        string line;
        getline(file, line); // skip header

        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            int ID;
            string task, desc, priority, day, month, hour, minute, category;

            ss >> ID;
            ss.ignore(); // skip comma

            getline(ss, task, ',');
            getline(ss, desc, ',');
            getline(ss, priority, ',');
            getline(ss, day, ',');
            getline(ss, month, ',');
            getline(ss, hour, ',');
            getline(ss, minute, ',');
            getline(ss, category, ',');

            int d = stoi(day);
            int m = stoi(month);
            int h = stoi(hour);
            int min = stoi(minute);

            Node* newnode = new Node(h, min, task, desc, priority, d, m, category);

            if (!front) {
                front = rear = newnode;
            } else {
                rear->next = newnode;
                newnode->pre = rear;
                rear = newnode;
            }
            size++;
        }
        file.close();
    }

    void update_task(string taskName){
        Node *t = front;
        int op;
        while(t != nullptr){
            if(t->task == taskName){
                do{
                    cout<<"1. Update task name\n";
                    cout<<"2. Update Deadline\n";
                    cout<<"3. Update Description\n";
                    cout<<"4. Back\n";
                    cout<<"Choose your update:";cin>>op;  
                    switch(op){
                        case 1:
                            cout<<"Update task name:";cin>>t->task;
                            rewriteCSV();
                            cout<<"Update successful!!!\n";
                            system("pause");
                            break;

                        case 2:
                            cout<<"Update Deadline\n";
                            cout<<"Input hour:";cin>>t->hour;
                            cout<<"Input minute:";cin>>t->minute;
                            cout<<"Input day:";cin>>t->dd;
                            cout<<"Input month:";cin>>t->month;
                            rewriteCSV();
                            cout<<"Update successful!!!\n";
                            system("pause");
                            break;

                        case 3:
                            cout<<"Update description: ";cin>>t->description;
                            rewriteCSV();
                            cout<<"Update successful!!!\n";
                            system("pause");
                            break;

                        case 4:
                            op = 0;
                            system("pause");
                            break;

                        default :
                            cout<<"Invalid option!\n";
                            system("pause");
                            break;
                    }
                }while(op!=0);
                break;
            }else{
                cout<<"There is no Task name: "<<taskName<<endl;
                system("pause");
                break;
            }
        }
    }

};
#endif