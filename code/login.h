#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <iomanip>
#include "globals.h"
#include "funh.h"
#include "historyStack.h"
#define MAX_LEN 10

#ifndef LOGIN_H
#define LOGIN_H

using namespace std;

int generateUserID(); 
void userSignIn(); 
bool usersLogIn();
bool adminLogIn();
void adminControl();
void user();
void userLogin();
Queue q;
HistoryStack hs;
string task, description, status, history, completeTask, categories;
int task_done;
int currentUserID;
string currentUser;

    // CHANGE THE PASSWAORD INTO * WHILE TYPING IT
    void inputPassword(char* password) {
        char ch;
        int i = 0;

        while (1) {
            ch = getch();  // get character without displaying it
            if (ch == 13) { // Enter key
                break;
            } else if (ch == 8 && i > 0) { // Backspace
                i--;
                cout<<"\b \b";
            } else if (i < MAX_LEN - 1 && ch != 8) {
                password[i++] = ch;
                cout<<"*";
            }
        }
        password[i] = '\0';
        cout<<"\n";
    }

    // FOR GENERATE THE USER ID START FROM 1
    int generateUserID() {
        ifstream file("users.txt");
        int id = 0;
        string u, p;

        while (file >> id >> u >> p) {
            // read till last
        }
        file.close();
        return id + 1;
    }

    // CHECK IF THE USERNAME EXIST OR NOT
    bool usernameExists(const string& username) {
        ifstream file("users.txt");
        int id;
        string u, p;

        while (file >> id >> u >> p) {
            if (u == username) {
                file.close();
                return true;
            }
        }
        file.close();
        return false;
    }

    // ---------------- USER SIGN UP ----------------
    void userSignIn() {
        ofstream file("users.txt", ios::app);
        string username;
        int id = generateUserID();
        char password[MAX_LEN];

        // CHECK USERNAME
        while (true) {
            cout << "Choose username: ";
            cin >> username;

            if (usernameExists(username)) {
                cout << " Username already exists. Please choose another.\n";
            } else {
                break;
            }
        }

        cout << "Choose password(max=10 characters): ";
        inputPassword(password);
        

        file << id << " " << username << " " << password << endl;
        file.close();

        currentUser = username;
        currentUserID = id;

        cout << "\n User created successfully!\n";
        cout << "Your User ID: " << currentUserID << endl;
        system("pause");
    }



// ---------------- USER LOGIN ----------------
    bool usersLogIn() {
        ifstream file("users.txt");
        string username;
        int id;
        string u, p;
        char password[MAX_LEN];

        cout << "Username: ";
        cin >> username;
        cout << "Password(max=10 characters): ";
        inputPassword(password);

        while (file >> id >> u >> p) {
            if (u == username && p == password) {
                currentUser = u;
                currentUserID = id;
                file.close();
                return true;
            }
        }

        file.close();
        return false;
    }


    // ---------------- ADMIN LOGIN ----------------
    bool adminLogIn() {
        string user;
        bool log;
        const string correctUser = "admin";
        const string correctPass = "12345";
        char password[MAX_LEN];
        int count=0;
        while(true){
            cout << "\n===== ADMIN LOGIN =====\n";
            cout << "Enter admin username: ";
            cin >> user;
            cout << "Enter admin password(max=10 characters): ";
            inputPassword(password);
            
            if (user == correctUser && password == correctPass) {
                cout << "\nAdmin login successful!\n";
                system("pause");
                return true;
            }else {
                count++;
                cout << "\nInvalid admin credentials! There's only "<< 3-count <<" left\n";
                if(count==3){
                    cout<<"You can not log in, try again: \n";
                    system("pause"); 
                    break;
                }
                system("pause");
            } 
        }
        return false;
    }

