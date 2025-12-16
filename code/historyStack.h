
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <string>
#include "globals.h"   
#ifndef HISTORY_H
#define HISTORY_H

using namespace std;

// ----------- TIME HELPER -----------
string getTime() {
    time_t now = time(NULL);
    char buf[50];
    strftime(buf, sizeof(buf), "%d/%m %H:%M", localtime(&now));
    return string(buf);
}

// ----------- HISTORY STACK ----------
class HistoryStack {
 public:
    struct HNode {
        int userID;          
        string time;
        string task;
        string status;
        string time_remaining;
        HNode* next;

        HNode(int uid, string t, string task, string status, string time_remaining)
            : userID(uid), time(t), task(task), status(status), time_remaining(time_remaining), next(nullptr) {}
    };

    HNode* top = nullptr;

    void clear() {
        while (top) {
            HNode* temp = top;
            top = top->next;
            delete temp;
        }
    }

    void push(string task, string status, string time_remaining) {
        string now = getTime();

        HNode* node = new HNode(currentUserID, now, task, status, time_remaining);
        node->next = top;
        top = node;

        string filename = "history.csv";

        bool needHeader = false;
        ifstream check(filename);
        if (!check.good()) {
            needHeader = true;
        }
        check.close();

        ofstream file(filename, ios::app);
        if (!file.is_open()) {
            cerr << "Error: could not open history.csv\n";
            return;
        }

        if (needHeader) {
            file << "UserID,Time,Task,Status,Time_remaining\n";
        }

        file << currentUserID << ","
            << now << ","
            << task << ","
            << status << ","
            << time_remaining << "\n";

        file.close();
    }


    void loadFromFile() {
        string filename = "history.csv";
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "No history file found.\n";
            return;
        }

        clear();   // avoid duplicates

        string line;
        getline(file, line); // skip header

        HNode* tempStack = nullptr;

        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            int uid;
            string time, task, status, time_remaining;

            ss >> uid;
            ss.ignore(); // skip comma

            getline(ss, time, ',');
            getline(ss, task, ',');
            getline(ss, status, ',');
            getline(ss, time_remaining, ',');

            //  Only load history for current user
            if (uid != currentUserID) continue;

            HNode* node = new HNode(uid, time, task, status, time_remaining);
            node->next = tempStack;
            tempStack = node;
        }
        file.close();

        // Reverse tempStack into real stack (so newest is on top)
        while (tempStack) {
            HNode* n = new HNode(tempStack->userID, tempStack->time, tempStack->task, tempStack->status, tempStack->time_remaining);
            n->next = top;
            top = n;

            HNode* old = tempStack;
            tempStack = tempStack->next;
            delete old;
        }
    }

    // ------------------- DISPLAY HISTORY -------------------
    void header() {
        cout << "\n=============================================================\n";
        cout << "                     TO-DO HISTORY                        \n";
        cout << "=============================================================\n";
        cout << left
            << setw(10) << "UserID"
            << setw(25) << "Time Complete"
            << setw(25) << "Task"
            << setw(15) << "Status"
            << setw(20) << "Time remaining"
            << "\n-------------------------------------------------------------\n";
    }

    void displayHs() {
        header();
        HNode* t = top;

        if (!t) {
            cout << "No history found!\n";
            return;
        }

        while (t) {
            cout << left
                << setw(10) << t->userID
                << setw(25) << t->time   
                << setw(25) << t->task
                << setw(15) << t->status
                << setw(20) << t->time_remaining
                << endl;

            t = t->next;
        }

        cout << "-------------------------------------------------------------\n";
    }

    void loadAllHistoryFromFile() {
    string filename = "history.csv";
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "No history file found.\n";
        return;
    }

    clear();   // avoid duplicates

    string line;
    getline(file, line); // skip header

    HNode* tempStack = nullptr;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        int uid;
        string time, task, status, time_remaining;

        ss >> uid;
        ss.ignore(); 

        getline(ss, time, ',');
        getline(ss, task, ',');
        getline(ss, status, ',');
        getline(ss, time_remaining, ',');

       
        HNode* node = new HNode(uid, time, task, status, time_remaining);
        node->next = tempStack;
        tempStack = node;
    }
    file.close();

    // Reverse tempStack into real stack (so newest is on top)
    while (tempStack) {
        HNode* n = new HNode(tempStack->userID, tempStack->time, tempStack->task, tempStack->status, tempStack->time_remaining);
        n->next = top;
        top = n;

        HNode* old = tempStack;
        tempStack = tempStack->next;
        delete old;
    }
}

};
#endif
