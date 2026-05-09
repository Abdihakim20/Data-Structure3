#include "list.h"

// Constructor to initialize the list
list::list() {
    head = nullptr; // Initialize the head of the list to nullptr
    count_phone = 0; // Initialize the phone count to 0
}

// Check if the list is empty
bool list::empty() const {
    return head == nullptr; // Return true if the list is empty
}

// Add a user to the list
errorCode list::addUser(const User& User1) {
    // Create a new user object
    User* newuser = new (nothrow) User;
    if (newuser == nullptr) // Check if memory allocation failed
        return fail;

    // Copy user details to the new user object
    newuser->name = User1.name;
    newuser->surname = User1.surname;
    newuser->count_phone = 0;
    newuser->phoneNumber[count_phone] = User1.phoneNumber[0];
    newuser->next = nullptr;

    // Insert the new user into the list in sorted order
    if (head == nullptr || User1.surname < head->surname ||
        (head->surname == User1.surname && User1.name < head->name)) {
        newuser->next = head;
        head = newuser;
    }
    else {
        User* temp = head;
        while (temp->next != nullptr && (temp->next->surname < User1.surname ||
            (temp->next->surname == User1.surname && temp->next->name < User1.name))) {
            temp = temp->next;
        }
        newuser->next = temp->next;
        temp->next = newuser;
    }

    return success;
}

// Add a phone number to an existing user
errorCode list::addPhoneNumber(const User& User1) {
    if (empty()) {
        cout << "\nTelephone directory is empty!" << endl;
        return fail;
    }

    User* temp = head;
    while (temp != nullptr && (temp->surname != User1.surname || temp->name != User1.name)) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "\nSubscriber is not found." << endl;
        return fail;
    }

    temp->count_phone++;
    temp->phoneNumber[temp->count_phone] = User1.phoneNumber[0];
    return success;
}

// Remove a phone number from an existing user
errorCode list::removePhoneNumber(const User& User1) {
    if (empty()) {
        cout << "\nTelephone directory is empty!" << endl;
        return fail;
    }

    User* temp = head;
    while (temp != nullptr && (temp->surname != User1.surname || temp->name != User1.name)) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "\nSubscriber is not found." << endl;
        return fail;
    }

    // Find the phone number to remove
    int indexToRemove = -1;
    for (int i = 0; i <= temp->count_phone; i++) {
        if (temp->phoneNumber[i] == User1.phoneNumber[0]) {
            indexToRemove = i;
            break;
        }
    }

    if (indexToRemove == -1) {
        cout << "Phone number is not found." << endl;
        return fail;
    }

    // Shift phone numbers to fill the gap
    for (int i = indexToRemove; i < temp->count_phone; i++) {
        temp->phoneNumber[i] = temp->phoneNumber[i + 1];
    }

    temp->count_phone--;
    cout << "Phone number removed successfully." << endl;

    return success;
}

// Delete a user from the list
errorCode list::delete_user(const User& User1) {
    if (empty()) {
        cout << "\nTelephone directory is empty!" << endl;
        return fail;
    }

    User* temp = head;
    User* prev = nullptr;

    // Find the user to delete
    while (temp != nullptr && (temp->surname != User1.surname || temp->name != User1.name)) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Subscriber is not found" << endl;
        return fail;
    }

    // Delete the user
    if (prev == nullptr)
        head = temp->next;
    else {
        prev->next = temp->next;
    }

    delete temp;
    cout << "Subscriber deleted successfully!" << endl;
    return success;
}

// Display information about a specific user
errorCode list::Display(const User& User1) const {
    if (empty()) {
        cout << "\nTelephone directory is empty!" << endl;
        return fail;
    }

    User* temp = head;
    while (temp != nullptr && (temp->surname != User1.surname || temp->name != User1.name)) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "\nSubscriber is not found." << endl;
        return fail;
    }

    // Display user details
    cout << "\n" << temp->surname << " , " << temp->name << " has " << temp->count_phone + 1;
    cout << " Phone numbers : " << endl;
    for (int i = 0; i <= temp->count_phone; i++) {
        cout << temp->phoneNumber[i] << "  ";
        cout << endl;
    }

    return success;
}

// Print all users in the list
void list::printAll() const {
    User* temp = head;
    while (temp != nullptr) {
        // Display user details
        cout << "\n" << temp->surname << " , " << temp->name << " has " << temp->count_phone + 1;
        cout << " Phone numbers : " << endl;
        for (int i = 0; i <= temp->count_phone; i++) {
            cout << temp->phoneNumber[i] << "  ";
            cout << endl;
        }
        temp = temp->next;
    }
}

// Write the list of users to a file
void list::writeFile() const {
    string fileName;
    cout << "Enter the filename : ";
    cin >> fileName;

    // Ensure the filename ends with ".txt"
    while ((fileName.length() <= 4) || fileName.substr(fileName.length() - 4) != ".txt") {
        cout << "File name must be name.txt: ";
        cin >> fileName;
    }

    fstream outfile;
    outfile.open(fileName, ios::out);

    User* temp = head;
    while (temp != nullptr) {
        // Write user details to the file
        outfile << temp->name << endl;
        outfile << temp->surname << endl;
        outfile << temp->count_phone << endl;
        for (int i = 0; i <= temp->count_phone; i++) {
            outfile << temp->phoneNumber[i] << endl;
        }
        outfile << endl;
        temp = temp->next;
    }

    outfile.close();
    cout << "Account info is saved" << endl;
}

// Read the list of users from a file
void list::readFile(bool& read) {
    string fileName;
    cout << "Enter the filename : ";
    cin >> fileName;

    fstream infile;
    infile.open(fileName, ios::in);
    if (infile.fail()) {
        cout << "Error cannot read in file!" << endl;
        return;
    }

    string name, surname;
    User copy;
    int phoneCount;

    while (infile >> copy.name >> copy.surname) {
        infile >> phoneCount; // Read the number of phone numbers
        infile >> copy.phoneNumber[0]; // Read the first phone number
        addUser(copy); // Add user to the list
        phoneCount--;
        for (int i = phoneCount; i >= 0; i--) {
            infile >> copy.phoneNumber[0]; // Read additional phone numbers
            addPhoneNumber(copy);
        }
    }
    infile.close();
    cout << "File read successfully." << endl;
    read = false;
}