// ---------------- ADMIN CONTROL PANEL ----------------
    void adminControl() {
        int choice;
        do {
            system("cls");
            cout << "=========== ADMIN CONTROL PANEL ===========\n";
            cout << "1. View All Tasks\n";
            cout << "2. Delete Task\n";
            cout << "3. Clear All Tasks\n";
            cout << "4. Clear All History\n";
            cout << "5. View History\n";
            cout << "6. Logout\n";
            cout << "==========================================\n";
            cout << "Choose option: ";
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1:
                    q.loadAllTasksFromCSV();
                    q.display();
                    system("pause");
                    break;

                case 2:
                    q.loadAllTasksFromCSV();
                    q.display();
                    cout << "Enter task to delete: ";
                    getline(cin, currentUser); // reuse variable
                    q.dequeue(currentUser);
                    system("pause");
                    break;

                case 3: {
                    cout << "Are you sure you want to CLEAR ALL TASKS? (y/n): ";
                    char c; cin >> c; cin.ignore();
                    if (c == 'y') {
                        ofstream clear("tasks.csv", ios::trunc);
                        clear << "Task,Description,Priority,Day,Month,Hour,Minute,Category,Owner\n";
                        clear.close();
                        q.front = q.rear = nullptr;
                        q.size = 0;
                        cout << "All tasks cleared!\n";
                    }
                    system("pause");
                    
                    break;
                }

                case 4: {
                    cout << "Are you sure you want to CLEAR ALL HISTORY? (y/n): ";
                    char c; cin >> c; cin.ignore();
                    if (c == 'y') {
                        ofstream clear("history.csv", ios::trunc);
                        clear << "Task,Time,Status,Time_remaining,Owner\n";
                        clear.close();
                        hs.clear();
                        cout << "All history cleared!\n";
                    }
                    system("pause");
                    break;
                }

                case 5:
                    hs.loadAllHistoryFromFile();
                    hs.displayHs();
                    system("pause");
                    break;

                case 6:
                    cout << "Logging out...\n";
                    return;

                default:
                    cout << "Invalid option!\n";
                    system("pause");
                    return;
            }
        } while (true);
    }

