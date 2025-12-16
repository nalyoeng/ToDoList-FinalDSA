#include <iostream>
#include <string>
#include <cstdlib>
#include <iomanip>
#include <conio.h>
#include "globals.h"
#include "funh.h"
#include "login.h"

using namespace std; 
int op;

int main() {
    do {
        system("cls");
        cout << "Welcome to To-Do List System:\n";
        cout << "1. User\n";
        cout << "2. Admin\n";
        cout << "3. Exit\n";
        cout << "Choose option: ";
        cin >> op;
        cin.ignore();

        switch (op) {
        case 1:
            userLogin();  
            break;

        case 2:
            if (adminLogIn()) {
                adminControl();
            }
            break;

        case 3:
            cout << "Thank you for using our system!\n";
            op=0;
            break;

        default:
            cout << "Invalid option!\n";
            system("pause");
        
        }
    } while (op != 0);  // loop until user chooses Exit
 
    return 0;
}
