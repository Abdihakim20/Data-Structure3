#pragma once // Ensures the header file is included only once during compilation

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

const int MAX = 15; // Maximum number of phone numbers a user can have

// Class to represent a User
class User {
public:
    string name; // User's first name
    string surname; // User's last name
    string phoneNumber[MAX]; // Array to store phone numbers
    User* next; // Pointer to the next user in the linked list
    int count_phone; // Number of phone numbers the user has

    // Constructor to initialize a User object
    User() {
        next = nullptr;
        count_phone = 0;
    }
};

enum errorCode { success, fail }; // Enum to represent error codes

// Class to represent a linked list of users
class list {
public:
    list(); // Constructor to initialize the list
    bool empty() const; // Check if the list is empty
    errorCode addUser(const User& User1); // Add a user to the list
    errorCode delete_user(const User& User1); // Delete a user from the list
    errorCode addPhoneNumber(const User& User1); // Add a phone number to a user
    errorCode removePhoneNumber(const User& User1); // Remove a phone number from a user
    errorCode Display(const User& User1) const; // Display information about a specific user
    void printAll() const; // Print all users in the list
    void writeFile() const; // Write the list of users to a file
    void readFile(bool& read); // Read the list of users from a file


private:
    User* head; // Pointer to the head of the list
    int count_phone; // Number of phone numbers (appears unused and may be removed)
};