// ---------------- USER MENU ----------------
    void user() {
        int op;
        string taskUpdate;
        do {
            system("cls");
            cout << "=========== USER MENU (" << currentUser << ") ===========\n";
            cout << "1. ADD information task\n";
            cout << "2. Delete Task\n";
            cout << "3. Display Tasks\n";
            cout << "4. Status\n";
            cout << "5. View History\n";
            cout << "6. Sort by Category\n";  
            cout << "7. Recent Delete\n"; 
            cout << "8. Update Task Information\n";  
            cout << "9. Back\n";
            cout << "=============================================\n";
            cout << "Choose option: ";
            cin >> op;
            cin.ignore();

            switch (op) {
                case 1: {
                    string task, description, priority, categories;
                    int dd, month, hour, minute;
                    cout << "Enter task name: ";
                    getline(cin, task);

                    while (true) {
                        cout<<"Enter your Priority(1:High, 2:Medium, 3:Low): ";
                        string prio;
                        getline(cin, prio);

                        if (prio == "1") { priority = "High"; break; }
                        if (prio == "2") { priority = "Medium"; break; }
                        if (prio == "3") { priority = "Low"; break; }

                        cout << "Invalid!! Try again\n";
                    }

                    while (true) {
                        cout << "Select your categories (1:Personal, 2:Work, 3:Study): ";
                        string cat;
                        getline(cin, cat);

                        if (cat == "1") { categories = "Personal"; break; }
                        if (cat == "2") { categories = "Work"; break; }
                        if (cat == "3") { categories = "Study"; break; }

                        cout << "Invalid!! Try again\n";
                    }

                    cout<<"Enter your description: ";
                    getline(cin, description);
                        while(true){
                        cout<<"Enter day: ";
                        cin >> dd;
                        if(dd>0&&dd<32) break;
                        cout << "Invalid! Try again\n";
                    }

                    while(true){
                        cout<<"Enter month: ";
                        cin >> month;
                        if(month>0&&month<13) break;
                        cout << "Invalid!! Try again\n";
                    }

                    while(true){
                        cout<<"Enter hour: ";
                        cin >> hour;
                        if(hour>0&&hour<25) break;
                        cout << "Invalid!! Try again\n";
                    }

                    while(true){
                        cout<<"Enter minute: ";
                        cin >> minute;
                        if(minute>-1&&minute<61) break;
                        cout << "Invalid!! Try again\n";
                    }

                    q.enqueue(hour, minute, task, description, priority, dd, month, categories, false);
                    cout << "Task added!\n";
                    system("pause");
                    break;
                }

                case 2:
                    q.display();
                    cout<<"What task you want delete: ";
                    getline(cin, completeTask);
                    q.dequeue(completeTask);
                    system("pause");
                    break;

                case 3:
                    q.loadTaskFromCSV();
                    q.display();
                    system("pause");
                    break;

                case 4:
                    q.display();
                    cout<<"What task you want to complete: "; 
                    getline(cin, completeTask);
                    task_done = q.Complete_task(completeTask);
                        if(task_done){
                            cout<<"Done.....!\n";
                            
                        }
                    system("pause");
                    break;

                case 5:
                    hs.loadFromFile();
                    hs.displayHs();
                    system("pause");
                    break;

                case 6:
                    while(true){
                        cout<<"Choose your Categories (1:Personal, 2:Work, 3:Study): ";
                        string gp;
                        getline(cin, gp);
                        if (gp == "1"){ q.groupByCategory("Personal"); break; }
                        else if (gp == "2"){ q.groupByCategory("Work"); break; }
                        else if (gp == "3"){ q.groupByCategory("Study"); break; }
                        cout << "Invalid!! Try again\n";
                    }
                    system("pause");
                    break;

                case 7: 
                int choice;
                    do{
                        // system("cls"); 
                        cout << "===== DELETED TASK HISTORY =====\n";
                        cout << "\nOptions:\n";
                        cout << "1. Restore a task\n";
                        cout << "2. Permanently delete a task\n";
                        cout << "3. Back\n";
                        
                        string taskName;
                        cout<<"Enter your choice:";cin>>choice;
                        cin.ignore();
                            switch(choice){
                            case 1:
                                q.showDeletedHistory();
                                cout << "Enter task name to restore: ";
                                getline(cin, taskName);
                                q.restoreTask(taskName);
                                break;

                            case 2:
                                q.showDeletedHistory();
                                cout << "Enter task name to permanently delete: ";
                                getline(cin, taskName);
                                q.hardDelete(taskName);
                                break;

                            case 3:
                                choice = 0;
                                break;

                            default:
                                cout << "Invalid option!\n";
                                system("pause");
                        } 
                        
                    }while (choice != 0);
                system("pause");
                break;  

                case 8:
                    q.display();
                    cout<<"Which task you want to update: ";cin>>taskUpdate;
                    q.update_task(taskUpdate);
                    system("pause");
                    break;

                case 9:
                    system("pause");
                    op=0;
                    return;

                default:
                    cout << "Invalid option!\n";
                    system("pause");
                }          
            } while (op != 0);
        }

    void userLogin(){
        int choice;
        int count=0;
        do {
            system("cls");
            cout << "==================================\n";
            cout << "1. Sign Up (New User)\n";
            cout << "2. Login (Existing User)\n";
            cout << "3. Log out\n";
            cout << "==================================\n";
            cout << "Choose option: ";
            cin >> choice;

            switch (choice) {
            case 1:
                userSignIn();
                user();
                break;
            case 2:
                while(true){
                    if (usersLogIn()) {
                        cout << " Login successful!\n";
                        system("pause");
                        q.loadTaskFromCSV();
                        user();
                        break;
                    }else {
                        count++;
                        cout << "\nInvalid username and password! There's only "<< 3-count <<" left\n";
                        if(count==3){
                            cout<<"You can not log in, try again: \n";
                            system("pause"); 
                            break;
                        }
                        system("pause");
                    }
                
                }
                break;

            case 3:
                cout << "Log out...\n";
                return;
            default:
                cout << "Invalid option!\n";
                system("pause");    
            }
        } while (true);
    }

#endif
