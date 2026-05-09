#include<iostream>
#include "list.h"
using namespace std;

int main() {
    list diary; // Create an instance of the list class
    int choice;
    char answer;
    bool read = true; // Flag to check if the file has been read
    User user; // Create an instance of the User class

    // Prompt the user to read accounts from a file
    do {
        cout << "Do you want to read in accounts from a file(y / n) ? : ";
        cin >> answer;

        if (tolower(answer) == 'y') {
            diary.readFile(read); // Read the file if the user chooses 'y'
        }
    } while (tolower(answer) == 'y' && read);

    // Main menu loop
    do {
        cout << "\n1. Insert a new user";
        cout << "\n2. Delete the user";
        cout << "\n3. Print all the users";
        cout << "\n4. Add a phone number";
        cout << "\n5. Remove a phone number";
        cout << "\n6. Display subscriber's Info";
        cout << "\n7. Save to a file";
        cout << "\nExit: ";
        cin >> choice;

        // Handle user choices
        if (choice == 1) {
            // Insert a new user
            cout << "\nEnter the name: ";
            cin >> user.name;
            cout << "\nEnter the surname: ";
            cin >> user.surname;
            cout << "\nEnter the phone number: ";
            cin >> user.phoneNumber[0];
            diary.addUser(user);
        }
        else if (choice == 2) {
            // Delete a user
            cout << "\nEnter the name: ";
            cin >> user.name;
            cout << "\nEnter the surname: ";
            cin >> user.surname;
            diary.delete_user(user);
        }
        else if (choice == 3) {
            // Print all users
            diary.printAll();
        }
        else if (choice == 4) {
            // Add a phone number
            cout << "\nEnter the name: ";
            cin >> user.name;
            cout << "\nEnter the surname: ";
            cin >> user.surname;
            cout << "\nEnter the phone number: ";
            cin >> user.phoneNumber[0];
            diary.addPhoneNumber(user);
        }
        else if (choice == 5) {
            // Remove a phone number
            cout << "\nEnter the name: ";
            cin >> user.name;
            cout << "\nEnter the surname: ";
            cin >> user.surname;
            cout << "\nEnter the phone number: ";
            cin >> user.phoneNumber[0];
            diary.removePhoneNumber(user);
        }
        else if (choice == 6) {
            // Display subscriber's information
            cout << "\nEnter the name: ";
            cin >> user.name;
            cout << "\nEnter the surname: ";
            cin >> user.surname;
            diary.Display(user);
        }
        else if (choice == 7) {
            // Save to a file
            cout << "Do you want to save the information to a file(y / n) ? ";
            char ans;
            cin >> ans;

            if (tolower(ans) == 'y') {
                diary.writeFile();
                cout << "Have a nice day " << endl;
            }
            else if (tolower(ans) == 'n') {
                // Do nothing, loop will continue
            }
        }
        else {
            // Invalid choice, continue the loop
        }

    } while (choice != 7); // Exit the loop if the choice is 7

    return 0;
}
